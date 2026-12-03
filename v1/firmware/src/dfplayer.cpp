#include "dfplayer.h"

#include <Arduino.h>
#include <SoftwareSerial.h>
#include <DFRobotDFPlayerMini.h>

#include "settings.h"
#include "hardware.h"


// =================================================
// Serial Pins
// =================================================
//
// ESP8266 D6 (GPIO12) <-- DFPlayer TX
// ESP8266 D5 (GPIO14) --> DFPlayer RX
//
// =================================================

static constexpr uint8_t DFPLAYER_RX_PIN = D6;
static constexpr uint8_t DFPLAYER_TX_PIN = D5;

// =================================================
// DFPlayer Limits
// =================================================

static constexpr uint8_t DFPLAYER_MIN_VOLUME = 0;
static constexpr uint8_t DFPLAYER_MAX_VOLUME = 30;
static constexpr uint8_t VOLUME_STEP = 5;

// =================================================
// Timing
// =================================================

static constexpr uint32_t DFPLAYER_SERIAL_BAUD = 9600;
static constexpr uint32_t DFPLAYER_START_DELAY = 1500;
static constexpr uint32_t DFPLAYER_COMMAND_DELAY = 100;

// =================================================
// Serial / Player
// =================================================

static SoftwareSerial dfSerial(
    DFPLAYER_RX_PIN,
    DFPLAYER_TX_PIN
);

static DFRobotDFPlayerMini player;

// =================================================
// Status
// =================================================

static bool playerReady = false;

// =================================================
// Command Queue (non-blocking)
// =================================================
//
// All DFPlayer commands are queued and sent from dfplayer_loop() with at
// least DFPLAYER_COMMAND_DELAY between them. Callers never block, and no
// serial I/O or delay() happens inside async web handlers.

enum class DfOp : uint8_t
{
    Volume,
    PlayFolder,
    LoopFolder,
    Stop,
    Start,
    Pause,
    Eq,
    OutputDevice
};

struct DfCmd
{
    DfOp op;
    uint8_t a;
    uint8_t b;
};

static const uint8_t DF_QUEUE_LEN = 16;
static DfCmd dfQueue[DF_QUEUE_LEN];
static uint8_t dfHead = 0;
static uint8_t dfCount = 0;
static unsigned long dfLastSendMs = 0;

static void df_clear_queue()
{
    dfHead = 0;
    dfCount = 0;
}

static void df_enqueue(DfOp op, uint8_t a = 0, uint8_t b = 0)
{
    if (dfCount == DF_QUEUE_LEN)
    {
        // Drop the oldest command rather than block
        dfHead = (dfHead + 1) % DF_QUEUE_LEN;
        dfCount--;
        Serial.println(F("[DFPlayer] Command queue full - oldest dropped"));
    }

    DfCmd& c = dfQueue[(dfHead + dfCount) % DF_QUEUE_LEN];
    c.op = op;
    c.a = a;
    c.b = b;
    dfCount++;
}

static void df_service_queue();

// =================================================
// Non-blocking initialisation state
// =================================================

enum class DfInitState : uint8_t
{
    Idle,        // audio disabled or not started
    WaitStart,   // power-up settling (DFPLAYER_START_DELAY)
    WaitReset,   // reset sent, waiting for the module (max 2000 ms)
    Settle,      // 200 ms after reset, as the library's begin() did
    Ready
};

static DfInitState initState = DfInitState::Idle;
static unsigned long initStepMs = 0;
static bool moduleResponded = false;

static void df_init_step();

// =================================================
// Non-blocking sequential playback state
// =================================================

static bool seqPlaying = false;
static uint8_t seqFolder = 0;
static uint8_t seqFileCount = 0;
static uint8_t seqCurrent = 0;
static unsigned long seqFileStartMs = 0;
static const uint32_t SEQ_FILE_TIMEOUT_MS = 90000;
static uint8_t seqOrder[255];      // play order (identity for sequential)
static bool seqUseOrder = false;   // true for shuffle

// =================================================
// Single-play busy tracking
// =================================================

static unsigned long lastPlayMs = 0;
static const uint32_t SINGLE_PLAY_BUSY_MS = 15000;

// =================================================
// Internal Helpers
// =================================================

static uint8_t clampVolume(
    int volume
)
{
    if (volume < DFPLAYER_MIN_VOLUME)
        return DFPLAYER_MIN_VOLUME;

    if (volume > DFPLAYER_MAX_VOLUME)
        return DFPLAYER_MAX_VOLUME;

    return static_cast<uint8_t>(volume);
}


// =================================================
// Initialize DFPlayer
// =================================================

void dfplayer_init()
{
    Serial.println();
    Serial.println(F("=============================="));
    Serial.println(F("Initializing DFPlayer..."));
    Serial.println(F("=============================="));

    playerReady = false;
    df_clear_queue();

    // -------------------------------------------------
    // Audio Enable
    // -------------------------------------------------

    if (!settings.audioEnable)
    {
        Serial.println(
            F("[DFPlayer] Audio disabled in settings")
        );

        initState = DfInitState::Idle;
        return;
    }

    // -------------------------------------------------
    // Start SoftwareSerial; the rest runs in dfplayer_loop()
    // -------------------------------------------------

    dfSerial.begin(
        DFPLAYER_SERIAL_BAUD
    );

    initState = DfInitState::WaitStart;
    initStepMs = millis();
}


// =================================================
// Initialisation steps (non-blocking)
// =================================================
//
// Same sequence as before (ACK disabled, reset, wait for the module up to
// 2000 ms, settle 200 ms, then output device / EQ / volume), but without
// blocking the main loop.
//
// NOTE: with ACK disabled the DFRobot library's begin() always reported
// success, even with no module connected. The firmware keeps that
// behaviour (playerReady = true after the sequence) so field units with
// clones that do not answer keep working; moduleResponded records whether
// a reply was actually seen.

static void df_init_step()
{
    const unsigned long now = millis();

    switch (initState)
    {
        case DfInitState::WaitStart:
            if (now - initStepMs >= DFPLAYER_START_DELAY)
            {
                player.begin(dfSerial, false, false);  // ACK off, no blocking reset
                player.reset();
                initState = DfInitState::WaitReset;
                initStepMs = now;
            }
            break;

        case DfInitState::WaitReset:
            if (player.available())
            {
                moduleResponded = true;
            }

            if (moduleResponded || now - initStepMs >= 2000)
            {
                initState = DfInitState::Settle;
                initStepMs = now;
            }
            break;

        case DfInitState::Settle:
            if (now - initStepMs >= 200)
            {
                playerReady = true;
                initState = DfInitState::Ready;

                const uint8_t volume = clampVolume(settings.volume);
                settings.volume = volume;

                df_enqueue(DfOp::OutputDevice, DFPLAYER_DEVICE_SD);
                df_enqueue(DfOp::Eq, DFPLAYER_EQ_NORMAL);
                df_enqueue(DfOp::Volume, volume);

                Serial.printf_P(
                    PSTR("[DFPlayer] Initialized (module reply: %s), volume %u\n"),
                    moduleResponded ? "yes" : "NO - check wiring/SD card",
                    volume
                );
            }
            break;

        default:
            break;
    }
}


static void df_service_queue()
{
    if (dfCount == 0)
    {
        return;
    }

    const unsigned long now = millis();

    if (now - dfLastSendMs < DFPLAYER_COMMAND_DELAY)
    {
        return;
    }

    const DfCmd c = dfQueue[dfHead];
    dfHead = (dfHead + 1) % DF_QUEUE_LEN;
    dfCount--;

    switch (c.op)
    {
        case DfOp::Volume:       player.volume(c.a); break;
        case DfOp::PlayFolder:   player.playFolder(c.a, c.b); break;
        case DfOp::LoopFolder:   player.loopFolder(c.a); break;
        case DfOp::Stop:         player.stop(); break;
        case DfOp::Start:        player.start(); break;
        case DfOp::Pause:        player.pause(); break;
        case DfOp::Eq:           player.EQ(c.a); break;
        case DfOp::OutputDevice: player.outputDevice(c.a); break;
    }

    dfLastSendMs = millis();
}


bool dfplayer_module_responded()
{
    return moduleResponded;
}


// =================================================
// Set Global Volume
// =================================================

void set_volume(
    uint8_t volume
)
{
    if (!playerReady)
    {
        Serial.println(
            F("[DFPlayer] Volume ignored - player not ready")
        );

        return;
    }

    volume =
        clampVolume(
            volume
        );

    df_enqueue(DfOp::Volume, volume);

    settings.volume =
        volume;

    Serial.print(
        F("[DFPlayer] Global volume = ")
    );

    Serial.println(
        volume
    );
}


// =================================================
// Volume Up
// =================================================

void volume_up()
{
    if (!playerReady)
    {
        Serial.println(
            F("[DFPlayer] Volume up ignored - player not ready")
        );

        return;
    }

    int volume =
        settings.volume;

    volume +=
        VOLUME_STEP;

    if (
        volume >
        DFPLAYER_MAX_VOLUME
    )
    {
        volume =
            DFPLAYER_MAX_VOLUME;
    }

    set_volume(
        static_cast<uint8_t>(
            volume
        )
    );
}


// =================================================
// Volume Down
// =================================================

void volume_down()
{
    if (!playerReady)
    {
        Serial.println(
            F("[DFPlayer] Volume down ignored - player not ready")
        );

        return;
    }

    int volume =
        settings.volume;

    volume -=
        VOLUME_STEP;

    if (
        volume <
        DFPLAYER_MIN_VOLUME
    )
    {
        volume =
            DFPLAYER_MIN_VOLUME;
    }

    set_volume(
        static_cast<uint8_t>(
            volume
        )
    );
}


// =================================================
// Play Folder / File
// =================================================

void play_folder_file(
    uint8_t folder,
    uint8_t file
)
{
    if (!playerReady)
    {
        Serial.println(
            F("[DFPlayer] Play ignored - player not ready")
        );

        return;
    }

    if (
        folder == 0 ||
        file == 0
    )
    {
        Serial.printf(
            "[DFPlayer] Invalid folder/file: %u/%u\n",
            folder,
            file
        );

        return;
    }

    const uint8_t volume =
        clampVolume(
            settings.volume
        );

    Serial.printf(
        "[DFPlayer] Play Folder=%u File=%u Volume=%u\n",
        folder,
        file,
        volume
    );

    // Apply current global volume.
    df_enqueue(DfOp::Volume, volume);


    df_enqueue(DfOp::PlayFolder, folder,
        file);

    lastPlayMs = millis();

    Serial.println(
        F("[DFPlayer] Play command sent")
    );
}


// =================================================
// Play Folder / File With Temporary Volume
// =================================================
//
// IMPORTANT:
// This function does NOT modify settings.volume.
//
// Example:
//
// Global volume = 20
// Quran volume = 10
//
// Quran plays at 10.
// Global volume remains 20.
//
// =================================================

void play_folder_file_with_volume(
    uint8_t folder,
    uint8_t file,
    uint8_t volume
)
{
    if (!playerReady)
    {
        Serial.println(
            F("[DFPlayer] Play ignored - player not ready")
        );

        return;
    }

    if (
        folder == 0 ||
        file == 0
    )
    {
        Serial.printf(
            "[DFPlayer] Invalid folder/file: %u/%u\n",
            folder,
            file
        );

        return;
    }

    volume =
        clampVolume(
            volume
        );

    // -------------------------------------------------
    // Low Volume Mode
    // -------------------------------------------------

    if (
        settings.lowVolumeEnable &&
        volume > settings.lowVolumeLevel
    )
    {
        volume =
            settings.lowVolumeLevel;

        volume =
            clampVolume(
                volume
            );
    }

    Serial.printf(
        "[DFPlayer] Temporary volume play: "
        "Folder=%u File=%u Volume=%u\n",
        folder,
        file,
        volume
    );

    // Do NOT modify settings.volume.
    df_enqueue(DfOp::Volume, volume);


    df_enqueue(DfOp::PlayFolder, folder,
        file);

    lastPlayMs = millis();

    Serial.println(
        F("[DFPlayer] Temporary-volume play command sent")
    );
}


// =================================================
// Play Folder With Temporary Volume
// =================================================
//
// Does NOT modify settings.volume.
//
// =================================================

void play_folder_with_volume(
    uint8_t folder,
    uint8_t volume
)
{
    if (!playerReady)
    {
        Serial.println(
            F("[DFPlayer] Loop folder ignored - player not ready")
        );

        return;
    }

    if (folder == 0)
    {
        Serial.println(
            F("[DFPlayer] Invalid folder")
        );

        return;
    }

    volume =
        clampVolume(
            volume
        );

    // -------------------------------------------------
    // Low Volume Mode
    // -------------------------------------------------

    if (
        settings.lowVolumeEnable &&
        volume > settings.lowVolumeLevel
    )
    {
        volume =
            clampVolume(
                settings.lowVolumeLevel
            );
    }

    Serial.printf(
        "[DFPlayer] Loop Folder=%u Volume=%u\n",
        folder,
        volume
    );

    // Temporary volume.
    // settings.volume remains unchanged.
    df_enqueue(DfOp::Volume, volume);


    df_enqueue(DfOp::LoopFolder, folder);

    Serial.println(
        F("[DFPlayer] Loop folder command sent")
    );
}


// =================================================
// Play Folder Sequential (1 → N)
// =================================================

void play_folder_sequential(
    uint8_t folder,
    uint8_t fileCount,
    uint8_t volume
)
{
    if (!playerReady)
    {
        Serial.println(
            F("[DFPlayer] Not ready - sequential")
        );

        return;
    }

    df_enqueue(DfOp::Volume, volume);

    Serial.printf(
        "[DFPlayer] Sequential folder=%u count=%u vol=%u\n",
        folder, fileCount, volume
    );

    seqFolder = folder;
    seqFileCount = fileCount;
    seqUseOrder = false;
    seqCurrent = 1;
    seqFileStartMs = millis();

    df_enqueue(DfOp::PlayFolder, folder, seqCurrent);

    seqPlaying = true;

    Serial.println(
        F("[DFPlayer] Sequential started (non-blocking)")
    );
}


// =================================================
// Non-blocking Sequential Loop
// Advances to the next file when the current one
// finishes (or after a safety timeout) so the main
// loop never blocks (prevents Soft WDT reset).
// =================================================

void dfplayer_loop()
{
    if (initState != DfInitState::Ready && initState != DfInitState::Idle)
    {
        df_init_step();
        return;
    }

    df_service_queue();

    if (!playerReady)
        return;

    if (!seqPlaying)
        return;

    bool advance = false;

    if (player.available())
    {
        auto type =
            player.readType();

        player.read();

        if (type == DFPlayerPlayFinished)
        {
            advance = true;
        }
    }

    if (
        !advance &&
        (millis() - seqFileStartMs >= SEQ_FILE_TIMEOUT_MS)
    )
    {
        advance = true;
    }

    if (advance)
    {
        seqCurrent++;

        if (seqCurrent <= seqFileCount)
        {
            df_enqueue(
                DfOp::PlayFolder,
                seqFolder,
                seqUseOrder ? seqOrder[seqCurrent - 1] : seqCurrent
            );
            seqFileStartMs = millis();
        }
        else
        {
            seqPlaying = false;

            Serial.println(
                F("[DFPlayer] Sequential finished")
            );
        }
    }
}


// =================================================
// Play Folder Shuffle (random order)
// =================================================

void play_folder_shuffle(
    uint8_t folder,
    uint8_t fileCount,
    uint8_t volume
)
{
    if (!playerReady)
    {
        Serial.println(
            F("[DFPlayer] Not ready - shuffle")
        );

        return;
    }

    if (folder == 0 || fileCount == 0)
    {
        return;
    }

    // Fisher-Yates shuffle of 1..fileCount
    for (uint8_t i = 0; i < fileCount; i++)
    {
        seqOrder[i] = i + 1;
    }

    randomSeed(micros());

    for (int i = fileCount - 1; i > 0; i--)
    {
        const int j = random(i + 1);
        const uint8_t t = seqOrder[i];
        seqOrder[i] = seqOrder[j];
        seqOrder[j] = t;
    }

    df_enqueue(DfOp::Volume, volume);

    Serial.printf(
        "[DFPlayer] Shuffle folder=%u count=%u vol=%u\n",
        folder, fileCount, volume
    );

    // Previously this function blocked the caller (an async web handler)
    // with delay() and in practice skipped to the last file. It now uses
    // the same non-blocking machinery as sequential playback.
    seqFolder = folder;
    seqFileCount = fileCount;
    seqUseOrder = true;
    seqCurrent = 1;
    seqFileStartMs = millis();

    df_enqueue(DfOp::PlayFolder, folder, seqOrder[0]);

    seqPlaying = true;
}


// =================================================
// Play Folder Loop (repeat forever)
// =================================================

void play_folder_loop(
    uint8_t folder,
    uint8_t volume
)
{
    if (!playerReady)
    {
        Serial.println(
            F("[DFPlayer] Not ready - loop")
        );

        return;
    }

    df_enqueue(DfOp::Volume, volume);

    df_enqueue(DfOp::LoopFolder, folder);

    Serial.printf(
        "[DFPlayer] Loop folder=%u vol=%u\n",
        folder, volume
    );
}


// =================================================
// Azan
// =================================================

void play_azan()
{
    if (!playerReady)
    {
        Serial.println(
            F("[Azan] DFPlayer not ready")
        );

        return;
    }

    if (!settings.azanEnable)
    {
        Serial.println(
            F("[Azan] Azan disabled")
        );

        return;
    }

    Serial.println(
        F("[Azan] Playing Azan...")
    );

    play_folder_file(
        settings.azanFolder,
        settings.azanFile
    );
}


// =================================================
// Iqama
// =================================================

void play_iqama()
{
    if (!playerReady)
    {
        Serial.println(
            F("[Iqama] DFPlayer not ready")
        );

        return;
    }

    if (!settings.iqamaEnable)
    {
        Serial.println(
            F("[Iqama] Iqama disabled")
        );

        return;
    }

    Serial.println(
        F("[Iqama] Playing Iqama...")
    );

    play_folder_file_with_volume(
        settings.iqamaFolder,
        settings.iqamaFile,
        settings.iqamaVolume
    );
}


// =================================================
// Quran
// =================================================
//
// Uses the Quran settings already stored in settings.
//
// NOTE:
// This assumes the current settings structure contains:
//   quranFolder
//   quranFile
//
// If your settings structure uses a different Quran
// representation, we will align it when reviewing
// settings.cpp / settings.h.
// =================================================

void play_quran()
{
    if (!playerReady)
    {
        Serial.println(
            F("[Quran] DFPlayer not ready")
        );

        return;
    }

    Serial.println(
        F("[Quran] Playing Quran...")
    );

    play_folder_file_with_volume(
        settings.quranFolder,
        settings.quranFile,
        settings.quranVolume
    );
}


// =================================================
// Dua
// =================================================

void play_dua()
{
    if (!playerReady)
    {
        Serial.println(
            F("[Dua] DFPlayer not ready")
        );

        return;
    }

    Serial.println(
        F("[Dua] Playing Dua...")
    );

    play_folder_file(
        settings.duaFolder,
        1
    );
}


// =================================================
// Manual Test
// =================================================

void play_test()
{
    Serial.println();
    Serial.println(
        F("==========================================")
    );

    Serial.println(
        F(">>> Manual Audio Test Triggered <<<")
    );

    if (!playerReady)
    {
        Serial.println(
            F("[Test Failed] DFPlayer is NOT ready!")
        );

        Serial.println(
            F("==========================================")
        );

        return;
    }

    uint8_t folder =
        settings.azanFolder;

    uint8_t file =
        settings.azanFile;

    if (folder == 0)
        folder = 1;

    if (file == 0)
        file = 1;

    Serial.printf(
        "[Test] Folder=%u File=%u\n",
        folder,
        file
    );

    play_folder_file(
        folder,
        file
    );

    Serial.println(
        F("==========================================")
    );
}


// =================================================
// Stop
// =================================================

void stop_audio()
{
    if (!playerReady)
    {
        return;
    }

    seqPlaying = false;

    // Discard queued commands so Stop is sent next
    df_clear_queue();

    df_enqueue(DfOp::Stop);

    Serial.println(
        F("[DFPlayer] Audio stopped")
    );
}


// =================================================
// Play / Resume
// =================================================

void play_audio()
{
    if (!playerReady)
    {
        return;
    }

    df_enqueue(DfOp::Start);

    Serial.println(
        F("[DFPlayer] Audio play/resume")
    );
}


// =================================================
// Pause
// =================================================

void pause_audio()
{
    if (!playerReady)
    {
        Serial.println(
            F("[DFPlayer] Pause ignored - player not ready")
        );

        return;
    }

    df_enqueue(DfOp::Pause);

    Serial.println(
        F("[DFPlayer] Audio paused")
    );
}


// =================================================
// Status
// =================================================

bool dfplayer_ready()
{
    return playerReady;
}


bool dfplayer_is_busy()
{
    if (seqPlaying)
        return true;

    if (lastPlayMs > 0 &&
        (millis() - lastPlayMs) < SINGLE_PLAY_BUSY_MS)
        return true;

    return false;
}
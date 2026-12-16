// P3 development-kit evaluation firmware - shared declarations.
// Evaluation only: not product firmware, not part of the project repository.
#pragma once

#include <stdatomic.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "driver/gpio.h"
#include "sdkconfig.h"

// ---------------------------------------------------------------------------
// Board pin maps (development kits only)
// ---------------------------------------------------------------------------
#if CONFIG_IDF_TARGET_ESP32C3
// ESP32-C3-DevKitM-1. GPIO8 (RGB LED, strap) and GPIO9 (BOOT button, strap) left free.
// GPIO18/19 (native USB) left free to mirror the Room Mini budget. Console = UART0 (GPIO20/21).
#define BOARD_NAME "ESP32-C3-DevKitM-1"
#define PIN_I2S_BCLK GPIO_NUM_1
#define PIN_I2S_WS GPIO_NUM_0
#define PIN_I2S_DOUT GPIO_NUM_3
#define PIN_I2C_SDA GPIO_NUM_4
#define PIN_I2C_SCL GPIO_NUM_2  // strapping pin: kept high at reset by the I2C pull-ups
#define PIN_SD_SCK GPIO_NUM_6
#define PIN_SD_MOSI GPIO_NUM_7
#define PIN_SD_MISO GPIO_NUM_5
#define PIN_SD_CS GPIO_NUM_10
#elif CONFIG_IDF_TARGET_ESP32S3
// ESP32-S3-DevKitC-1-N16R8 (octal PSRAM: GPIO35-37 unavailable, GPIO26-32 flash/PSRAM).
#define BOARD_NAME "ESP32-S3-DevKitC-1"
#define PIN_I2S_BCLK GPIO_NUM_5
#define PIN_I2S_WS GPIO_NUM_6
#define PIN_I2S_DOUT GPIO_NUM_7
#define PIN_I2C_SDA GPIO_NUM_1
#define PIN_I2C_SCL GPIO_NUM_2
#define PIN_SD_CLK GPIO_NUM_12  // SDMMC CLK  / SPI SCK
#define PIN_SD_CMD GPIO_NUM_11  // SDMMC CMD  / SPI MOSI
#define PIN_SD_D0 GPIO_NUM_13   // SDMMC D0   / SPI MISO
#define PIN_SD_D1 GPIO_NUM_14
#define PIN_SD_D2 GPIO_NUM_9
#define PIN_SD_D3 GPIO_NUM_10  // SDMMC D3   / SPI CS
#define PIN_SD_SCK PIN_SD_CLK
#define PIN_SD_MOSI PIN_SD_CMD
#define PIN_SD_MISO PIN_SD_D0
#define PIN_SD_CS PIN_SD_D3
#else
#error "Only ESP32-C3 and ESP32-S3 development kits are supported"
#endif

#define SD_MOUNT_POINT "/sdcard"

// ---------------------------------------------------------------------------
// Shared counters (written by one task, read by the metrics task)
// ---------------------------------------------------------------------------
typedef struct {
    // audio
    atomic_uint audio_frames;
    atomic_uint audio_underruns;      // lead dropped to <= 0 ms (DMA starved)
    atomic_uint audio_near_underruns; // lead below CONFIG_P3_UNDERRUN_GUARD_MS
    atomic_uint audio_q_ovf;          // driver send-queue overflow events
    atomic_uint audio_decode_errors;
    atomic_uint audio_file_errors;
    atomic_int audio_min_lead_ms;     // reset by the metrics task every report
    atomic_uint audio_dec_us_sum;     // per report window
    atomic_uint audio_dec_us_max;
    atomic_uint audio_dec_count;
    atomic_uint audio_sample_rate;
    atomic_bool audio_playing;
    // download
    atomic_uint dl_bytes_total;
    atomic_uint dl_bytes_window;
    atomic_uint dl_cycles_ok;
    atomic_uint dl_failures;
    atomic_uint dl_resumes;
    atomic_uint dl_tls_handshake_ms;
    atomic_int dl_state;              // 0 idle, 1 connecting, 2 receiving, 3 verifying, 4 error
    // web
    atomic_uint http_requests;
    atomic_uint http_auth_failures;
    // network
    atomic_bool wifi_connected;
    atomic_uint wifi_disconnects;
    atomic_int wifi_rssi;
    // scheduler emulation
    atomic_uint sched_ticks;
    atomic_uint sched_jitter_max_us;  // per report window
    // storage
    atomic_bool sd_mounted;
    atomic_uint sd_mount_failures;
    // codec
    atomic_int headset_state;         // -1 unknown, 0 none, 1 headphone, 3 headset+mic
} eval_counters_t;

extern eval_counters_t g_counters;

// Fault-injection / control flags
extern atomic_bool g_req_sd_release;   // audio + downloader must close files
extern atomic_bool g_audio_released;
extern atomic_bool g_dl_released;
extern atomic_bool g_dl_abort;
extern atomic_bool g_wifi_forced_off;
extern atomic_bool g_play_corrupt;     // play /sdcard/corrupt.mp3 instead of the test file

void eval_event(const char *type, const char *detail_fmt, ...);
uint32_t eval_millis(void);

// storage.c
bool storage_mount(void);
void storage_unmount(void);

// wifi.c
void wifi_start(void);
void wifi_force_off(bool off);

// audio_player.c
void audio_player_start(void);

// tlv320dac3100.c
bool tlv320_init(void);
int tlv320_poll_headset(void);  // returns -1 on I2C error

// downloader.c
void downloader_start(void);

// web.c
void web_start(void);

// metrics.c
void metrics_start(void);
void metrics_status_json(char *out, size_t out_size);

// commands.c
void commands_start(void);
const char *commands_execute(const char *command);

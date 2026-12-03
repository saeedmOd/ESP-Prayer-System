#include "boot_guard.h"

#include <Arduino.h>
#include <user_interface.h>

// RTC user memory: the first 128 bytes (32 blocks) are used by the core's
// OTA/eboot command, so this record lives at block 64.
static const uint32_t RTC_BLOCK = 64;
static const uint32_t RTC_MAGIC = 0x42475244;  // 'BGRD'

struct GuardRecord
{
    uint32_t magic;
    uint32_t crashCount;
    uint32_t check;  // magic ^ crashCount ^ 0xFFFFFFFF
};

static GuardRecord record;
static bool safeMode = false;
static bool stableCleared = false;
static const char* resetReasonText = "unknown";


static void write_record()
{
    record.magic = RTC_MAGIC;
    record.check = record.magic ^ record.crashCount ^ 0xFFFFFFFFu;
    ESP.rtcUserMemoryWrite(RTC_BLOCK, reinterpret_cast<uint32_t*>(&record), sizeof(record));
}


void boot_guard_begin()
{
    const rst_info* info = ESP.getResetInfoPtr();
    const uint32_t reason = info ? info->reason : REASON_DEFAULT_RST;

    switch (reason)
    {
        case REASON_DEFAULT_RST:      resetReasonText = "power-on"; break;
        case REASON_WDT_RST:          resetReasonText = "hardware watchdog"; break;
        case REASON_EXCEPTION_RST:    resetReasonText = "exception"; break;
        case REASON_SOFT_WDT_RST:     resetReasonText = "software watchdog"; break;
        case REASON_SOFT_RESTART:     resetReasonText = "software restart"; break;
        case REASON_DEEP_SLEEP_AWAKE: resetReasonText = "deep-sleep wake"; break;
        case REASON_EXT_SYS_RST:      resetReasonText = "external reset"; break;
        default:                      resetReasonText = "unknown"; break;
    }

    ESP.rtcUserMemoryRead(RTC_BLOCK, reinterpret_cast<uint32_t*>(&record), sizeof(record));

    const bool valid =
        record.magic == RTC_MAGIC &&
        record.check == (record.magic ^ record.crashCount ^ 0xFFFFFFFFu);

    if (!valid)
    {
        record.crashCount = 0;
    }

    const bool crashReset =
        reason == REASON_WDT_RST ||
        reason == REASON_EXCEPTION_RST ||
        reason == REASON_SOFT_WDT_RST;

    if (crashReset)
    {
        record.crashCount++;
    }
    else
    {
        record.crashCount = 0;
    }

    write_record();

    safeMode = record.crashCount >= BOOT_GUARD_CRASH_LIMIT;

    Serial.printf_P(
        PSTR("[BOOT] Reset reason: %s, consecutive crashes: %u%s\n"),
        resetReasonText,
        record.crashCount,
        safeMode ? " -> SAFE MODE" : ""
    );
}


void boot_guard_loop()
{
    if (stableCleared || millis() < BOOT_GUARD_STABLE_MS)
    {
        return;
    }

    stableCleared = true;

    if (record.crashCount != 0 && !safeMode)
    {
        record.crashCount = 0;
        write_record();
        Serial.println(F("[BOOT] Stable - crash counter cleared"));
    }
}


bool boot_guard_safe_mode()
{
    return safeMode;
}


uint32_t boot_guard_crash_count()
{
    return record.crashCount;
}


const char* boot_guard_reset_reason()
{
    return resetReasonText;
}

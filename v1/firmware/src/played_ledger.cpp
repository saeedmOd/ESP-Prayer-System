#include "played_ledger.h"

#include <Arduino.h>
#include <LittleFS.h>
#include <EventLedger.h>
#include <AthanTime.h>

#include "time_manager.h"
#include "event_log.h"

static const char* LEDGER_FILE = "/played.bin";
static const char* LEDGER_TEMP = "/played.tmp";

static athan::EventLedger ledger;


static bool ledger_save()
{
    uint8_t buf[athan::EventLedger::kSerializedSize];

    const size_t len = ledger.serialize(buf, sizeof(buf));

    File f = LittleFS.open(LEDGER_TEMP, "w");

    if (!f)
    {
        return false;
    }

    const size_t written = f.write(buf, len);

    f.close();

    if (written != len)
    {
        LittleFS.remove(LEDGER_TEMP);
        return false;
    }

    // littlefs rename replaces the destination atomically.
    if (LittleFS.rename(LEDGER_TEMP, LEDGER_FILE))
    {
        return true;
    }

    LittleFS.remove(LEDGER_FILE);

    return LittleFS.rename(LEDGER_TEMP, LEDGER_FILE);
}


void played_ledger_init()
{
    ledger.clear();

    File f = LittleFS.open(LEDGER_FILE, "r");

    if (!f)
    {
        Serial.println("[LEDGER] No ledger file (first boot)");
        return;
    }

    uint8_t buf[athan::EventLedger::kSerializedSize];

    const size_t len = f.read(buf, sizeof(buf));

    f.close();

    if (!ledger.deserialize(buf, len))
    {
        Serial.println("[LEDGER] Ledger invalid - starting empty");

        log_event("SYS", "ledger_invalid", "system", "error");

        return;
    }

    Serial.println("[LEDGER] Loaded");
}


bool played_ledger_claim(
    uint8_t eventId,
    int nowMinute,
    int eventMinute,
    int windowMinutes
)
{
    struct tm timeinfo;

    if (!time_get_local(&timeinfo))
    {
        return false;
    }

    const uint32_t dayKey = athan::makeDayKey(
        timeinfo.tm_year + 1900,
        timeinfo.tm_mon + 1,
        timeinfo.tm_mday
    );

    if (!athan::claimIfDue(
            ledger,
            eventId,
            dayKey,
            nowMinute,
            eventMinute,
            windowMinutes))
    {
        return false;
    }

    if (!ledger_save())
    {
        // Playback still proceeds: a missed Azan is worse than a possible
        // duplicate after a later reboot.
        Serial.println("[LEDGER] WARNING: could not persist ledger");

        log_event("SYS", "ledger_save", "system", "error");
    }

    return true;
}

#pragma once
// Hardware-independent time-source arbitration.
// Pure functions: no Arduino, no I/O. Unit-tested on the host.

#include <stdint.h>

namespace athan {

// Epoch seconds (UTC) considered plausible for a running clock.
// Anything earlier means "clock not set" (e.g. 1970 after power-up).
constexpr int64_t kMinPlausibleEpoch = 1704067200;  // 2024-01-01T00:00:00Z
constexpr int64_t kMaxPlausibleEpoch = 4102444800;  // 2100-01-01T00:00:00Z

bool isPlausibleEpoch(int64_t utcEpoch);

enum class TimeSource : uint8_t {
    None = 0,  // no valid time
    Rtc = 1,   // system clock set from the battery-backed RTC
    Ntp = 2    // system clock set by SNTP
};

const char* timeSourceName(TimeSource source);

struct RtcReading {
    bool present = false;    // device answered on the bus
    bool lostPower = false;  // oscillator-stop flag set: content not trustworthy
    int64_t utcEpoch = 0;    // RTC content (UTC)
};

struct BootTimeDecision {
    bool setSystemTime = false;
    int64_t utcEpoch = 0;
    TimeSource source = TimeSource::None;
};

// Decide at boot whether the system clock can be set from the RTC.
BootTimeDecision decideBootTime(const RtcReading& rtc);

// After a successful NTP synchronisation: should the RTC be rewritten?
// True when an RTC is present and it is invalid, lost power, or differs
// from the (NTP-correct) system time by at least thresholdSeconds.
bool shouldWriteRtc(const RtcReading& rtc, int64_t systemUtcEpoch, int64_t thresholdSeconds = 2);

// Periodic re-discipline of the system clock from the RTC when NTP has
// not succeeded recently (the ESP8266 system clock drifts).
bool shouldResyncFromRtc(bool rtcPresent,
                         uint32_t msSinceLastNtpSync, bool ntpEverSynced,
                         uint32_t msSinceLastRtcSync,
                         uint32_t ntpFreshMs = 6UL * 3600UL * 1000UL,
                         uint32_t resyncIntervalMs = 3600UL * 1000UL);

// Calendar helpers (proleptic Gregorian).
uint32_t makeDayKey(int year, int month, int day);  // e.g. 20261204

}  // namespace athan

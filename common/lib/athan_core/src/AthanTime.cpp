#include "AthanTime.h"

namespace athan {

bool isPlausibleEpoch(int64_t utcEpoch)
{
    return utcEpoch >= kMinPlausibleEpoch && utcEpoch < kMaxPlausibleEpoch;
}

const char* timeSourceName(TimeSource source)
{
    switch (source) {
        case TimeSource::Rtc: return "rtc";
        case TimeSource::Ntp: return "ntp";
        default: return "none";
    }
}

BootTimeDecision decideBootTime(const RtcReading& rtc)
{
    BootTimeDecision d;
    if (!rtc.present || rtc.lostPower || !isPlausibleEpoch(rtc.utcEpoch)) {
        return d;  // no usable time: wait for NTP
    }
    d.setSystemTime = true;
    d.utcEpoch = rtc.utcEpoch;
    d.source = TimeSource::Rtc;
    return d;
}

bool shouldWriteRtc(const RtcReading& rtc, int64_t systemUtcEpoch, int64_t thresholdSeconds)
{
    if (!rtc.present || !isPlausibleEpoch(systemUtcEpoch)) {
        return false;
    }
    if (rtc.lostPower || !isPlausibleEpoch(rtc.utcEpoch)) {
        return true;
    }
    int64_t diff = systemUtcEpoch - rtc.utcEpoch;
    if (diff < 0) {
        diff = -diff;
    }
    return diff >= thresholdSeconds;
}

bool shouldResyncFromRtc(bool rtcPresent,
                         uint32_t msSinceLastNtpSync, bool ntpEverSynced,
                         uint32_t msSinceLastRtcSync,
                         uint32_t ntpFreshMs, uint32_t resyncIntervalMs)
{
    if (!rtcPresent) {
        return false;
    }
    if (ntpEverSynced && msSinceLastNtpSync < ntpFreshMs) {
        return false;  // NTP is authoritative and recent
    }
    return msSinceLastRtcSync >= resyncIntervalMs;
}

uint32_t makeDayKey(int year, int month, int day)
{
    return static_cast<uint32_t>(year) * 10000u + static_cast<uint32_t>(month) * 100u + static_cast<uint32_t>(day);
}

}  // namespace athan

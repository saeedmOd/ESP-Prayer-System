#include "time_manager.h"

#include <Arduino.h>
#include <time.h>

#include "settings.h"
#include "storage.h"
#include "prayer.h"
#include "rtc_manager.h"

#include <sys/time.h>
#include <AthanTime.h>



// =================================
// NTP Servers
// =================================

const char* ntpServer1 = "pool.ntp.org";
const char* ntpServer2 = "time.nist.gov";



bool timeReady = false;



// =================================
// Time Source State
// =================================
//
// Priority: NTP (when synced) > DS3231 RTC > none.
// The RTC keeps time through power failures and internet outages;
// every NTP synchronisation re-disciplines the RTC.

static athan::TimeSource timeSource = athan::TimeSource::None;

static volatile bool ntpSyncPending = false;
static bool ntpEverSynced = false;
static uint32_t lastNtpSyncMs = 0;
static uint32_t lastRtcSyncMs = 0;


// Called by the core whenever the clock is set. It may run outside the
// main loop context, so it only raises a flag.
static void on_time_set(bool fromSntp)
{
    if (fromSntp)
    {
        ntpSyncPending = true;
    }
}


static bool set_system_time(int64_t utcEpoch)
{
    struct timeval tv;
    tv.tv_sec = static_cast<time_t>(utcEpoch);
    tv.tv_usec = 0;

    return settimeofday(&tv, nullptr) == 0;
}



// =================================
// Validity
// =================================
//
// The ESP8266 core's getLocalTime(&tm) busy-waits up to 5 s while the
// clock is not set. All firmware code uses time_get_local(), which
// never waits.

bool time_get_local(struct tm* info)
{
    if (!athan::isPlausibleEpoch(static_cast<int64_t>(time(nullptr))))
    {
        return false;
    }

    return getLocalTime(info, 0);
}



// =================================
// Initialize Time (non-blocking)
// =================================
//
// 1. Set the timezone and start SNTP (synchronises in the background
//    whenever the network is available).
// 2. If a DS3231 with valid content is present, set the system clock
//    from it immediately, so prayer scheduling works without internet.

void time_init()
{

    Serial.println("Initializing Time Manager");


    long gmtOffset_sec = settings.timezone * 3600L;


    settimeofday_cb(on_time_set);

    configTime(
        gmtOffset_sec,
        0, // daylightOffset_sec is 0
        ntpServer1,
        ntpServer2
    );


    rtc_init();

    athan::BootTimeDecision boot =
        athan::decideBootTime(rtc_read());

    if (boot.setSystemTime && set_system_time(boot.utcEpoch))
    {
        timeSource = athan::TimeSource::Rtc;
        lastRtcSyncMs = millis();

        Serial.println("[TIME] System clock set from RTC");
    }


    struct tm timeinfo;

    timeReady = time_get_local(&timeinfo);

    Serial.print("[TIME] Valid at boot: ");
    Serial.print(timeReady ? "YES" : "NO");
    Serial.print(" (source: ");
    Serial.print(athan::timeSourceName(timeSource));
    Serial.println(")");

}






// =================================
// Update Time (call every loop; never blocks)
// =================================

void time_update()
{

    const uint32_t nowMs = millis();


    // ---------------------------------
    // NTP synchronised -> NTP is the source; re-discipline the RTC
    // ---------------------------------

    if (ntpSyncPending)
    {
        ntpSyncPending = false;

        timeSource = athan::TimeSource::Ntp;
        ntpEverSynced = true;
        lastNtpSyncMs = nowMs;

        const int64_t systemUtc =
            static_cast<int64_t>(time(nullptr));

        const athan::RtcReading rtcNow = rtc_read();

        if (athan::shouldWriteRtc(rtcNow, systemUtc))
        {
            if (rtc_write(systemUtc))
            {
                lastRtcSyncMs = nowMs;

                Serial.println("[TIME] NTP sync: RTC updated");
            }
        }

        Serial.println("[TIME] NTP sync");
    }


    // ---------------------------------
    // No recent NTP -> periodically re-discipline from the RTC
    // ---------------------------------

    else if (
        athan::shouldResyncFromRtc(
            rtc_is_present(),
            nowMs - lastNtpSyncMs,
            ntpEverSynced,
            nowMs - lastRtcSyncMs
        )
    )
    {
        lastRtcSyncMs = nowMs;

        athan::BootTimeDecision d =
            athan::decideBootTime(rtc_read());

        if (d.setSystemTime && set_system_time(d.utcEpoch))
        {
            if (timeSource == athan::TimeSource::None)
            {
                timeSource = athan::TimeSource::Rtc;
            }
        }
    }


    struct tm timeinfo;

    timeReady = time_get_local(&timeinfo);

    if (!timeReady)
    {
        timeSource = athan::TimeSource::None;
    }

}



// =================================
// Time Source (diagnostics)
// =================================

const char* time_source_name()
{
    return athan::timeSourceName(timeSource);
}







// =================================
// Check 12 Hour Format
// =================================

bool is_12_hour_format()
{

    String format =
        storage_get_string(
            "prayer.time_format",
            "24H"
        );


    format.toUpperCase();



    if(
        format == "12"
        ||
        format == "12H"
    )
    {

        return true;

    }



    return false;

}







// =================================
// Format Hour
// =================================

int format_hour(
    int hour
)
{

    if(
        !is_12_hour_format()
    )
    {
        return hour;
    }



    hour =
        hour % 12;



    if(hour == 0)
    {
        hour = 12;
    }



    return hour;

}








// =================================
// AM / PM
// =================================

String get_am_pm(
    int hour
)
{

    if(
        !is_12_hour_format()
    )
    {
        return "";
    }



    if(hour >= 12)
    {
        return " PM";
    }


    return " AM";

}







// =================================
// Current Time
// =================================

String get_current_time()
{

    struct tm timeinfo;


    if(
        !time_get_local(&timeinfo)
    )
    {

        return "--:--:--";

    }



    int hour =
        timeinfo.tm_hour;



    String suffix =
        get_am_pm(hour);



    hour =
        format_hour(hour);



    char buffer[16];



    snprintf(
        buffer,
        sizeof(buffer),
        "%02d:%02d:%02d",
        hour,
        timeinfo.tm_min,
        timeinfo.tm_sec
    );



    return String(buffer) + suffix;

}









// =================================
// Current Date
// =================================

String get_current_date()
{

    struct tm timeinfo;


    if(
        !time_get_local(&timeinfo)
    )
    {

        return "--/--/----";

    }



    char buffer[32];



    snprintf(
        buffer,
        sizeof(buffer),
        "%02d/%02d/%04d",
        timeinfo.tm_mday,
        timeinfo.tm_mon + 1,
        timeinfo.tm_year + 1900
    );



    return String(buffer);

}









// =================================
// Hour
// =================================

int get_current_hour()
{

    struct tm timeinfo;


    if(
        !time_get_local(&timeinfo)
    )
    {
        return -1;
    }



    return timeinfo.tm_hour;

}









// =================================
// Minute
// =================================

int get_current_minute()
{

    struct tm timeinfo;


    if(
        !time_get_local(&timeinfo)
    )
    {
        return -1;
    }



    return timeinfo.tm_min;

}









// =================================
// Second
// =================================

int get_current_second()
{

    struct tm timeinfo;


    if(
        !time_get_local(&timeinfo)
    )
    {
        return -1;
    }



    return timeinfo.tm_sec;

}









// =================================
// Week Day
// =================================

int get_week_day()
{

    struct tm timeinfo;


    if(
        !time_get_local(&timeinfo)
    )
    {
        return -1;
    }



    return timeinfo.tm_wday;

}









// =================================
// Day Name
// =================================

String get_day_name()
{

    String days[] =
    {

        "Sunday",
        "Monday",
        "Tuesday",
        "Wednesday",
        "Thursday",
        "Friday",
        "Saturday"

    };



    int day =
        get_week_day();



    if(
        day < 0 ||
        day > 6
    )
    {

        return "Unknown";

    }



    return days[day];

}









// =================================
// Time Ready
// =================================

bool time_is_ready()
{

    return timeReady;

}
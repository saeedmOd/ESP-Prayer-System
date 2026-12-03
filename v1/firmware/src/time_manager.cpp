#include "time_manager.h"

#include <Arduino.h>
#include <time.h>

#include "settings.h"
#include "storage.h"
#include "prayer.h"



// =================================
// NTP Servers
// =================================

const char* ntpServer1 = "pool.ntp.org";
const char* ntpServer2 = "time.nist.gov";



bool timeReady = false;



// =================================
// Validity
// =================================
//
// The ESP8266 core's getLocalTime(&tm) busy-waits up to 5 s while the
// clock is not set. All firmware code uses time_get_local(), which
// never waits.

bool time_get_local(struct tm* info)
{
    return getLocalTime(info, 0);
}



// =================================
// Initialize Time (non-blocking)
// =================================
//
// Sets the timezone and starts SNTP. SNTP synchronises in the
// background whenever the network is available; nothing waits here.

void time_init()
{

    Serial.println("Initializing Time Manager");


    long gmtOffset_sec = settings.timezone * 3600L;


    configTime(
        gmtOffset_sec,
        0, // daylightOffset_sec is 0
        ntpServer1,
        ntpServer2
    );


    struct tm timeinfo;

    timeReady = time_get_local(&timeinfo);

    Serial.println(
        timeReady
            ? "Time valid at boot"
            : "Time not yet valid (waiting for NTP)"
    );

}






// =================================
// Update Time
// =================================

void time_update()
{

    struct tm timeinfo;

    timeReady = time_get_local(&timeinfo);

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
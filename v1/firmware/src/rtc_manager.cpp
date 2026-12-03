#include "rtc_manager.h"

#include <Arduino.h>
#include <Wire.h>
#include <RTClib.h>
#include <math.h>

#include "i2c_bus.h"

static RTC_DS3231 rtc;
static bool rtcPresent = false;

bool rtc_init()
{
    i2c_bus_begin();

    rtcPresent = rtc.begin(&Wire);

    if (rtcPresent)
    {
        Serial.printf(
            "[RTC] DS3231 found, oscillator-stop flag: %s\n",
            rtc.lostPower() ? "SET (time invalid)" : "clear"
        );
    }
    else
    {
        Serial.println("[RTC] No DS3231 detected (time depends on NTP)");
    }

    return rtcPresent;
}

bool rtc_is_present()
{
    return rtcPresent;
}

athan::RtcReading rtc_read()
{
    athan::RtcReading r;

    if (!rtcPresent)
    {
        return r;
    }

    r.present = true;
    r.lostPower = rtc.lostPower();
    r.utcEpoch = static_cast<int64_t>(rtc.now().unixtime());

    return r;
}

bool rtc_write(int64_t utcEpoch)
{
    if (!rtcPresent || !athan::isPlausibleEpoch(utcEpoch))
    {
        return false;
    }

    // RTClib's adjust() also clears the oscillator-stop flag.
    rtc.adjust(DateTime(static_cast<uint32_t>(utcEpoch)));

    return true;
}

float rtc_temperature_c()
{
    if (!rtcPresent)
    {
        return NAN;
    }

    return rtc.getTemperature();
}

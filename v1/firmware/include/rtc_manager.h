#ifndef RTC_MANAGER_H
#define RTC_MANAGER_H

#include <AthanTime.h>

// Optional DS3231 real-time clock on the shared I2C bus (address 0x68).
// All functions are safe to call when no RTC is fitted.

bool rtc_init();                       // probe the bus; true when a DS3231 answers
bool rtc_is_present();
athan::RtcReading rtc_read();          // UTC epoch + oscillator-stop flag
bool rtc_write(int64_t utcEpoch);      // sets time and clears the oscillator-stop flag
float rtc_temperature_c();             // NAN when not present

#endif

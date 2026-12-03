#ifndef PRAYERTIMES_H
#define PRAYERTIMES_H

#ifdef ARDUINO
#include <Arduino.h>
#else
#include <math.h>
#ifndef PI
#define PI 3.1415926535897932384626433832795
#endif
#endif


// =================================
// Calculation Methods
// =================================

#define Jafari      0
#define Karachi     1
#define ISNA        2
#define MWL         3
#define Makkah      4
#define Egyptian    5
#define Tehran      6
#define UmmAlQura   7
#define UAE         8


// =================================
// Asr Methods
// =================================

#define Shafii      0
#define Hanafi      1



// =================================
// High Latitude Rules
// =================================

#define None        0
#define MidNight    1
#define OneSeventh  2
#define AngleBased  3



// =================================
// Set Calculation Method
// =================================

void setCalcMethod(
    int method
);



// =================================
// Set Asr Calculation Method
// =================================

void setAsrMethod(
    int method
);


// =================================
// Set per-prayer tune offsets (minutes)
// Array order: 0 Fajr, 1 Sunrise, 2 Dhuhr,
// 3 Asr, 4 Maghrib, 5 Isha
// =================================

void setPrayerTune(
    float tune[6]
);



// =================================
// Set High Latitude Rule
// =================================

void setHighLatsMethod(
    int method
);



// =================================
// Calculate Prayer Times
//
// Result Array:
//
// 0 Fajr
// 1 Sunrise
// 2 Dhuhr
// 3 Asr
// 4 Maghrib
// 5 Isha
//
// =================================

void getPrayerTimes(
    int year,
    int month,
    int day,
    float latitude,
    float longitude,
    float timezone,
    float result[]
);



// =================================
// Convert Decimal Time
// Example:
// 5.50 -> 05:30
// =================================

void getHourMinute(
    float time,
    int &hour,
    int &minute
);



#endif
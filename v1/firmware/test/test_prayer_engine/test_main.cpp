// Prayer engine (common/lib/prayer_engine) against an independent reference
// generated with astral 3.2 (NOAA algorithms) by v1/tools/gen_prayer_reference.py.
#include <unity.h>
#include <math.h>
#include <stdio.h>

#include <PrayerTimes.h>

#include "reference_times.h"

// Tolerance: 2 minutes. The engine uses single-precision, low-order solar
// formulas; this bounds the error that reaches the schedule.
static const double kToleranceMinutes = 2.0;

static double minutes_diff(double a_hours, double b_hours)
{
    double d = fmod((a_hours - b_hours) * 60.0, 1440.0);
    if (d > 720.0) d -= 1440.0;
    if (d < -720.0) d += 1440.0;
    return d;
}

void setUp()
{
    float zero[6] = {0, 0, 0, 0, 0, 0};
    setCalcMethod(MWL);
    setAsrMethod(Shafii);
    setPrayerTune(zero);
}

void tearDown() {}

static void check_case(const PrayerReference& r)
{
    float result[6];
    getPrayerTimes(r.year, r.month, r.day, r.lat, r.lon, r.tz, result);

    static const char* names[6] = {"Fajr", "Sunrise", "Dhuhr", "Asr", "Maghrib", "Isha"};
    for (int i = 0; i < 6; i++) {
        const double d = minutes_diff(result[i], r.t[i]);
        char msg[96];
        snprintf(msg, sizeof(msg), "%s %04d-%02d-%02d %s: engine %.4f h, reference %.4f h, diff %.2f min",
                 r.city, r.year, r.month, r.day, names[i], (double)result[i], r.t[i], d);
        printf("%s\n", msg);
        TEST_ASSERT_TRUE_MESSAGE(fabs(d) <= kToleranceMinutes, msg);
    }
}

void test_engine_matches_independent_reference()
{
    for (const auto& r : kPrayerReference) {
        check_case(r);
    }
}

void test_prayer_order_is_monotonic()
{
    for (const auto& r : kPrayerReference) {
        float t[6];
        getPrayerTimes(r.year, r.month, r.day, r.lat, r.lon, r.tz, t);
        for (int i = 1; i < 6; i++) {
            TEST_ASSERT_TRUE(t[i] > t[i - 1]);
        }
    }
}

void test_tune_offsets_are_applied_in_minutes()
{
    const PrayerReference& r = kPrayerReference[0];
    float base[6];
    float tuned[6];
    getPrayerTimes(r.year, r.month, r.day, r.lat, r.lon, r.tz, base);

    float tune[6] = {1, -5, 3, 1, 3, 0};
    setPrayerTune(tune);
    getPrayerTimes(r.year, r.month, r.day, r.lat, r.lon, r.tz, tuned);

    for (int i = 0; i < 6; i++) {
        TEST_ASSERT_FLOAT_WITHIN(0.01f, tune[i], (tuned[i] - base[i]) * 60.0f);
    }
}

void test_get_hour_minute_rounding_and_wrap()
{
    int h, m;
    getHourMinute(5.5f, h, m);
    TEST_ASSERT_EQUAL(5, h);
    TEST_ASSERT_EQUAL(30, m);

    getHourMinute(5.9999f, h, m);  // rounds to 06:00, not 05:60
    TEST_ASSERT_EQUAL(6, h);
    TEST_ASSERT_EQUAL(0, m);

    getHourMinute(23.9999f, h, m);  // wraps to 00:00
    TEST_ASSERT_EQUAL(0, h);
    TEST_ASSERT_EQUAL(0, m);

    getHourMinute(25.25f, h, m);  // > 24 h wraps
    TEST_ASSERT_EQUAL(1, h);
    TEST_ASSERT_EQUAL(15, m);

    // The engine can return a whole day shifted by -24 h (equation-of-time
    // wrap, e.g. Cairo 2026-10-10 Maghrib = -6.4868 h). The firmware relies
    // on getHourMinute() to normalise it.
    getHourMinute(-6.4868f, h, m);
    TEST_ASSERT_EQUAL(17, h);
    TEST_ASSERT_EQUAL(31, m);
}

// Verbatim copy of getHourMinute() from v1.11.5 (before the negative-input fix)
static void legacyGetHourMinute(float value, int& hour, int& minute)
{
    hour = (int)value;
    minute = round((value - hour) * 60);
    if (minute >= 60) {
        hour++;
        minute -= 60;
    }
    while (hour >= 24) hour -= 24;
    while (hour < 0) hour += 24;
}

void test_get_hour_minute_unchanged_for_non_negative_inputs()
{
    // 0 .. 48 h in 1-second steps: the fix must not change any result
    for (long s = 0; s < 48L * 3600L; s++) {
        const float v = (float)s / 3600.0f;
        int h1, m1, h2, m2;
        legacyGetHourMinute(v, h1, m1);
        getHourMinute(v, h2, m2);
        if (h1 != h2 || m1 != m2) {
            char msg[64];
            snprintf(msg, sizeof(msg), "difference at %.6f h", (double)v);
            TEST_FAIL_MESSAGE(msg);
        }
    }
}

int main()
{
    UNITY_BEGIN();
    RUN_TEST(test_engine_matches_independent_reference);
    RUN_TEST(test_prayer_order_is_monotonic);
    RUN_TEST(test_tune_offsets_are_applied_in_minutes);
    RUN_TEST(test_get_hour_minute_rounding_and_wrap);
    RUN_TEST(test_get_hour_minute_unchanged_for_non_negative_inputs);
    return UNITY_END();
}

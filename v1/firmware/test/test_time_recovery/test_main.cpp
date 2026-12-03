// Time-source arbitration (common/lib/athan_core/AthanTime): boot recovery
// from the RTC, RTC re-discipline after NTP, periodic resync.
#include <unity.h>

#include <AthanTime.h>

using namespace athan;

static const int64_t kValid = 1796342400;   // 2026-12-04T00:00:00Z
static const int64_t kRtcDefault = 946684800;  // 2000-01-01, typical RTC content after battery loss

void setUp() {}
void tearDown() {}

void test_plausible_epoch_bounds()
{
    TEST_ASSERT_FALSE(isPlausibleEpoch(0));
    TEST_ASSERT_FALSE(isPlausibleEpoch(kRtcDefault));
    TEST_ASSERT_FALSE(isPlausibleEpoch(kMinPlausibleEpoch - 1));
    TEST_ASSERT_TRUE(isPlausibleEpoch(kMinPlausibleEpoch));
    TEST_ASSERT_TRUE(isPlausibleEpoch(kValid));
    TEST_ASSERT_FALSE(isPlausibleEpoch(kMaxPlausibleEpoch));
}

void test_boot_without_rtc_waits_for_ntp()
{
    RtcReading r;  // not present
    BootTimeDecision d = decideBootTime(r);
    TEST_ASSERT_FALSE(d.setSystemTime);
    TEST_ASSERT_EQUAL(TimeSource::None, d.source);
}

void test_boot_with_valid_rtc_sets_time_offline()
{
    RtcReading r;
    r.present = true;
    r.utcEpoch = kValid;
    BootTimeDecision d = decideBootTime(r);
    TEST_ASSERT_TRUE(d.setSystemTime);
    TEST_ASSERT_EQUAL(TimeSource::Rtc, d.source);
    TEST_ASSERT_EQUAL_INT64(kValid, d.utcEpoch);
}

void test_boot_rejects_rtc_after_power_loss()
{
    RtcReading r;
    r.present = true;
    r.lostPower = true;  // oscillator-stop flag
    r.utcEpoch = kValid;
    TEST_ASSERT_FALSE(decideBootTime(r).setSystemTime);
}

void test_boot_rejects_implausible_rtc_content()
{
    RtcReading r;
    r.present = true;
    r.utcEpoch = kRtcDefault;
    TEST_ASSERT_FALSE(decideBootTime(r).setSystemTime);
}

void test_ntp_rewrites_rtc_only_when_needed()
{
    RtcReading absent;
    TEST_ASSERT_FALSE(shouldWriteRtc(absent, kValid));

    RtcReading lost;
    lost.present = true;
    lost.lostPower = true;
    lost.utcEpoch = kValid;
    TEST_ASSERT_TRUE(shouldWriteRtc(lost, kValid));

    RtcReading stale;
    stale.present = true;
    stale.utcEpoch = kRtcDefault;
    TEST_ASSERT_TRUE(shouldWriteRtc(stale, kValid));

    RtcReading good;
    good.present = true;
    good.utcEpoch = kValid - 1;
    TEST_ASSERT_FALSE(shouldWriteRtc(good, kValid));      // 1 s: leave it
    good.utcEpoch = kValid - 2;
    TEST_ASSERT_TRUE(shouldWriteRtc(good, kValid));       // 2 s: rewrite
    good.utcEpoch = kValid + 5;
    TEST_ASSERT_TRUE(shouldWriteRtc(good, kValid));       // RTC fast

    // Never write an implausible system time into the RTC
    TEST_ASSERT_FALSE(shouldWriteRtc(lost, 0));
}

void test_periodic_resync_from_rtc()
{
    const uint32_t hour = 3600UL * 1000UL;
    TEST_ASSERT_FALSE(shouldResyncFromRtc(false, 0, false, 10 * hour));       // no RTC
    TEST_ASSERT_FALSE(shouldResyncFromRtc(true, 1 * hour, true, 2 * hour));   // NTP fresh
    TEST_ASSERT_TRUE(shouldResyncFromRtc(true, 7 * hour, true, 1 * hour));    // NTP stale
    TEST_ASSERT_TRUE(shouldResyncFromRtc(true, 0, false, 1 * hour));          // never synced
    TEST_ASSERT_FALSE(shouldResyncFromRtc(true, 0, false, hour - 1));         // too soon
}

void test_day_key()
{
    TEST_ASSERT_EQUAL_UINT32(20261204u, makeDayKey(2026, 12, 4));
    TEST_ASSERT_EQUAL_UINT32(20270101u, makeDayKey(2027, 1, 1));
}

int main()
{
    UNITY_BEGIN();
    RUN_TEST(test_plausible_epoch_bounds);
    RUN_TEST(test_boot_without_rtc_waits_for_ntp);
    RUN_TEST(test_boot_with_valid_rtc_sets_time_offline);
    RUN_TEST(test_boot_rejects_rtc_after_power_loss);
    RUN_TEST(test_boot_rejects_implausible_rtc_content);
    RUN_TEST(test_ntp_rewrites_rtc_only_when_needed);
    RUN_TEST(test_periodic_resync_from_rtc);
    RUN_TEST(test_day_key);
    return UNITY_END();
}

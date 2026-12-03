// Scheduling and duplicate-playback prevention (common/lib/athan_core/EventLedger).
// "Reboots" are simulated by serialising the ledger (what the firmware writes
// to flash before playback) and restoring it into a fresh instance.
#include <unity.h>
#include <string.h>

#include <EventLedger.h>
#include <AthanTime.h>

using namespace athan;

void setUp() {}
void tearDown() {}

static EventLedger reboot(const EventLedger& before)
{
    uint8_t buf[EventLedger::kSerializedSize];
    TEST_ASSERT_EQUAL(EventLedger::kSerializedSize, before.serialize(buf, sizeof(buf)));
    EventLedger after;
    TEST_ASSERT_TRUE(after.deserialize(buf, sizeof(buf)));
    return after;
}

void test_trigger_window_matches_legacy_rule()
{
    // legacy V1 rule: now >= t && now <= t + 1  (2-minute window)
    TEST_ASSERT_FALSE(inTriggerWindow(719, 720, 2));
    TEST_ASSERT_TRUE(inTriggerWindow(720, 720, 2));
    TEST_ASSERT_TRUE(inTriggerWindow(721, 720, 2));
    TEST_ASSERT_FALSE(inTriggerWindow(722, 720, 2));
    // custom alert: exact minute
    TEST_ASSERT_TRUE(inTriggerWindow(600, 600, 1));
    TEST_ASSERT_FALSE(inTriggerWindow(601, 600, 1));
    TEST_ASSERT_FALSE(inTriggerWindow(600, 600, 0));
}

void test_fires_exactly_once_in_a_normal_day()
{
    EventLedger ledger;
    const uint32_t day = makeDayKey(2026, 12, 4);
    int fired = 0;
    for (int minute = 0; minute < 1440; minute++) {
        for (int pass = 0; pass < 60; pass++) {  // the firmware evaluates once per second
            if (claimIfDue(ledger, kAzanDhuhr, day, minute, 735, 2)) fired++;
        }
    }
    TEST_ASSERT_EQUAL(1, fired);
}

void test_no_duplicate_after_reboot_at_any_point_of_the_window()
{
    const uint32_t day = makeDayKey(2026, 12, 4);
    const int azan = 735;
    for (int rebootMinute = azan; rebootMinute <= azan + 1; rebootMinute++) {
        EventLedger ledger;
        int fired = 0;
        for (int minute = azan - 5; minute < azan + 5; minute++) {
            if (minute == rebootMinute) {
                ledger = reboot(ledger);  // power failure / watchdog reset
            }
            for (int pass = 0; pass < 60; pass++) {
                if (claimIfDue(ledger, kAzanDhuhr, day, minute, azan, 2)) fired++;
            }
        }
        TEST_ASSERT_EQUAL_MESSAGE(1, fired, "duplicate or missed Azan around reboot");
    }
}

void test_without_persistence_a_reboot_would_duplicate()
{
    // Documents why the ledger must be persisted BEFORE playback: a fresh
    // (lost) ledger inside the window fires again.
    const uint32_t day = makeDayKey(2026, 12, 4);
    EventLedger ledger;
    TEST_ASSERT_TRUE(claimIfDue(ledger, kAzanAsr, day, 900, 900, 2));
    EventLedger lost;
    TEST_ASSERT_TRUE(claimIfDue(lost, kAzanAsr, day, 901, 900, 2));
}

void test_fires_again_on_the_next_day()
{
    EventLedger ledger;
    TEST_ASSERT_TRUE(claimIfDue(ledger, kAzanFajr, makeDayKey(2026, 12, 4), 300, 300, 2));
    TEST_ASSERT_FALSE(claimIfDue(ledger, kAzanFajr, makeDayKey(2026, 12, 4), 301, 300, 2));
    ledger = reboot(ledger);
    TEST_ASSERT_TRUE(claimIfDue(ledger, kAzanFajr, makeDayKey(2026, 12, 5), 301, 301, 2));
}

void test_late_boot_outside_window_does_not_fire()
{
    // Power returns 3 minutes after the Azan time: skipped (window = 2 min).
    EventLedger ledger;
    TEST_ASSERT_FALSE(claimIfDue(ledger, kAzanMaghrib, makeDayKey(2026, 12, 4), 1083, 1080, 2));
}

void test_events_are_independent()
{
    EventLedger ledger;
    const uint32_t day = makeDayKey(2026, 12, 4);
    TEST_ASSERT_TRUE(claimIfDue(ledger, kAzanIsha, day, 1140, 1140, 2));
    TEST_ASSERT_TRUE(claimIfDue(ledger, kIqamaBase + 5, day, 1140, 1140, 2));
    TEST_ASSERT_TRUE(claimIfDue(ledger, kCustomAlert, day, 1140, 1140, 1));
    TEST_ASSERT_FALSE(claimIfDue(ledger, kAzanIsha, day, 1141, 1140, 2));
}

void test_corrupted_ledger_is_rejected_and_cleared()
{
    EventLedger ledger;
    ledger.claim(kAzanFajr, 20261204u);
    uint8_t buf[EventLedger::kSerializedSize];
    ledger.serialize(buf, sizeof(buf));

    EventLedger out;
    uint8_t bad[EventLedger::kSerializedSize];

    memcpy(bad, buf, sizeof(bad));
    bad[10] ^= 0x01;  // payload bit flip -> CRC mismatch
    TEST_ASSERT_FALSE(out.deserialize(bad, sizeof(bad)));
    TEST_ASSERT_EQUAL_UINT32(0, out.lastDay(kAzanFajr));

    memcpy(bad, buf, sizeof(bad));
    bad[0] = 'X';  // wrong magic
    TEST_ASSERT_FALSE(out.deserialize(bad, sizeof(bad)));

    TEST_ASSERT_FALSE(out.deserialize(buf, sizeof(buf) - 1));  // truncated (partial write)
    TEST_ASSERT_FALSE(out.deserialize(nullptr, 0));            // missing file

    TEST_ASSERT_TRUE(out.deserialize(buf, sizeof(buf)));
    TEST_ASSERT_EQUAL_UINT32(20261204u, out.lastDay(kAzanFajr));
}

void test_out_of_range_ids_are_ignored()
{
    EventLedger ledger;
    TEST_ASSERT_FALSE(ledger.claim(EventLedger::kCapacity, 20261204u));
    TEST_ASSERT_FALSE(ledger.claim(kAzanFajr, 0));
}

void test_crc32_known_vector()
{
    const char* s = "123456789";
    TEST_ASSERT_EQUAL_HEX32(0xCBF43926u, crc32(reinterpret_cast<const uint8_t*>(s), 9));
}

int main()
{
    UNITY_BEGIN();
    RUN_TEST(test_trigger_window_matches_legacy_rule);
    RUN_TEST(test_fires_exactly_once_in_a_normal_day);
    RUN_TEST(test_no_duplicate_after_reboot_at_any_point_of_the_window);
    RUN_TEST(test_without_persistence_a_reboot_would_duplicate);
    RUN_TEST(test_fires_again_on_the_next_day);
    RUN_TEST(test_late_boot_outside_window_does_not_fire);
    RUN_TEST(test_events_are_independent);
    RUN_TEST(test_corrupted_ledger_is_rejected_and_cleared);
    RUN_TEST(test_out_of_range_ids_are_ignored);
    RUN_TEST(test_crc32_known_vector);
    return UNITY_END();
}

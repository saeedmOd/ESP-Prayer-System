#pragma once
// Duplicate-playback prevention, independent of hardware.
//
// The ledger remembers, per scheduled event, the calendar day (YYYYMMDD)
// on which the event last fired. The firmware persists the ledger to
// flash *before* playback starts, so an unexpected reboot or power
// failure inside the trigger window cannot replay the same event.

#include <stddef.h>
#include <stdint.h>

namespace athan {

enum EventId : uint8_t {
    kAzanFajr = 0,
    kAzanSunrise = 1,  // reserved (no Azan at sunrise)
    kAzanDhuhr = 2,
    kAzanAsr = 3,
    kAzanMaghrib = 4,
    kAzanIsha = 5,
    kIqamaBase = 6,  // kIqamaBase + prayer index (0..5)
    kMorningAdhkar = 12,
    kEveningAdhkar = 13,
    kKahf = 14,
    kQuranBaqarah = 15,
    kQuranBaqarahLast = 16,
    kQuranAyatKursi = 17,
    kQuranMaryam = 18,
    kCustomAlert = 19,
    kEventCount = 20
};

class EventLedger {
public:
    static constexpr size_t kCapacity = 24;
    static constexpr size_t kSerializedSize = 4 + 4 + kCapacity * 4 + 4;  // magic, header, days, crc

    EventLedger();

    void clear();

    uint32_t lastDay(uint8_t eventId) const;
    bool hasFired(uint8_t eventId, uint32_t dayKey) const;

    // Marks the event as fired on dayKey. Returns false if it was already
    // fired on that day or the id is out of range.
    bool claim(uint8_t eventId, uint32_t dayKey);

    // Binary format (little endian):
    //   "ALG1" | u8 version=1 | u8 capacity | u16 reserved | u32 days[capacity] | u32 crc32
    size_t serialize(uint8_t* out, size_t outSize) const;

    // Returns false (and leaves the ledger cleared) on any format/CRC error.
    bool deserialize(const uint8_t* in, size_t inSize);

private:
    uint32_t days_[kCapacity];
};

uint32_t crc32(const uint8_t* data, size_t len);

// Legacy trigger rule of the V1 scheduler: an event fires while
// eventMinute <= nowMinute <= eventMinute + windowMinutes - 1.
bool inTriggerWindow(int nowMinute, int eventMinute, int windowMinutes);

// True exactly once per (event, day): when inside the trigger window and
// not yet fired that day. On true the ledger is updated (caller persists).
bool claimIfDue(EventLedger& ledger, uint8_t eventId, uint32_t dayKey,
                int nowMinute, int eventMinute, int windowMinutes);

}  // namespace athan

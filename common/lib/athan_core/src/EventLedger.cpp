#include "EventLedger.h"

#include <string.h>

namespace athan {

namespace {

void putU32(uint8_t* p, uint32_t v)
{
    p[0] = static_cast<uint8_t>(v);
    p[1] = static_cast<uint8_t>(v >> 8);
    p[2] = static_cast<uint8_t>(v >> 16);
    p[3] = static_cast<uint8_t>(v >> 24);
}

uint32_t getU32(const uint8_t* p)
{
    return static_cast<uint32_t>(p[0]) | (static_cast<uint32_t>(p[1]) << 8) |
           (static_cast<uint32_t>(p[2]) << 16) | (static_cast<uint32_t>(p[3]) << 24);
}

}  // namespace

uint32_t crc32(const uint8_t* data, size_t len)
{
    uint32_t crc = 0xFFFFFFFFu;
    for (size_t i = 0; i < len; ++i) {
        crc ^= data[i];
        for (int b = 0; b < 8; ++b) {
            crc = (crc >> 1) ^ (0xEDB88320u & (0u - (crc & 1u)));
        }
    }
    return ~crc;
}

EventLedger::EventLedger()
{
    clear();
}

void EventLedger::clear()
{
    for (size_t i = 0; i < kCapacity; ++i) {
        days_[i] = 0;
    }
}

uint32_t EventLedger::lastDay(uint8_t eventId) const
{
    return eventId < kCapacity ? days_[eventId] : 0;
}

bool EventLedger::hasFired(uint8_t eventId, uint32_t dayKey) const
{
    return eventId < kCapacity && dayKey != 0 && days_[eventId] == dayKey;
}

bool EventLedger::claim(uint8_t eventId, uint32_t dayKey)
{
    if (eventId >= kCapacity || dayKey == 0 || days_[eventId] == dayKey) {
        return false;
    }
    days_[eventId] = dayKey;
    return true;
}

size_t EventLedger::serialize(uint8_t* out, size_t outSize) const
{
    if (out == nullptr || outSize < kSerializedSize) {
        return 0;
    }
    memcpy(out, "ALG1", 4);
    out[4] = 1;  // version
    out[5] = static_cast<uint8_t>(kCapacity);
    out[6] = 0;
    out[7] = 0;
    for (size_t i = 0; i < kCapacity; ++i) {
        putU32(out + 8 + i * 4, days_[i]);
    }
    const size_t body = 8 + kCapacity * 4;
    putU32(out + body, crc32(out, body));
    return kSerializedSize;
}

bool EventLedger::deserialize(const uint8_t* in, size_t inSize)
{
    clear();
    if (in == nullptr || inSize != kSerializedSize) {
        return false;
    }
    if (memcmp(in, "ALG1", 4) != 0 || in[4] != 1 || in[5] != kCapacity) {
        return false;
    }
    const size_t body = 8 + kCapacity * 4;
    if (crc32(in, body) != getU32(in + body)) {
        return false;
    }
    for (size_t i = 0; i < kCapacity; ++i) {
        days_[i] = getU32(in + 8 + i * 4);
    }
    return true;
}

bool inTriggerWindow(int nowMinute, int eventMinute, int windowMinutes)
{
    if (windowMinutes < 1) {
        return false;
    }
    return nowMinute >= eventMinute && nowMinute <= eventMinute + windowMinutes - 1;
}

bool claimIfDue(EventLedger& ledger, uint8_t eventId, uint32_t dayKey,
                int nowMinute, int eventMinute, int windowMinutes)
{
    if (!inTriggerWindow(nowMinute, eventMinute, windowMinutes)) {
        return false;
    }
    return ledger.claim(eventId, dayKey);
}

}  // namespace athan

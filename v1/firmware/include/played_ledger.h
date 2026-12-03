#ifndef PLAYED_LEDGER_H
#define PLAYED_LEDGER_H

#include <stdint.h>

// Persistent "already played today" ledger (LittleFS /played.bin).
// Prevents duplicate Azan/Iqama/scheduled audio after an unexpected
// reboot or power failure inside the trigger window.

void played_ledger_init();

// True exactly once per (event, day) while now is inside the trigger
// window. When it returns true the ledger has already been written to
// flash, so playback may start.
bool played_ledger_claim(
    uint8_t eventId,
    int nowMinute,
    int eventMinute,
    int windowMinutes
);

#endif

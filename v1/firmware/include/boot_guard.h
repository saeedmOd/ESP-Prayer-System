#ifndef BOOT_GUARD_H
#define BOOT_GUARD_H

// Boot-loop detection and safe mode (OTA recovery strategy).
//
// ESP8266 OTA replaces the running image (the bootloader copies the new
// image over the old one), so there is no automatic rollback. Instead:
//   - consecutive crash resets (exception / watchdog) are counted in RTC
//     user memory (survives resets, cleared by power-on);
//   - after BOOT_GUARD_CRASH_LIMIT consecutive crashes the firmware starts
//     in SAFE MODE: only Wi-Fi + password-protected ArduinoOTA + serial run,
//     so a corrected image can be installed;
//   - after BOOT_GUARD_STABLE_MS of uptime the counter is cleared;
//   - a power cycle always clears the counter and retries normal mode.

#include <stdint.h>

#define BOOT_GUARD_CRASH_LIMIT 3
#define BOOT_GUARD_STABLE_MS   120000UL

void boot_guard_begin();     // call first in setup()
void boot_guard_loop();      // call every loop
bool boot_guard_safe_mode();
uint32_t boot_guard_crash_count();
const char* boot_guard_reset_reason();

#endif

# P1-08 Framework: current configuration vs approved direction (no migration)

Status: **Documentation only. No firmware is migrated and no dependency is installed.**
Approved direction (2026-12-04): **ESP-IDF with Arduino as a component** for the ESP32 family, preserving D15 where applicable.

## 1. What exists today [V]
| Item | Value | Evidence |
|---|---|---|
| Product using it | V1 only (ESP8266) | `v1/firmware/platformio.ini` |
| Build system | PlatformIO, `framework = arduino` | same |
| Platform / core | `platformio/espressif8266@4.2.1`, framework-arduinoespressif8266 3.30102.0 (core 3.1.2), toolchain-xtensa 2.100300.220621 | same |
| Library pinning | exact versions (`owner/name@x.y.z`) | same |
| Host tests | `env:native`, Unity, zig-based g++ wrapper | `v1/docs/BUILD_AND_TEST.md` |
| ESP32 code | **none** (`v2/README.md` placeholder) | repo tree |
**D15** ("Arduino-ESP32 3.x, exact tested version pinned") has never been implemented: there is no ESP32 project yet. Changing the direction affects no existing file.

## 2. D15 vs approved direction
| Aspect | D15 as written (Arduino-ESP32 3.x via the Arduino build) | Approved: ESP-IDF + Arduino component | D15 preserved? |
|---|---|---|---|
| Arduino API (`Arduino.h`, Wire, SPI, WiFi, Arduino libraries) | yes | yes (`espressif/arduino-esp32` as IDF component [S: Espressif docs]) | **yes** |
| Version pinning | Arduino-ESP32 exact version | Arduino-ESP32 exact version **plus** the matching exact ESP-IDF version (3.0.x↔IDF 5.1, 3.1.x↔5.3, 3.2.x↔5.4, 3.3.x↔5.5 [S: arduino-esp32 release notes]) | **yes, extended** |
| Bootloader | prebuilt with the Arduino core | built from source with project `sdkconfig` | changed (intended) |
| App rollback (`CONFIG_BOOTLOADER_APP_ROLLBACK_ENABLE`), anti-rollback | limited by prebuilt configuration [S] | configurable [DS] | gained |
| Secure Boot V2, flash encryption, signed apps without secure boot | not configurable in the prebuilt bootloader [S] | configurable [DS] | gained |
| Partition table | custom CSV possible | custom CSV | same |
| FreeRTOS tasks, priorities, core pinning, watchdog config | partially exposed | full `sdkconfig` control | gained |
| OTA API | Arduino `Update` / HTTPUpdate | `esp_ota_*`, `esp_https_ota` (Arduino `Update` remains available) | gained |
| Build tool | Arduino CLI or PlatformIO | `idf.py`/CMake (official). Whether the PlatformIO `espressif32` platform supports the exact pinned IDF + Arduino-component combination is **[OPEN — to verify before choosing]** | decision in Phase 3 |
| Host unit tests | PlatformIO native | unchanged (core libraries are framework-independent) | same |

## 3. Consequences and open points
1. Two build systems coexist: V1 stays on PlatformIO/ESP8266 (frozen, 09); ESP32 products use the IDF toolchain.
2. Arduino libraries must be checked one by one against the pinned Arduino-ESP32 3.x API (e.g. I²S API changes in 3.x) — task for P3.
3. Exact versions are chosen in P3 after the dev-kit test. Proposed default: the newest Arduino-ESP32 3.3.x with its matching ESP-IDF 5.5.x, pending verification.
4. No code is migrated from V1. ESP32 code is written fresh on top of the reusable core (`AthanTime`, `EventLedger` design, prayer engine after validation).

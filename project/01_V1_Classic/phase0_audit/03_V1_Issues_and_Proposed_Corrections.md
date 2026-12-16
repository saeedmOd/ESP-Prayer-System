# 03 — V1 Identified Issues and Proposed Corrections

Severity: **S1** = prevents function/safety, **S2** = reliability/requirement gap, **S3** = maintainability.
Nothing below has been applied to the repository. Proposed work happens on a new branch (`v1-stabilize`, created from tag `v1.11.5`) after approval.

## A. Firmware ↔ hardware mapping

| ID | Sev | Applies to | Finding | Proposed correction |
|---|---|---|---|---|
| A1 | S1 | V1-PCB | Pin map differs between field hardware (NodeMCU) and the PCB | Add `include/board_profile.h` with `BOARD_NODEMCU_V1` (current pins, default) and `BOARD_PCB_V1` (DT=GPIO16, buzzer=GPIO15, STOP=GPIO0) selected by a PlatformIO env flag. Field units keep the unchanged pin map. |
| A2 | S1 | V1-PCB | DFPlayer UART swapped on PCB (02 rows 3–4) | **Fix in the schematic** (swap the `GPIO12`/`GPIO14` connections of R16/R1) so both hardware variants share the firmware's existing mapping. Alternative: swap pins in the `BOARD_PCB_V1` profile. |
| A3 | S2 | both | STOP button disabled; docs give D0, D2 | PCB profile: FLASH key (GPIO0) as STOP after boot (sampled only after `setup()`; a press during power-on still selects download mode). NodeMCU profile: GPIO16 with external 10 kΩ pull-up (GPIO16 has no internal pull-up, no interrupt [DS esptool / Arduino core]). |
| A4 | S2 | V1-NodeMCU | GPIO15 (encoder DT) and GPIO0 (buzzer) are boot-strap pins | Bench-verify 20 cold boots with encoder at different detents and buzzer connected. Desk estimate for GPIO0 with a 12 kΩ board pull-up and 1 kΩ base resistor: $V_{GPIO0}\approx V_{BE}+ \frac{3.3-V_{BE}}{13\,k\Omega}\cdot 1\,k\Omega \approx 0.85\,V$ [CALC, assumed values] — at the LOW/HIGH threshold boundary. |
| A5 | S2 | V1-PCB | OLED header SCL on TXD0 | Move OLED pin 3 to GPIO5 (shared I²C bus). |
| A6 | S3 | V1-PCB | BUTTON2 header labels (Test Athan / Reset WiFi / Mute) do not match RESET/EN wiring | Remove header or redesign (no free GPIOs on ESP8266 → use a PCF8574 on I²C, see C2). Rename net `GPIO3` → `EN`. |

## B. Firmware reliability

| ID | Sev | Finding [CODE] | Proposed correction |
|---|---|---|---|
| B1 | S1 | Prayer scheduler, DFPlayer, display start only after Wi-Fi **and** NTP succeed (`main.cpp initialize_network_services`) → no Athan without internet | Split init: local services (display, DFPlayer, prayer) always start; network services start independently. Prayer scheduling enabled when *any* valid time source exists (RTC or NTP). |
| B2 | S1 | No offline time source | DS3231 (see C1); on boot read RTC → `settimeofday()`; on NTP success write RTC; track "time valid" flag (DS3231 OSF bit). |
| B3 | S2 | Duplicate Athan after reboot: `azanPlayed[]` flags are RAM-only and trigger window is 2 min (`prayer.cpp` ~L914) | Persist `lastPlayedEventId = YYYYMMDD*10+prayerIndex` (LittleFS or RTC SRAM-less: use LittleFS small file, written *before* playback). Skip events whose ID ≤ persisted ID. |
| B4 | S2 | `time_init()` blocks up to 15 s; DFPlayer init/commands use `delay(500/300/100)` | Convert to non-blocking state machines (millis-based). |
| B5 | S2 | Busy state is a 15 s timer (`dfplayer_is_busy`) | Read DFPlayer BUSY (LOW = playing [DS DFRobot wiki https://wiki.dfrobot.com/dfr0299/]) — see B5 hardware note below. |
| B6 | S2 | MQTT is a stub: no `connect()`/`subscribe()`/`publish()`; uses `#define MQTT_SERVER "192.168.0.100"` not stored settings | Implement: settings-driven broker, non-blocking reconnect with back-off, LWT `availability` topic, command subscription, state publishing, Home Assistant discovery (doc: https://www.home-assistant.io/integrations/mqtt). |
| B7 | S2 | ArduinoOTA has no password unless user sets one; HTTP OTA without signature, no post-update health check | Require OTA password (generate on first boot), HTTP OTA → verify MD5/SHA256 supplied with the image; keep previous image fallback procedure documented (ESP8266 has no automatic rollback). |
| B8 | S2 | Encoder polled in `loop()` | Use CHANGE interrupt on CLK (GPIO13) + quadrature state table; DT may be on GPIO16 (read only). |
| B9 | S3 | `high_latitude_rule` stored but unused; "UAE" method parameters marked "approx" | Validate calculated times against the official authority table for the target city over 12 months in a host-side unit test. |
| B10 | S3 | Library versions not pinned; no tests; `version.h` = 1.11.4 vs tag 1.11.5; dead `sensor_manager.h` | Pin versions in `platformio.ini`, add `test/` native tests for PrayerTimes + scheduler, sync version, delete dead header. |
| B11 | S3 | Docs inconsistent (`hardware.h`, `netlist.csv`, `connection-map.md`, `BOM.md` says active buzzer while firmware drives `tone()`) | Single source of truth: generate pin docs from `board_profile.h`. |

### B5 hardware note — DFPlayer BUSY on A0
- BUSY idles ≈ 3.3 V and goes LOW while playing [DS DFRobot wiki/datasheet; level to be bench-measured].
- **Bare ESP-12F (PCB):** TOUT range 0–1.0 V [DS esptool/Ai-Thinker]. Existing divider R11 100 kΩ / R9 47 kΩ gives $3.3\cdot\frac{47}{147}=1.055\,V$ [CALC] — over range. Use R9 = 33 kΩ: $3.3\cdot\frac{33}{133}=0.82\,V$ [CALC]; threshold in firmware ≈ 0.4 V (ADC ≈ 400 counts).
- **NodeMCU:** A0 already has an on-board divider (≈ 0–3.2 V input range on common boards [UNVERIFIED for the specific board]) → BUSY can connect directly.
- Sample A0 at ≤ 10 Hz: frequent `analogRead()` is a known cause of ESP8266 Wi-Fi disruption [research note esp8266.md].
- Conflict: A0 is currently routed to ICSP pin 5 (`ADC_EX`). Decision required (08 D5).

## C. Hardware additions for V1

| ID | Sev | Item | Proposal |
|---|---|---|---|
| C1 | S1 (req.) | DS3231 RTC | Address 0x68 [DS ds3231.pdf], shares I²C with LCD backpack (0x27 or 0x3F) → no conflict. VCC 2.3–5.5 V → run at 3.3 V. Primary CR2032 directly on VBAT; datasheet states no reverse-charge protection components needed [DS]. **If a ZS-042-style module is used:** these modules commonly include a charging diode + resistor intended for LIR2032; with a CR2032 remove it [UNVERIFIED for your module — inspect]. RTClib is already in `lib_deps`. |
| C2 | S2 | Extra buttons (Test Athan / Mute / Wi-Fi reset) | PCF8574 at 0x20 (must differ from LCD backpack 0x27/0x3F); max 100 kHz I²C [DS ti.com/lit/ds/symlink/pcf8574.pdf] → bus clock 100 kHz. |
| C3 | S2 | 5 V I²C pull-ups | LCD backpack modules usually pull SDA/SCL to their 5 V supply; ESP8266 is a 3.3 V device. Remove backpack pull-ups or add a level shifter; bench-check the module [UNVERIFIED]. |
| C4 | S1 (safety) | V1-PCB mains section (HLK module, fuse, MOV, AC terminal) | Before any fabrication: creepage/clearance review, slot between mains and SELV, AC terminal separated from DC jack (currently overlapping footprints). Not part of V2 (V2 = external certified adapter). |
| C5 | S2 | V1-PCB layout | ESP-12F antenna under the LCD; overlapping footprints (DC12/AC1, U18/C7, R7/R20); silkscreen outside outline; board unrouted. |
| C6 | S2 | 12 V DC jack only feeds an LED | Remove or add a 12→5 V converter (decision 08 D4). |

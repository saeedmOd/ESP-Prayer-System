# V1 Phase 1 — Stabilization Report (branch `v1-stabilize`)

Status: **firmware changes complete, build- and host-test verified. NOT hardware-validated.**
Nothing in this document is a physical test result unless explicitly stated; no physical tests were run in Phase 1.

## 1. Baseline and branch
| Item | Value |
|---|---|
| Baseline | tag `v1.11.5`, commit `bff807e029b686a8784aa6e6f442b016e14edbd0` (unchanged; `main` untouched, nothing pushed) |
| Branch | `v1-stabilize` (local) |
| Baseline NodeMCU image | `firmware.bin` sha256 `d67f377e…6653`, RAM 47,808 B, Flash 525,501 B (archived with the audit) |
| Firmware version string | `1.12.0-rc1` (v1.11.5 still reported `1.11.4`) |

Commits (oldest first):

| Commit | Content | NodeMCU image check |
|---|---|---|
| `b58148a` | Monorepo restructure (`v1/`, `v2/`, `common/`) — pure move | byte-identical to v1.11.5 |
| `dc052cf` | Item 1 — scheduling independent of Wi-Fi/NTP | builds |
| `765ea54` | Item 2 — RTC (DS3231) timekeeping, offline operation | builds |
| `14d288e` | Item 3 — persistent duplicate-playback ledger | builds |
| `5a93f22` | Item 4 — working MQTT + Home Assistant discovery | builds |
| `a80dd34` | Item 5 — OTA password, MD5 validation, boot-loop safe mode | builds |
| `cd54bad` | Item 6 — non-blocking DFPlayer, shuffle fix | builds |
| `82635a6` | Item 7 — board profiles + generated GPIO doc | byte-identical to previous commit |
| `f5c80cf` | Item 8 — pinned versions | byte-identical; reproducible from empty cache (2×) |
| `14c854b` | Item 9 — native unit tests; engine moved to `common/` | engine code instruction-identical |
| `165880a` | Fix `getHourMinute()` for negative input (found by item-9 tests) | equivalence test over 0–48 h |
| (docs commit) | Version string, warning cleanup, documentation | — |

## 2. Corrections

### Item 1 — Prayer scheduling independent of Wi-Fi and NTP
*Before:* `main.cpp` started DFPlayer, prayer scheduler and display only after Wi-Fi **and** NTP succeeded; without internet there was no Athan at all. `time_init()` blocked up to 15 s and was retried from `loop()`.
*After:* local services (display, DFPlayer, prayer) start at boot; network services (OTA, MQTT) start when Wi-Fi connects. `prayer_loop()` and the menu run every loop and simply wait while no valid time exists. SNTP runs in the background (no waiting).
*Also fixed:* the ESP8266 core's `getLocalTime(&tm)` busy-waits **up to 5 s** when the clock is unset (verified in the core source). Every call site (prayer, display, API client, time manager) now uses `time_get_local()`, which returns immediately.

### Item 2 — RTC-based timekeeping
- `common/lib/athan_core/AthanTime`: pure decision logic (plausible epoch ≥ 2024-01-01, boot decision, RTC rewrite rule, resync rule).
- `rtc_manager`: optional DS3231 at 0x68 via RTClib (already a v1.11.5 dependency). Auto-detected; firmware behaves as before if absent.
- Boot: TZ set + SNTP started, then the system clock is set from the RTC if the RTC is present, its oscillator-stop flag is clear and its content is plausible.
- Every SNTP sync rewrites the RTC when it is invalid, lost power or differs by ≥ 2 s. Without NTP for 6 h, the system clock is re-disciplined from the RTC hourly.
- Time source (`ntp`/`rtc`/`none`) published over MQTT.
- **Hardware note:** the NodeMCU field unit has no DS3231. Offline operation after a power failure requires fitting one (see validation plan).

### Item 3 — No duplicate Athan after reboot / power failure
- `EventLedger` (shared core): for each of 20 scheduled events the day (YYYYMMDD) it last fired; binary format with magic, version and CRC-32.
- Firmware `played_ledger`: the ledger is written to LittleFS (`/played.bin`, temp file + rename) **before** playback starts. A corrupt or missing file starts an empty ledger (logged).
- All triggers in `prayer.cpp` (Azan ×5, Iqama ×5, morning/evening Adhkar, Kahf, 4 Quran items, custom alert) claim the ledger; the original trigger windows (2 min; exact minute for the custom alert) and enable conditions are unchanged.
- If flash writing fails, playback still happens (a missed Athan is considered worse than a possible duplicate) and an error is logged.
- Limitation: custom-alert *repeats* are RAM-only and are not resumed after a reboot.

### Item 4 — MQTT
*Before:* `mqtt_loop()` returned when not connected and nothing called `connect()`/`subscribe()`/`publish()`; the broker was a compile-time constant (`192.168.0.100`). MQTT never worked.
*After:* broker, port, user, password and topic prefix from settings (`mqtt.*`, web UI network page). Reconnect with back-off 5 s → 120 s (2 s TCP timeout). Topics:

| Topic | Direction | Content |
|---|---|---|
| `<base>/status` | publish, retained, LWT | `online` / `offline` |
| `<base>/state` | publish, retained, every 30 s | time, date, time source, next prayer + time + countdown, volume, audio state, RSSI, IP, heap, firmware |
| `<base>/event` | publish | AUDIO and SYS log events (queued from any context, sent from `loop()`) |
| `<base>/cmd` | subscribe | `stop`, `test_azan`, `volume <0-30>`, `status`, `restart` |

Home Assistant discovery (retained): sensors *Next prayer*, *Next prayer time*, *Time source*, *Wi-Fi signal*; buttons *Stop audio*, *Test Azan*; number *Volume*.
Default broker changed from `192.168.0.100` to empty (= not configured). Format strings are kept in flash to protect the heap.
**Security note:** `restart` over MQTT and the unauthenticated web UI mean anyone with broker/LAN access can control the device.

### Item 5 — OTA security, validation, recovery
- `ota.enable` is now honoured (ArduinoOTA was always started before).
- **Network OTA starts only when an OTA password is set** (secure default). Set it without touching the web assets:
  `curl -X POST http://<device>/api/settings/network -H "Content-Type: application/json" -d '{"otaPassword":"<8-32 chars>"}'` (device restarts). `GET` returns only `otaPasswordSet`. Development builds can use `-D OTA_ALLOW_NO_PASSWORD`. With PlatformIO espota uploads add `--auth=<password>`.
- Image validation: ArduinoOTA authenticates with the password; the core verifies the MD5 sent by espota and the 0xE9 image header before activating. The (currently unused) HTTP pull update now **requires** the image MD5 (`Update.setMD5`).
- Recovery: ESP8266 OTA overwrites the running image (no automatic rollback). `boot_guard` counts consecutive exception/watchdog resets in RTC user memory (block 64, outside the eboot area). After 3 the device boots in **safe mode** (Wi-Fi + password-protected OTA + serial only) so a corrected image can be installed; the counter clears after 120 s stable uptime or any power-on. Keep the previous `firmware.bin` of every release for serial re-flashing.
- Limitation: the web UI has no authentication, so a LAN client can change the OTA password via the API. Web authentication is recommended as a follow-up.

### Item 6 — Blocking delays
- DFPlayer commands are queued and sent from `dfplayer_loop()` ≥ 100 ms apart; callers (including async web handlers, where `delay()` is not permitted) never block.
- DFPlayer initialisation is a non-blocking state machine (previously ~3.7 s blocking). Finding: with ACK disabled the DFRobot library's `begin()` always reports success even with no module; the ready semantics are kept (to avoid silencing field units with non-answering clones) and whether the module actually replied is now recorded.
- **Bug fixed:** "shuffle" playback blocked the web handler and broke out of its wait after 100 ms, so it skipped straight to the last file. It now uses the non-blocking sequential machinery with a Fisher-Yates order.
- `stop_audio()` discards queued commands so Stop is sent next.
- Remaining delays (documented, bounded, not in the scheduling path): 300 ms before the start-up tone, restart paths, 100–400 ms during Wi-Fi mode switches, 10 ms inside each DFRobot library send.

### Item 7 — GPIO assignments and documentation
- `include/board_profile.h` is the only place pins are assigned: `BOARD_NODEMCU_V1` (default, `env:nodemcu`, values identical to v1.11.5) and `BOARD_ESP12F_PCB_V1` (`env:esp12f_pcb_v1`, boot-safe map per decision D1).
- `v1/docs/GPIO_MAP.md` is generated from the header by `v1/tools/check_gpio_docs.py` (verify mode fails on drift; checked to detect a tampered table).
- Legacy pin documents marked superseded; contradictory STOP-button rows in `netlist.csv` corrected.

### Item 8 — Pinned dependencies, reproducible builds
`platformio/espressif8266@4.2.1`, framework 3.30102.0 (Arduino core 3.1.2), toolchain-xtensa 2.100300.220621; all libraries pinned to exact versions (RTClib 2.1.4, NTPClient 3.2.1, ArduinoJson 7.4.3, PubSubClient 2.8.0, LiquidCrystal_I2C 1.1.4 (marcoschwartz), ESPAsyncWebServer-esphome 3.4.0, ESPAsyncTCP-esphome 2.0.0, DFRobotDFPlayerMini 1.0.6, Adafruit BusIO 1.17.4). The library-name ambiguities warned by PlatformIO in the baseline are gone. Two builds from an empty `.pio` produced identical images.
Note: the libraries used to build the firmware currently in the field are unknown (v1.11.5 did not pin them).

### Item 9 — Automated tests
`pio test -e native` — 3 suites, **23 test cases, all passing** (host tests of the shared logic; see §5).

### Additional fix
`getHourMinute()` returned an invalid pair (e.g. `18:-29`) when the engine produced the −24 h-shifted values it emits on some dates (equation-of-time wrap). Scheduling was unaffected (only `hour*60+minute` is used); the pair is now normalised. An equivalence test shows no change for any input in 0–48 h (1 s steps).

## 3. Before / after GPIO mapping
See `v1/docs/GPIO_MAP.md` (generated). Summary:

| Signal | v1.11.5 | NodeMCU profile | ESP-12F PCB profile |
|---|---|---|---|
| Encoder CLK | GPIO13 | GPIO13 | GPIO13 |
| Encoder DT | GPIO15 (strap) | GPIO15 (unchanged) | **GPIO16** (external pull-up) |
| Encoder SW | GPIO2 (strap) | GPIO2 | GPIO2 |
| STOP | defined on GPIO4/SDA, disabled | not fitted | **GPIO0 FLASH key** (after boot) |
| Buzzer | GPIO0 (strap) | GPIO0 (unchanged) | **GPIO15** |
| DFPlayer ESP-RX / ESP-TX | GPIO12 / GPIO14 | unchanged | unchanged; **schematic must be corrected (D2)** |
| I²C | GPIO4 / GPIO5 | unchanged, + optional DS3231 | same |

## 4. Build results (PlatformIO, this workstation)
| Target | Result | RAM (static) | Flash | Image sha256 |
|---|---|---|---|---|
| v1.11.5 baseline `nodemcu` | SUCCESS | 47,808 B (58.4 %) | 525,501 B (50.3 %) | `d67f377e…6653` |
| v1-stabilize `nodemcu` | SUCCESS | 49556 B (60.5 %) | 539229 B (51.6 %) | `b9e3bb58b3f0bb19e097400e795a1bf9e878362f8f73b745887cf5984b9a6a28` |
| v1-stabilize `esp12f_pcb_v1` | SUCCESS | 49548 B (60.5 %) | 539377 B (51.6 %) | `287d6dec88fd079517c0b29d7d5d5280b117867596ffc971cb0331f49d9913f4` |

Static RAM grew by ≈ 1.7 KB (MQTT state, DFPlayer queue, ledger); free heap at run time must be measured on hardware (the history of v1.11.x contains several OOM fixes).
Compiler warnings: no new warnings in changed code relative to the baseline set.

## 5. Automated test results (host, Unity, `env:native`)
| Suite | Cases | Result | What it covers |
|---|---|---|---|
| `test_prayer_engine` | 5 | PASSED | Engine vs independent astral 3.2 (NOAA) reference: 7 dates × 6 times (Al Ain, Cairo, MWL/Shafii), max error 0.95 min, mean 0.23 min, tolerance 2 min; ordering; tune offsets; `getHourMinute` rounding/wrap; equivalence with v1.11.5 for 0–48 h |
| `test_time_recovery` | 8 | PASSED | plausible-epoch bounds; boot with no RTC / valid RTC / lost power / implausible content; RTC rewrite after NTP; resync policy; day keys |
| `test_scheduler` | 10 | PASSED | legacy trigger windows; exactly once per day at 1 Hz evaluation; simulated reboot at every minute of the window; next-day firing; late boot skip; event independence; corrupted/truncated/missing ledger; CRC-32 known vector |

A mutation check (ledger same-day check removed) made 4 scheduler tests fail, confirming the suite detects duplicate playback.
Host compiler used: Zig 0.13.0 (`zig cc/c++`, x86_64-windows-gnu) through gcc/g++ wrapper scripts.

## 6. Not verified / remaining work
See `HARDWARE_VALIDATION_PLAN.md`. In short: nothing has run on an ESP8266 yet; RTC, ledger persistence, MQTT, OTA, safe mode, DFPlayer queue timing and boot-strap behaviour all need bench tests on the NodeMCU field unit before deployment. The ESP-12F PCB profile is untested. Its schematic has been corrected in EasyEDA project `Dfplayer_Athan_V1_revB` (D2 UART, D8 mains removed; see `v1/hardware/easyeda/revB/`); the PCB has not been updated, routed or fabricated.

## 7. Known limitations (accepted with Phase 1)
1. **At-most-once playback.** The played-ledger is committed to flash *before* audio starts. A power failure or
   reset after the commit but before (or during) playback means that Athan is **missed**, not repeated. This is the
   intended trade-off (no duplicates); it is not exactly-once delivery.
2. **MD5 is an integrity check, not authenticity.** MD5 (ArduinoOTA/espota and the HTTP pull update) detects corrupted
   transfers; it does not prove who built the image. Anyone who knows the OTA password — or can change it — can
   install firmware. Signed images (e.g. the ESP8266 core's signed-update support) are not implemented.
3. **OTA is not production-secure** while the web interface is unauthenticated: a LAN client can set a new OTA
   password through `/api/settings/network` and then upload firmware. Web authentication is a prerequisite for
   calling OTA secure.
4. **DS3231 offline recovery is unvalidated.** The RTC code path is build- and unit-tested only. Offline time
   recovery is not validated until a DS3231 is physically installed on the NodeMCU field unit and the tests in
   `HARDWARE_VALIDATION_PLAN.md` (A4, A5, B1–B3) pass.

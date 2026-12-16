# ESP Prayer System — Product-Family Audit, Architecture Proposal and Roadmap

Date: 2026-12-04 · Type: **AUDIT & EVALUATION ONLY** (no implementation)
Repository audited: local clone `work/ESP-Prayer-System`, branch `v1-stabilize` @ `a83ec41` (read-only), plus `main`/`v1.11.5` @ `bff807e` (reference only).
This file and `RESEARCH_EVIDENCE_RAW_2026-12-04.md` are **new files in the working-folder audit area, outside the repository**. No existing file, schematic, PCB, firmware, dependency, branch or tag was changed. No device was touched.

## Evidence classification used in this report

| Tag | Meaning |
|---|---|
| **[V]** | VERIFIED — read directly from the repository, or fetched directly from the primary source during this audit |
| **[DS]** | Datasheet/manufacturer document value obtained through search summaries with the source URL listed; must be re-read in the PDF before any design freeze |
| **[S]** | Secondary source (news, third-party site) — not authoritative |
| **[C]** | CALCULATED — desk calculation, not a measurement |
| **[A]** | ASSUMPTION — engineering assumption, to be confirmed |
| **[R]** | RECOMMENDATION / PROPOSAL — requires owner approval |
| **[NP]** | NOT PERFORMED — test or check not yet executed |
| **[OPEN]** | Unresolved item / missing information |

---

## 0. Decisions the owner must make first (blocking items)

| # | Issue | Why it blocks | Recommendation [R] |
|---|---|---|---|
| **DF-1** | **V2 processor conflict.** Phase 0 (accepted) defined V2 = **ESP32-S3-WROOM-1 N16R8** (`audit/Phase0/04_V2_Component_List.md`, `05_V2_ESP32-S3_GPIO_Allocation.md`). The new plan states V2 = **ESP32-C3**. | GPIO, memory, display, framework and PCB choices all depend on it. | Keep **ESP32-S3** for V2 and Living Room (PSRAM, 2×I2S, RGB LCD, 36 GPIO). Use **ESP32-C3** for Room Mini and DIN Basic, *after* a dev-kit resource test (§D.3). If V2 must be C3, its feature set must be reduced to the "C3 budget" in §D.3. |
| **DF-2** | **Framework.** D15 approved Arduino-ESP32 3.x. Signed apps, anti-rollback, Secure Boot V2 and flash encryption are configured in the ESP-IDF bootloader/Kconfig; the Arduino prebuilt bootloader may not expose them [S, Espressif OTA docs linked in evidence]. | Secure update design (§C.6). | Use **ESP-IDF with Arduino as an IDF component** (keeps Arduino libraries) or pure ESP-IDF for the ESP32 family. Decision needed before Phase 3 code starts. |
| **DF-3** | **Repository has no LICENSE file** [V: `git ls-tree` shows no LICENSE/COPYING]. | Default "all rights reserved" for contributors/users; also affects which third-party licences can be combined (e.g. GPL-3.0 snapclient). | Owner chooses a licence (or explicitly keeps the project proprietary) before third-party code is integrated. |
| **DF-4** | **Prayer-engine provenance.** `common/lib/prayer_engine/src/PrayerTimes.cpp` has no author/licence header [V]; its method table (Jafari, Karachi, ISNA, MWL, Makkah, Egypt, Tehran) has the same structure as PrayTimes.org. PrayTimes is MIT from v3.0.0 [S: praytimes.org changelog]; licence of earlier versions not verified here [OPEN]. | Licence compliance for a commercial product family. | Owner confirms whether the file was derived from third-party code. If unknown, replace with an engine of known licence (§G) after validation. |
| **DF-5** | **Friday-sermon content rights.** Awqaf content copyright remains with Awqaf; a third-party mirror states this explicitly [V: sermons.islamic.network/api]. No official API found [S]; official archive formats could not be verified (JS-rendered page) [V]. | Automatic download and especially **redistribution through our GitHub/home server**. | Write to Awqaf for permission/terms before enabling automatic sermon download (§G.4). Feature stays disabled by default until then. |
| **DF-6** | **DIN Rail "no controls" vs recovery.** No buttons are allowed, but a device with a corrupted config/password needs a factory-reset path. | Serviceability, security. | Factory reset only through the **service connector** (USB/UART, tool-assisted) — not a user control. Confirm. |
| **DF-7** | **V1 and shared code.** V1 already links `common/lib` [V: `v1/firmware/platformio.ini`, `lib_extra_dirs = ../../common/lib`]. Any future change in `common/lib` changes V1 builds. | "Do not break V1" requirement. | Freeze V1 to a **tagged snapshot** of `common/lib` (or a vendored copy) before shared code evolves for ESP32 products. |

---

## A. Current project audit

### A.1 Repository structure (branch `v1-stabilize` @ `a83ec41`) [V]

251 tracked files. Working tree clean before and after this audit.

| Path | Content | Status |
|---|---|---|
| `README.md` | Monorepo index (v1/, common/, v2/) | current |
| `common/lib/prayer_engine/` | `PrayerTimes.h/.cpp` — solar calculation, 9 methods incl. "UAE", Shafii/Hanafi, high-lat rules, per-prayer tune | shared, host-tested |
| `common/lib/athan_core/` | `AthanTime.*` (RTC/NTP boot-time arbitration, plausibility), `EventLedger.*` (CRC-32 persisted duplicate-prevention ledger, trigger windows) | shared, host-tested, hardware-independent |
| `v1/firmware/` | PlatformIO project: envs `nodemcu`, `esp12f_pcb_v1`, `native`; 21 `.cpp` modules (web_server 128 kB, storage 74 kB, settings 45 kB, prayer 26 kB, dfplayer 23 kB, …) | V1 field firmware (1.12.0-rc1) |
| `v1/firmware/test/` | 3 Unity suites (prayer_engine, scheduler, time_recovery) — 23 cases | passed on host (Phase 1) |
| `v1/firmware/data/` | `config.json`, `audio.json`, `prayer.json`, web UI | LittleFS image |
| `v1/docs/` | `PHASE1_STABILIZATION.md`, `GPIO_MAP.md` (generated), `HARDWARE_VALIDATION_PLAN.md`, `BUILD_AND_TEST.md`, interim programming procedure | current |
| `v1/hardware/` | diagrams, legacy pcb docs, `easyeda/revB … revB6_1a` review packages, ICSP analysis | schematic-level only |
| `v1/tools/` | `check_gpio_docs.py`, `gen_prayer_reference.py` | |
| `v1/validation/nodemcu/` | backup/rollback package, dry-run records | awaiting physical COM7 identification |
| `v2/README.md` | "Placeholder … ESP32-S3 platform" | **no code, no hardware** |
| `.continue/agents` | editor agent config | not product content |

`main` / `origin/main` / tag `v1.11.5` = `bff807e` (original flat layout) — untouched [V].

### A.2 V1 status

| Item | Status |
|---|---|
| Firmware | Phase 1 stabilised: offline RTC scheduling, ledger duplicate prevention, MQTT + HA discovery, OTA password gate, non-blocking audio, pinned deps, 23 host tests PASSED [V: `v1/docs/PHASE1_STABILIZATION.md` §4–5]. Builds: nodemcu 539 229 B flash / 49 556 B RAM [V]. |
| Physical validation | **NOT PERFORMED** — nothing has run on an ESP8266 from this branch [V: same doc §6]. |
| Field-unit backup | Waiting for owner's physical COM7 identification [V: decision record]. |
| ESP-12F board (EasyEDA working copy Rev B6.1a) | Schematic review candidate; reset circuit **conditionally approved only**; ICSP Option D interim procedure; PCB not updated/routed [V]. |
| Accepted limitations | at-most-once playback; MD5 ≠ authenticity; OTA not production-secure (web UI unauthenticated); DS3231 path unvalidated [V: `PHASE1_STABILIZATION.md` §7]. |
| TLS | Not used on V1 ("TLS/HTTPS is not available on this ESP8266 hardware") [V: `v1/firmware/src/api_client.cpp:179`]. → V1 cannot securely use GitHub Releases or HTTPS content sources. Consistent with "no V2 features in V1". |

### A.3 V2 status
Only `v2/README.md` placeholder [V]. Phase 0 design documents exist outside the repo: `audit/Phase0/04_V2_Component_List.md`, `05_V2_ESP32-S3_GPIO_Allocation.md`, `06_V2_I2S_and_MicroSD_Architecture.md`, `07_V2_Power_Budget_and_Regulator.md`, `08_Unresolved_Engineering_Decisions.md`, `09_Development_Milestones.md` — all based on ESP32-S3 (see DF-1).

### A.4 Reusable code (for ESP32 products)

| Code | Reuse verdict | Reason |
|---|---|---|
| `common/lib/athan_core/EventLedger` | **Reuse as-is** [R] | Pure C++, CRC-checked, host-tested, mutation-tested [V]. Event-ID enum needs extension (Khutbah, Takbeer, notifications) — via a new versioned enum, not by changing V1's IDs. |
| `common/lib/athan_core/AthanTime` | **Reuse** [R] | Pure functions, tested. ESP32 RTC drift parameters differ; parameters are already arguments. |
| `common/lib/prayer_engine` | **Reuse only after validation** [R] | Single-precision `float`, low-order formulas; tests validate only MWL against astral/NOAA (max 0.95 min) [V]. **UAE method never compared to an official UAE table** [V]. Licence provenance open (DF-4). |
| `v1/firmware/src/played_ledger.cpp`, `boot_guard.cpp`, `rtc_manager.cpp` | Logic reusable, drivers not | ESP8266/LittleFS specific I/O. |
| `mqtt_manager.cpp` (HA discovery) | Topic/discovery **design** reusable | PubSubClient on ESP8266; ESP32 uses esp-mqtt or same lib. |
| `web_server.cpp` (128 kB), `settings.cpp`, `storage.cpp` | **Do not port directly** [R] | Monolithic, ESP8266/ESPAsyncTCP specific, unauthenticated API. Reuse the JSON settings schema and UI pages as reference only. |
| `dfplayer.cpp` | V1 only | DFPlayer not used on ESP32 products. |
| Local Hijri (`api_client.cpp:73 greg_to_hijri`) | Display only | Arithmetic calendar; may differ ±1–2 days from UAE official dates [A] → never for Eid scheduling. |

### A.5 Libraries and dependencies (V1) [V: `v1/firmware/platformio.ini`]
espressif8266@4.2.1, framework 3.30102.0, toolchain 2.100300.220621; RTClib 2.1.4, NTPClient 3.2.1 (declared, unused), ArduinoJson 7.4.3, PubSubClient 2.8.0, LiquidCrystal_I2C 1.1.4, ESPAsyncWebServer-esphome 3.4.0, ESPAsyncTCP-esphome 2.0.0, DFRobotDFPlayerMini 1.0.6, EspSoftwareSerial, SPI, Adafruit BusIO 1.17.4. Native tests: platformio/native@1.2.1, Unity.
Portable to ESP32: ArduinoJson, RTClib, PubSubClient (or esp-mqtt). Not portable: ESPAsyncTCP (ESP8266-only), DFPlayer, SoftwareSerial.

### A.6 Known issues / observations from this audit

| # | Observation | Evidence | Class |
|---|---|---|---|
| O-1 | "UAE" method uses Fajr 18.25° / Isha 18.13° labelled "approx" and tune {Fajr 0, Sunrise −5, Dhuhr +3, Asr +1, Maghrib +3, Isha 0} labelled "Al Ain reference alignment". Secondary sources state the UAE/Dubai method is 18.2°/18.2° with +3 min on Sunrise(−)/Dhuhr/Asr/Maghrib (Adhan "Dubai"). The two differ (Sunrise −5 vs −3, Asr +1 vs +3). | `common/lib/prayer_engine/src/PrayerTimes.cpp` (method table), `v1/firmware/src/prayer.cpp:112-119` [V]; [S] for UAE values | Discrepancy → resolve by validation plan §G.3, not by assumption |
| O-2 | `config.json` default `calculation_method: "MWL"` with Al Ain location; `prayer.json` uses a numeric `calculation_method: 4` and `madhab` field (different schema). | `v1/firmware/data/config.json`, `prayer.json` [V] | Consistency to review (impact on V1 not analysed; no change proposed for V1) |
| O-3 | No repository LICENSE. | [V] | DF-3 |
| O-4 | NTPClient declared but unused. | `platformio.ini` comment [V] | V1 – leave as is (no unnecessary change) |
| O-5 | V1 web/API unauthenticated → OTA password can be changed from LAN. | `PHASE1_STABILIZATION.md` §7 [V] | Accepted V1 limitation; mandatory fix for all ESP32 products |

### A.7 Missing items / information
- No V2/edition schematics, no ESP32 code, no content manifest/format spec, no MQTT topic spec document, no security/threat model.
- No official UAE prayer-time reference dataset in the repo.
- Missing datasheets: thumbwheel switch (exact part), 4.3″ display module, DIN-rail PSU, enclosure, speaker drivers, external amplifiers.
- Field-unit flash backup not yet taken.

### A.8 Compatibility problems
- ESP8266 code base (ESPAsyncTCP, LittleFS API, `ESP.` calls, SoftwareSerial) is not source-compatible with ESP32 — only `common/lib` is.
- V1 cannot do HTTPS/TLS downloads → excluded from GitHub OTA and content system (also by requirement).
- Arduino-ESP32 3.x prebuilt bootloader vs secure-boot/rollback configuration (DF-2).
- GPL-3.0 components (e.g. snapclient) are incompatible with a closed firmware licence (DF-3).

---

## B. Product-family comparison

| | **V1 Basic** | **V2 Advanced** | **Room Mini** | **Living Room** | **Home Audio** | **DIN Rail** (Basic / Pro) |
|---|---|---|---|---|---|---|
| Intended use | Existing Athan device | Reference advanced Athan device / platform | Bedroom, small room | Living room / majlis smart prayer clock | Whole-home distribution to ceiling/spot speakers | Hidden controller in distribution panel |
| Processor | ESP8266 (NodeMCU / ESP-12F) [V] | **DF-1:** ESP32-S3-WROOM-1 N16R8 [R] (C3 possible with reduced scope) | ESP32-C3 module [R, subject to §D.3 test] | ESP32-S3-WROOM-1 N16R8 [R] (C3 not feasible for 4.3″ RGB, §D.3) | ESP32-S3 (Wi-Fi) or classic ESP32 (RMII Ethernet) controller [R] | Basic: ESP32-C3 [R]; Pro: classic ESP32 + RMII PHY, or ESP32-S3 + W5500 [R] |
| Display | 20×4 I²C LCD [V] | Modular I²C OLED/LCD | 0.96–1.3″ I²C OLED [R] | ~4.3″ colour TFT, 800×480 RGB or 480×272 [R, §D.4] | None (web/HA); optional status LEDs | **None** (status LEDs only) |
| Controls | Rotary encoder, STOP/buzzer [V] | Rotary encoder + PCF8574 buttons | Thumbwheel (up/down) + separate mute/select button [R] | Rotary encoder with push | None for users; service connector | **None** — service connector only |
| Audio | DFPlayer Mini → speaker [V] | I²S → MAX98357A, 4 Ω/3 W | I²S → codec with mono Class-D speaker + headphone + jack detect (e.g. TLV320DAC3100) [R] | I²S → stereo/mono amp, optional HP codec, optional line-out | Central I²S DAC(s)/line-level → external multi-zone amplifier(s), per-zone switching [R] | Basic: line-level output (DAC/codec) to external amplifier; Pro: multi-channel line outputs |
| Storage | DFPlayer SD + LittleFS [V] | microSD + flash | microSD (SMD socket, card-detect) | microSD | microSD or eMMC/SD on controller; optional home-server cache | microSD (industrial-grade card recommended) |
| Time | NTP + optional DS3231 [V] | DS3231 + backup cell | Optional RTC (DS3231/RV-3028 class) [R: fit it — offline requirement] | RTC required | RTC required | RTC required |
| Connectivity | Wi-Fi 2.4 GHz, MQTT [V] | Wi-Fi, BLE 5 (no Classic/A2DP on S3/C3) | Wi-Fi, BLE 5 (C3: BLE only, no A2DP) [DS] | Wi-Fi, BLE 5 | Wi-Fi or Ethernet | Basic Wi-Fi; Pro Ethernet |
| Power | External 5 V (V1 PCB: 5 V only, unprotected vs 9–12 V) [V] | USB-C 5 V / 3 A (D10) | USB-C 5 V, ≥1.5 A min, 3 A recommended [C §D.5] | USB-C 5 V / 3 A or 12 V if >2×3 W audio [C] | Controller: 5–24 V SELV PSU; amplifiers separately powered | Certified DIN-rail SELV PSU (12/24 V) → on-board buck [R] |
| Main features | 5 prayers, Iqama, adhkar, MQTT, OTA (password) | + secure OTA, content manager, sermons, Eid, HA | Athan, notifications, sermons/Takbeer, night mode, mute | Clock UI, Hijri/Gregorian, countdown, themes, ALS/proximity | Zones, all-room/selected-room playback, per-zone volume | Headless scheduling, HA/Web only, diagnostics |
| Expansion | None planned (frozen) | Platform for others | Battery backup only if justified | External audio out, sensors | More zones, DIN Pro integration | Pro: Ethernet, multi-zone interfaces |

---

## C. Unified software architecture

### C.1 Layering [R]

```
+---------------------------------------------------------------+
| Product layer  (per edition: board profile, UI flavour, feature flags) |
+---------------------------------------------------------------+
| Services: Web server · MQTT/HA · OTA · Content manager · Khutbah ·    |
|           Eid manager · Diagnostics/log · Config manager · Display/UI*|
+---------------------------------------------------------------+
| Core (pure C++17, host-testable, no I/O):                             |
|   Prayer engine · Scheduler + EventLedger · Time arbitration ·        |
|   Manifest parser/validator · Config schema · Hijri (display only)    |
+---------------------------------------------------------------+
| HAL interfaces: IClock/IRtc · IAudioOut · IVolume · IStorage ·        |
|   IInput · IDisplay* · INet · IKeyValue · IIndicator                  |
+---------------------------------------------------------------+
| Platform drivers (ESP-IDF): I2S, codecs, SD/FATFS, NVS, Wi-Fi/Eth,    |
|   esp_https_ota, esp-mqtt, LEDC, GPIO                                  |
+---------------------------------------------------------------+
  * optional, compiled out for DIN Rail / Home Audio
```

Rules [R]: core never calls hardware; scheduling runs from the local RTC/system clock only; network, HA and home server are optional services; audio decode runs in its own task with a bounded queue so it cannot block scheduling (Phase 1 principle carried over).

### C.2 Modules

| Module | Shared / specific | Notes |
|---|---|---|
| Prayer Calculation Engine | Shared core | One engine for all ESP32 products; chosen after §G.3 validation. Double precision on ESP32. |
| Prayer Scheduler | Shared core | Extends `EventLedger` concepts: event = (type, day key, planned time, source). Missed-event policy per type (Athan: skip if > window; sermon: no catch-up). |
| Audio Manager | Shared | Priority arbitration: Athan > Iqama > notification > Takbeer > sermon > other; pre-emption, ducking/stop, per-output volume, mute schedules, night mode. |
| Audio Output Abstraction | HAL | Implementations: `MAX98357A` (gain only, SD_MODE mute), `Codec` (TLV320DAC3100/WM8960: digital volume, HP/speaker routing, jack detect), `LineOut` (DIN/Home Audio), `ZoneMatrix` (Home Audio). |
| MP3 decoder | Shared service | ESP-ADF/esp-audio-codec or libhelix; must be proven on C3 (§D.3). |
| Content Manager | Shared | Signed manifest, staging, SHA-256, atomic activation, retention of previous generation (§C.6). |
| Friday Khutbah Manager | Shared | Source adapter + configurable schedule; disabled by default (DF-5). |
| Eid Event Manager | Shared | Candidate → Confirmed → Scheduled state machine (§G.5); never from calculated Hijri alone. |
| Storage Manager | Shared + HAL | FATFS on SD (content), NVS (config, ledger, keys metadata), wear/integrity checks, card-detect handling. |
| Network Manager | Shared | Wi-Fi/Ethernet, provisioning AP, SNTP, mDNS. |
| MQTT Manager | Shared | esp-mqtt, LWT availability, QoS 1 for commands with idempotency key. |
| Web Configuration Server | Shared | Authenticated (session + CSRF), HTTPS where certificates are practical; same UI per edition with feature flags. |
| HA Integration | Shared | MQTT discovery (V1 design reused). |
| OTA Update Manager | Shared | Channels, signed manifest, dual slot, rollback (§C.6). |
| Device Configuration Manager | Shared | Versioned JSON schema, migration, factory defaults, export/import. |
| Diagnostics & Logging | Shared | Ring log in RAM + rate-limited flash log, reset reason, heap/stack watermarks, SD health, update history. |
| Display/UI Manager | Product-specific, optional | Room Mini (OLED + thumbwheel), Living Room (LVGL on S3), none on DIN/Home Audio. |
| Input Manager | Product-specific | Encoder (interrupt state machine; C3 has **no PCNT** [DS]), thumbwheel, buttons; none on DIN. |

### C.3 Hardware abstraction strategy [R]
- One `board_profile` per edition/revision (extends the V1 `board_profile.h` single-source idea [V]) generating both firmware pin config and `GPIO_MAP.md` (V1 `check_gpio_docs.py` pattern).
- Capability flags at compile time (`HAS_DISPLAY`, `HAS_RTC`, `AUDIO_OUT=…`, `HAS_ETH`) and reported at runtime in the device descriptor (model, hw rev, capabilities) for OTA compatibility checks.

### C.4 Repository structure proposal (no change made) [R]
Keep the approved monorepo (D18). Extend, do not move V1:

```
common/lib/            existing (prayer_engine, athan_core) — V1 pinned to tag (DF-7)
common/lib/scheduler/, manifest/, config_schema/, mqtt_spec/   new pure C++ core
esp32/platform/        ESP-IDF HAL drivers shared by all ESP32 editions
esp32/products/v2/  room_mini/  living_room/  home_audio/  din_rail/
v1/                    unchanged
tools/release/         manifest signer, release pipeline (keys never in repo)
server/                optional home-server content cache / HA add-on
docs/architecture/     interface specs, MQTT topics, manifest schema, threat model
```
`v2/` placeholder would become `esp32/products/v2/` — to be decided with DF-1/DF-7.

### C.5 Communication architecture [R]
- Device identity: `model`, `hw_rev`, `device_id` (derived from eFuse MAC, hashed), `fw_version`, `content_generation`, optional room label. No user personal data, no geolocation beyond configured coordinates (kept on device; not published by default).
- MQTT topics (proposal): `athan/<device_id>/availability` (LWT, retained), `…/state` (retained JSON), `…/event` (non-retained: athan_started, playback_error…), `…/cmd/<name>` (QoS 1, idempotency key, ack on `…/cmd_ack`), `…/config` (versioned, accepted only from authenticated broker user), group topics `athan/group/<group>/cmd`. HA discovery under `homeassistant/<component>/<node_id>/<object_id>/config` (V1 pattern).
- Broker security: per-device credentials, broker ACLs per device topic, TLS 8883 optional on LAN, mandatory off-LAN.
- Grouped playback: a group command carries a **future start timestamp**; each device pre-buffers and starts from its own clock. Alignment depends on clock sync and decoder start jitter — **not characterised [NP]**; adequate for separate rooms is [A], not for open-plan overlap. True sync requires Home Audio central architecture (§D.6).

### C.6 Update architecture [R]

**Firmware (ESP32 products only):**
1. Release pipeline builds per `model+hw_rev`, signs the app image (Secure Boot V2 scheme; RSA-PSS or ECDSA) and publishes to **GitHub Releases** (never from a branch).
2. A **signed release manifest** (separate key) per channel (`stable`, `beta`) lists: version, security_version, model/hw_rev compatibility, min-from-version, asset URL, size, SHA-256, release notes URL.
3. Device polls a static manifest (GitHub Release asset or Pages) — avoids REST API limit of 60 unauthenticated requests/hour/IP [S: GitHub docs]; follows the asset redirect to `objects/release-assets.githubusercontent.com` [S] with a pinned CA bundle.
4. `manual` channel: no polling; user triggers or uploads a signed file through authenticated web UI.
5. Download into the inactive OTA slot (`esp_https_ota`), verify signature (signed-apps) and SHA-256, boot it in `PENDING_VERIFY`; **self-test must not require Internet** (RTC/scheduler/audio/storage checks) → `esp_ota_mark_app_valid_cancel_rollback()`; otherwise automatic rollback (`CONFIG_BOOTLOADER_APP_ROLLBACK_ENABLE`) [DS: ESP-IDF OTA docs]. Anti-rollback via `security_version` [DS].
6. Secure Boot V2 + flash encryption (release mode) are **irreversible eFuse operations** — enable only on production units after a key-management procedure exists; development units use signed-apps-without-secure-boot [DS].
7. SHA-256 = integrity only; the signature provides authenticity (as already documented for V1 MD5).

**Content (independent of firmware):**
- Signed content manifest (ECDSA P-256 is supported by mbedTLS in ESP-IDF [A — verify chosen API]) with: content_version, items [id, type (athan, iqama, notification, khutbah, takbeer), language, file name, size, SHA-256, publication date, valid_from/valid_until, source + source URL + licence/permission reference].
- Device flow: download to `/staging/<gen>/`, verify size + SHA-256 per file, then switch an "active generation" pointer stored in NVS (atomic commit) — FAT renames are not used as the commit step [R]. Previous generation kept until the new one has played/validated; garbage-collect afterwards. A failed download never touches the active generation.
- **End-to-end signing** means the home server or any mirror can cache but cannot alter content.

**Source modes:**

| Mode | Behaviour |
|---|---|
| Automatic | Home server (if enabled & reachable) → configured remote (GitHub/other) → keep local. Logged which source was used. |
| Home Server Only | Only home server. If unavailable: **no fallback**, keep local content, raise a visible "home server unreachable" status/HA entity. |
| GitHub Only | Remote only; home server ignored. |
| Offline Only | No network fetching at all; manual signed upload via web UI or SD card import (signature still verified). |

---

## D. Hardware recommendations

### D.1 Shared hardware blocks [R]
| Block | Recommendation | Status |
|---|---|---|
| Power input | USB-C sink (5.1 kΩ Rd on CC1/CC2), TVS, eFuse/OVP; read CC to detect 1.5/3 A advertisement | concept |
| 3.3 V rail | Buck ≥ 1 A (Phase 0 selected AP63203WU for S3; V1 used TPS82130) — one validated buck block reused | concept |
| RTC | DS3231 (accuracy) or lower-power RV-3028-class; CR2032/ML2032 backup | datasheets to re-verify |
| Storage | microSD push-push with card-detect, ESD on lines, 3.3 V only | concept |
| Audio | I²S bus as standard interface; amp/codec per edition | §D.6 |
| Programming/service | Keyed UART/USB, **no power on programming connector** (REQ-PROG-01…08 already approved for V1 next rev) | approved principle |
| Status | 1–3 LEDs (or one RGB) | concept |

### D.2 Processor facts used [DS]
| | ESP32-C3 | ESP32-S3 (WROOM-1 N16R8) |
|---|---|---|
| CPU | 1× RISC-V 160 MHz | 2× Xtensa LX7 240 MHz |
| SRAM | 400 KB | 512 KB |
| PSRAM | **not supported** | 8 MB octal (GPIO35–37 used internally) |
| Usable GPIO on module | **15** (MINI-1 / WROOM-02) | 36 |
| I²S | 1 | 2 |
| Parallel RGB/LCD | **no** | yes (8/16-bit RGB, i8080) |
| Bluetooth | BLE 5 only (no A2DP) | BLE 5 only (no A2DP) |
| USB | USB Serial/JTAG | USB OTG + Serial/JTAG |
| Ethernet MAC | **no** (SPI W5500 only) | no (SPI W5500 only) |
| PCNT | **no** | yes |
| Wi-Fi TX peak | 335 mA (802.11b, 21 dBm) | 340 mA |
| Strapping | GPIO2, GPIO8, GPIO9 | GPIO0, 3, 45, 46 |
| Secure Boot V2 / flash encryption | yes | yes |
Sources: Espressif datasheets (URLs in evidence file). Classic ESP32 and ESP32-P4 have an internal EMAC [DS].

### D.3 GPIO feasibility on ESP32-C3 [C]
Module pins: GPIO0–10, 18–21 = 15. GPIO18/19 = USB D−/D+ (needed if USB-C programming/log), GPIO20/21 = UART0 (reusable if logging over USB). Strapping constraints on 2/8/9 [DS: Espressif schematic checklist]. **Usable with USB kept: 13.**

| Function | Room Mini | V2 (Phase 0 feature set) | DIN Basic |
|---|---|---|---|
| I²S BCLK/WS/DOUT | 3 | 3 | 3 |
| I²C SDA/SCL (codec, OLED, RTC, expander) | 2 | 2 | 2 |
| microSD SPI SCK/MOSI/MISO/CS | 4 | 4 | 4 |
| SD card-detect | 1 | 1 | 1 |
| Thumbwheel up/down | 2 | — | — |
| Mute/select button | 1 | — | — |
| Encoder A/B/SW | — | 3 | — |
| Amp shutdown / mute | (codec I²C) 0 | 1 | 0–1 |
| Status LED(s) | 1 | 1 | 2 |
| PCF8574 INT | — | 1 | — |
| **Total** | **14** | **16** | **12–13** |
| vs 13 available | **−1** | **−3** | **0 to +1** |

Conclusions [C/R]:
- Room Mini on C3: feasible **only** with an I²C GPIO expander (e.g. card-detect, LED, button on expander) or by giving up USB on GPIO18/19. Zero spare pins → no room for later features.
- V2 Phase 0 feature set on C3: **does not fit** without moving encoder SW, LEDs and amp mute to the expander; encoder on expander pins is not recommended (interrupt latency for quadrature).
- DIN Basic on C3: fits. DIN Pro (W5500 needs SCK/MOSI/MISO shared + CS + INT + RST): C3 not recommended.
- Living Room 4.3″: 800×480×16 bit frame buffer = \(800 \times 480 \times 2 = 768\,000\) B > C3 SRAM (400 KB) → **not feasible on C3** [C]; even 480×272 needs \(261\,120\) B per frame [C].
- **Resource test required before committing C3** [NP]: concurrent MP3 decode + I²S + TLS download + web server + MQTT on a C3 dev kit, recording free heap, largest free block and audio underruns. MP3 on C3 has community reports of working with tuned DMA buffers [S: ESP8266Audio issue #442].

### D.4 Living Room display [R]
| Option | Interface | MCU needs | Notes |
|---|---|---|---|
| 4.3″ 800×480 RGB TFT (no controller) | 16-bit RGB + HSYNC/VSYNC/DE/PCLK (~20 pins) | **ESP32-S3 + PSRAM** | Best readability; most GPIO; common on S3 dev boards |
| 4.3″ 480×272 with controller (SPI/i8080) | SPI or 8-bit | S3 preferred | Fewer pins, lower refresh |
| 4.3″ with integrated controller + touch (smart display) | UART/SPI | any | Vendor lock-in, check lifecycle |
Backlight PWM via LEDC; ambient light sensor (VEML7700 class) and proximity (VCNL4040 class) on I²C — candidates only, datasheets not yet checked [OPEN]. Encoder: mechanical EC11/PEC11 class with detents; life ratings to be read from the chosen datasheet [OPEN]; software debounce + acceleration; S3 PCNT optional.

### D.5 Power budget [C] (desk estimates, typical datasheet values, not measured)
- Room Mini: 3.3 V load ≈ 335 mA (Wi-Fi TX) + 100 mA SD write [A] + 30 mA misc [A] = 465 mA → at 5 V through an 88 % buck [A]: \(\frac{3.3 \times 0.465}{0.88 \times 5} \approx 0.35\) A. Speaker ≤ 2 W from a codec at 85 % [A]: \(\frac{2}{0.85 \times 5} \approx 0.47\) A. **≈ 0.82 A peak** → USB-C ≥ 1.5 A minimum, 3 A preferred (consistent with D10). USB default 500/900 mA is insufficient at full volume.
- V2 (S3 + MAX98357A 3.2 W/4 Ω): ≈ 0.37 A + 0.75 A ≈ **1.1 A** (Phase 0 `07_V2_Power_Budget_and_Regulator.md`).
- Living Room (S3 + 2× MAX98357A 3.2 W + 4.3″ backlight ≈ 1 W [A]): \(0.39 + 1.5 + 0.2 \approx 2.1\) A → 5 V/3 A gives ≈ 30 % margin; more audio power ⇒ 12 V input or USB-PD [R].
- DIN Basic: line-out only, < 0.5 A at 5 V [C]; supplied from a certified DIN-rail SELV PSU through a wide-input buck.
- Home Audio controller: < 1 A at 5 V; amplifier power is external and sized per zone.

### D.6 Audio design recommendations
- **MAX98357A**: 3.2 W/4 Ω, 1.8 W/8 Ω at 5 V, 10 % THD; filterless BTL; I²S/TDM; gain via GAIN_SLOT; 2.4 mA quiescent [DS]. **Must not drive a grounded headphone jack** (BTL) [DS]. No digital volume → volume must be applied in software before I²S.
- **Room Mini (speaker + 3.5 mm + jack detect + independent volumes)**: single-chip codec preferred [R]:
  - TI **TLV320DAC3100**: mono Class-D 2.5 W/4 Ω at 5.5 V, stereo HP 30 mW/16 Ω, headset detection, PLL from BCLK (no MCLK pin needed), SPKVDD 2.7–5.5 V, active [DS] → **first candidate**.
  - Cirrus **WM8960**: 1 W/8 Ω per channel at 5 V, HP 40 mW/16 Ω, jack detect [DS]; lifecycle not confirmed [OPEN].
  - Nuvoton **NAU88C22**: 1 W/8 Ω + 40 mW/16 Ω, jack detect via GPIO [DS].
  - ES8311 is mono and needs an external amp [DS]. MAX98357A + PCM5102A + HP amp works on one I²S bus but gives **no independent hardware volume** and costs extra GPIO [C].
  - Add HP output series resistors/ESD, speaker EMI ferrites as per codec datasheet; pop suppression sequencing.
- **Home Audio** [R]: never parallel ceiling speakers on a MAX98357A or join BTL outputs. Architecture: central controller with line-level outputs (S3: 2× I²S, TDM to multichannel DAC) → external multi-zone amplifier(s) (8 Ω residential) or 70/100 V-line PA amplifier with zone selector for many speakers. Examples [C]: four 8 Ω speakers in parallel = 2 Ω (below most amplifiers' minimum) → use 2S2P = 8 Ω or 100 V line. Cable loss, 30 m run of 1.5 mm² copper: \(R = \frac{0.0175 \times 60}{1.5} = 0.70\,\Omega\); into 8 Ω: \(20\log_{10}\frac{8}{8.7} = -0.73\) dB; into 4 Ω: −1.40 dB. Centralised wiring gives inherent zone sync.
- **Network multi-room sync**: Snapcast + `CarlosDerSeher/snapclient` (GPL-3.0; ESP32/ESP32-S2, S3 beta; no C3 support; without PSRAM buffer limited to ~700–750 ms) [S] → not a C3 feature; licence conflicts with closed firmware (DF-3).

### D.7 Memory and storage [C/A]
- Flash: dual OTA slots + NVS + factory/recovery: app with Wi-Fi + TLS + web + MQTT + MP3 estimated 1.2–1.8 MB [A, measure] → 4 MB is tight for 2 slots; **8 MB+ recommended** (C3 module flash variants to verify [OPEN]); S3 N16 fine.
- RAM (C3): TLS session ≈ 40–50 KB [A], MP3 decoder ≈ 25–35 KB [A], I²S DMA 8–16 KB, web server per connection several KB [A] → must be measured (§D.3 test).
- SD content sizes [C]: Athan 4 min at 128 kbit/s = \(\frac{128\,000}{8} \times 240 = 3.84\) MB; sermon 30 min at 64 kbit/s = 14.4 MB; Takbeerat 60 min at 128 kbit/s = 57.6 MB → < 1 GB total; use small industrial/high-endurance cards (2–8 GB) for reliability.

### D.8 Room Mini thumbwheel [OPEN]
The "Big Head SMD 3-pin tripod thumbwheel" has **no manufacturer datasheet available**. Marketplace listings describe common + up/down, 50 V/0.5 A, 100 k cycles, and *some* list a push action with 200 gf [S: mktechnic listing] — with only 3 pins a push cannot be an independent contact (it would have to short both directions or not exist) [C]. Decision: **assume up/down only**, add a separate mute/select button [R]. Footprint and function stay OPEN until a part with a manufacturer drawing (or measured samples) is selected; consider an equivalent with a datasheet (e.g. Alps/C&K side-operated multi-function switches) [R].

### D.9 DIN Rail electrical safety [R]
- No mains on any ESP32 board; certified DIN-rail SELV PSU (e.g. 12/24 V) separately mounted; board input reverse-polarity + surge (TVS) + fuse; creepage/clearance from mains busbars handled by enclosure/installation; DIN enclosure with ventilation; EMC pre-compliance before sale; installation by qualified electrician; applicable standards (e.g. IEC 62368-1, EMC directives / UAE TDRA type approval for radio) **not yet researched** [OPEN].
- Independent operation: scheduling and playback local; HA/MQTT/home server optional — same core as other editions.

### D.10 Engineering risks (hardware) → see §F.

---

## E. Development roadmap (recommended order) [R]

The suggested order is improved so that accuracy, architecture and security are established before product hardware; V1 physical validation continues in parallel.

| Phase | Content | Exit criteria |
|---|---|---|
| **P0** Audit & preserve V1 | This report; V1 field backup (COM7) and V1 bench validation continue as a separate track | Owner approval of this report; V1 backup verified |
| **P1** Decisions & architecture specs (docs only) | DF-1…DF-7; interface specs (HAL), config schema, MQTT topics, manifest schemas, threat model, licence | Specs approved |
| **P2** Prayer accuracy validation | Official UAE reference dataset; compare current engine vs Adhan-port vs a-saab (§G.3) | Chosen engine meets approved tolerance on 100 % of sampled times |
| **P3** Platform bring-up on dev kits | ESP32-C3 and ESP32-S3 dev kits + breakout boards (MAX98357A, TLV320DAC3100, SD, DS3231); resource test (§D.3) | Measured heap/CPU/underrun data; C3 go/no-go per edition |
| **P4** Core firmware (offline-first) | Scheduler, audio manager, storage, config, authenticated web, MQTT/HA, diagnostics on dev kits | Host tests + bench tests; no Internet required for scheduling |
| **P5** Update & content system | Signed OTA, rollback, channels; content manifests; source modes; release tooling | Fault-injection tests: power cut during OTA/content swap, corrupted files, bad signatures |
| **P6** V2 hardware | Schematic → review → PCB → prototype tests | Same gates as V1 (ERC/DRC/review/physical) |
| **P7** Room Mini | Codec, thumbwheel (after datasheet), OLED, compact PCB/enclosure | Audio/jack tests, thermal |
| **P8** DIN Rail Basic | Headless; line-out; DIN PSU; enclosure | Safety/EMC pre-check plan approved |
| **P9** Living Room | S3 + 4.3″ display + encoder, LVGL UI | Readability, brightness, UI tests |
| **P10** Home server integration | HA add-on/content cache mirroring signed manifests; device management | Mode tests incl. "Home Server Only" no-fallback |
| **P11** Home Audio | Central controller + external amplifiers; zone control; sync study | Zone/impedance/thermal tests |
| **P12** DIN Pro | Ethernet, multi-zone interfaces | |
| **P13** System-wide testing | Multi-device, long-run, update campaigns, power-cycle soak | Release criteria |

Reasoning: DIN Basic before Living Room because it reuses V2 core without UI and validates headless management; Home server before Home Audio because Home Audio depends on central management; Secure update before any product leaves the bench.

---

## F. Risk register (severity S 1–5, likelihood L 1–5, score = S×L)

| # | Risk | Area | S | L | Score | Mitigation [R] |
|---|---|---|---|---|---|---|
| R1 | Prayer times deviate from official UAE times (O-1 discrepancy, float precision, rounding) | Accuracy | 5 | 4 | **20** | §G.3 validation before any release; per-city reference; manual offsets |
| R2 | Eid/Takbeer played on wrong day (calculated Hijri) | Accuracy | 5 | 3 | **15** | Confirmation state machine; default off |
| R3 | Unsigned/compromised firmware via LAN or update channel | Security | 5 | 3 | **15** | Web auth, signed apps, signed manifests, keys offline |
| R4 | Mains hazard in DIN installation | Safety | 5 | 2 | **10** → treat as high | SELV PSU only, enclosure, qualified installer, standards review |
| R5 | Failed OTA bricks device (esp. offline units) | Update | 5 | 2 | 10 | Dual slot, rollback, offline self-test, recovery via service port |
| R6 | ESP32-C3 RAM/CPU insufficient (MP3+TLS+web) | HW/FW | 4 | 3 | 12 | Dev-kit resource test before PCB; S3 fallback |
| R7 | C3 GPIO exhaustion (Room Mini/V2) | HW | 3 | 5 | 15 | Expander, or S3 |
| R8 | SD card corruption on power loss | Storage | 4 | 3 | 12 | Generation pointer commit, read-only active set, health check, high-endurance cards |
| R9 | Audio pre-empts or blocks scheduling | FW | 4 | 2 | 8 | Separate tasks, bounded queues, watchdog |
| R10 | Licence conflict (no repo licence, engine provenance, GPL libs) | Legal | 4 | 3 | 12 | DF-3/DF-4 decisions, licence scan |
| R11 | Sermon content used without permission | Legal | 4 | 3 | 12 | Written Awqaf permission; feature default off |
| R12 | Home Server Only mode silently falling back | Behaviour | 3 | 2 | 6 | Explicit tests (P10) |
| R13 | Multi-room playback misalignment/echo | Audio | 3 | 4 | 12 | Central wired architecture for Home Audio; measured limits for networked groups |
| R14 | Headphone damage/loud pop or BTL misuse | Audio | 3 | 2 | 6 | Codec with HP driver, pop control, volume limit on HP |
| R15 | MAX98357A thermal/brown-out at full volume on USB supplies | Power | 3 | 3 | 9 | 3 A supply, bulk capacitance, volume cap, droop test |
| R16 | Thumbwheel part undocumented/unavailable | HW | 3 | 4 | 12 | Choose documented part |
| R17 | Display/part obsolescence (4.3″ modules, WM8960) | Supply | 3 | 3 | 9 | Lifecycle checks, second source |
| R18 | GitHub rate limits/outage block updates | Update | 2 | 3 | 6 | Static manifest, home-server cache, backoff |
| R19 | RTC battery depletion → wrong time offline | Time | 4 | 2 | 8 | Battery monitoring, OSF flag (already in AthanTime) |
| R20 | MQTT/broker credentials leaked; HA as attack path | Security | 3 | 3 | 9 | Per-device creds, ACLs, TLS off-LAN |
| R21 | Shared-code change breaks V1 | FW | 4 | 3 | 12 | DF-7 freeze, V1 CI build+tests on every change |
| R22 | Secure Boot/flash-encryption eFuse mistake bricks units | Production | 5 | 2 | 10 | Procedure, dev units unfused |
| R23 | RF performance poor in enclosure/DIN metal panel | HW | 3 | 4 | 12 | Antenna keep-out; Pro Ethernet; external antenna variant (C3-MINI-1U/WROOM-02U) |
| R24 | V1 field unit flashed without verified backup | V1 | 5 | 1 | 5 | Existing gate (no flashing approved) |

Top items: R1, R2, R3, R7, R4 (safety treated as high regardless of score).

---

## G. GitHub / source research

### G.1 Prayer-time libraries
| Repository | Function | HW compat. | Licence | Reusable | Limitations | Production suitability |
|---|---|---|---|---|---|---|
| `batoulapps/Adhan` (+ adhan-js, adhan-kotlin, Swift) | High-precision prayer times (astronomical algorithms per Meeus), many methods incl. **Dubai 18.2°/18.2°**, Shafi/Hanafi, high-lat rules (middle of night, seventh, twilight angle), per-prayer adjustments [S] | No official C/C++ port [S] | MIT [V: LICENSE fetched] | Algorithm + method parameters + its published test vectors as reference | Needs porting to C++ (port effort + test) | Good **reference** and porting source |
| `radcheb/Adhan` ("adhan-c") | Unofficial C port | C, embeddable | MIT [V: GitHub API] | Starting point for a C port | Fork, **last push 2019-05-31** [V]; diverged from upstream | Not as-is; re-validate thoroughly |
| `a-saab/PrayerTimes` | Arduino/ESP C++ library; MWL, ISNA, Umm al-Qura, Egypt, Karachi, Tehran, Jafari, "+15 more", high-lat rules, Imsak/Duha (v2.1) [V: README] | Arduino/ESP | MIT [V: LICENSE] | Candidate drop-in engine | Small project (13 stars, last push 2026-02-22) [V]; UAE method presence not verified [OPEN] | Candidate — only after §G.3 |
| PrayTimes.org (Hamid Zarrabi-Zadeh) | Classic JS/C++ prayer-times code | portable | MIT from v3.0.0 [S] | Reference | Earlier licence terms not verified [OPEN] | Reference |
| Current `common/lib/prayer_engine` | In-house/unknown origin | ESP8266/ESP32/host | none stated [V] | Host-tested core | float; UAE not validated; provenance (DF-4) | Only after validation + licence decision |

### G.2 Other relevant projects
| Repository | Function | Licence | Notes |
|---|---|---|---|
| `CarlosDerSeher/snapclient` | Snapcast client for ESP32 | GPL-3.0 [S] | No C3; PSRAM recommended; S3 beta [S] |
| `espressif/esp-eth-drivers` (W5500) | SPI Ethernet driver | Espressif (Apache-2.0 typical [A]) | Official component registry driver [S] |
| ESP-ADF / esp-audio-codec | Audio pipelines/decoders | Espressif licence terms [OPEN] | C3 support to verify per component [OPEN] |
| `earlephilhower/ESP8266Audio` | MP3/AAC decode on ESP | GPL-3.0 [A — verify] | C3 reports exist [S] |
| `islamic-network` Sermons API | Static JSON index + CDN for UAE Awqaf khutbas (PDF, DOCX, MP3 where available; ar/en/ur) since 2015 | Content © source [V] | **Unofficial third party**; no size/SHA-256 fields [V] |
| AlAdhan API (islamic.network) | Online prayer-time API (V1 historically used it via HTTPS) | service terms [OPEN] | Online only; useful as a cross-check, **not** an official UAE reference |
No code was copied or integrated.

### G.3 Prayer-time validation plan (UAE / Abu Dhabi) [R]
1. **Reference**: official Awqaf timetables (General Authority of Islamic Affairs, Endowments and Zakat) for Abu Dhabi city and Al Ain (V1 default city) — retrieved from `awqaf.gov.ae` prayer-times page; record URL, retrieval date, file hash/screenshot. Whether a machine-readable feed exists or may be used is **not verified** [OPEN] — owner may need to transcribe/export monthly tables. Dubai IACAD tables (`iacad.gov.ae`) only as secondary comparison.
2. **Sample**: all days of one Gregorian year if obtainable; minimum 24 dates (2 per month incl. solstices/equinoxes) × Fajr, Sunrise, Dhuhr, Asr, Maghrib, Isha.
3. **Candidates**: (a) current engine "UAE" (18.25/18.13 + tunes), (b) current engine with 18.2/18.2 + ±3 min, (c) Adhan Dubai parameters (port or JS run on host), (d) a-saab with UAE parameters; all at identical coordinates/timezone UTC+4 (UAE observes no DST [A — commonly stated; confirm]).
4. **Metrics**: per-prayer signed difference after applying the same rounding convention as the official table (establish whether the table rounds up, down or nearest); max |diff|, mean, distribution vs day-of-year.
5. **Proposed acceptance**: |diff| ≤ 1 min for 100 % of sampled values after rounding alignment (owner to approve criterion).
6. **Discrepancy analysis**: seasonal pattern ⇒ angle error (Fajr/Isha); constant offset ⇒ precaution minutes; Sunrise/Maghrib ⇒ refraction/elevation/coordinates; random ±1 ⇒ rounding/precision; check coordinates used by Awqaf per city.
7. Results documented; no claim of accuracy before this is complete [NP].

### G.4 UAE Awqaf Friday sermon — findings
- Awqaf publishes weekly Friday sermons (Arabic, English, Urdu) on its website/app [S]; archive page `https://www.awqaf.gov.ae/en/FridaySermonArchive` exists, is JavaScript-rendered (static HTML 2 414 B, no file links) → formats/audio availability on the official site **not verified** [V/OPEN]. Search sources mention PDF [S].
- **No official API/RSS found** [S]. The third-party Islamic Network mirror states that "the original Awqaf website does not offer a programmatic way" [V] and provides a static JSON API (`/api/uae-awqaf/<year>/<month>/friday.json`) with MP3 (ar/en, sometimes ur), PDF and DOCX links [V: Nov 2026 JSON fetched]; it states copyright remains with the source [V]. JSON has **no file size or SHA-256** [V].
- Friday prayer/sermon time: UAE unified to **12:45 pm from 2 Jan 2026** (previously 1:15 pm since Jan 2022) [S: The National, Gulf News]. To be confirmed from an official Awqaf/WAM notice [OPEN]. Not hard-coded: configurable schedule, default **disabled** [R].
- Proposed pipeline (after permission): maintainer/home-server job fetches the latest sermon → computes size + SHA-256 → publishes in the **signed content manifest** with source, date and permission reference → devices download, verify, store, keep previous valid sermon on failure. Direct device download from the third-party mirror would provide transfer integrity only, not authenticity.

### G.5 Eid Takbeerat — findings and design
- UAE Eid dates are decided by the moon-sighting committee of the **UAE Council for Fatwa**, typically confirmed on the evening of the 29th; UAE does not use Umm al-Qura for this [S: The National, WAM].
- Design [R]: calculated Hijri produces only *candidate* dates → status `Candidate`; becomes `Confirmed` by (a) manual confirmation in web/HA, or (b) a signed "event announcement" entry in the content manifest published by the maintainer after the official announcement. Takbeerat periods, times and volume are fully configurable; no ruling is hard-coded; default off. Offline device without confirmation does not auto-play (optional explicit opt-in).

### G.6 Security & reliability checklist (all ESP32 products) [R]
Authenticated web UI (mandatory before OTA exposure), HTTPS/CA pinning for remote fetch, signed apps + signed manifests, Secure Boot V2 + flash encryption on production units with key procedure, MQTT auth + ACLs, secrets in encrypted NVS, task + interrupt watchdogs, brown-out handling, offline self-test for rollback, SD integrity (generation commit), RTC backup + OSF detection, persistent ledger (at-most-once retained), rate-limited logging, safe factory reset via service port (DF-6).

---

## H. Missing datasheets / information
Thumbwheel (exact part), 4.3″ display module, encoder part, ALS/proximity sensors, DIN PSU and enclosure, speakers, external amplifiers, C3 module flash variants, WM8960 lifecycle, ESP-ADF component licences/C3 support, official Awqaf terms of use, official UAE prayer-table dataset, official Friday-time notice, applicable UAE/IEC regulatory requirements.

## I. Approval requested
1. DF-1…DF-7 decisions.
2. Approval to start **P1 (documentation-only specifications)** and **P2 (prayer validation on the host, read-only to firmware)**.
3. Approval to procure dev kits/breakouts for P3 (no PCB design).
Nothing will be implemented, installed or reorganised until approved.

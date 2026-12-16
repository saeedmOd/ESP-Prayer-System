# P1-01 Architecture and HAL interface specification (ESP32 product family)

Status: **DRAFT for review — documentation only.** Applies to V2, Room Mini, Living Room, Home Audio and DIN Rail. **V1 (ESP8266) is out of scope and stays unchanged.**
Language target: C++17; framework direction ESP-IDF with Arduino as a component (see 08). Interfaces below are contracts, not code.

## 1. Layering rules (normative)
1. **Core** (pure C++, no I/O, host-testable): prayer engine, scheduler, event ledger, time arbitration, manifest parser and verifier front-end, config schema and migration, Hijri (display only).
2. **Services** use the core and HAL interfaces only: audio manager, content manager, OTA manager, network/MQTT/web, diagnostics, UI.
3. **HAL implementations** are board-specific; they are selected by the board profile at compile time.
4. Scheduling runs on the local clock. No service may block the scheduler tick (1 Hz, budget ≤ 5 ms).
5. No network, home-server or HA availability is required for scheduling or playback.
6. No heap allocation in the audio data path after initialisation; buffers are fixed at boot.
7. All HAL calls are non-blocking or take an explicit timeout; they return `Status` (no exceptions).

```
enum class Status : uint8_t { Ok, Timeout, NotPresent, Busy, IoError, Corrupt, Unsupported, InvalidArg, NoMemory, AuthFailed };
```

## 2. Board capability descriptor
Each board profile provides a constant descriptor. It is reported in diagnostics and checked by OTA compatibility.

| Field | Type | Example (Room Mini) |
|---|---|---|
| `model` | string id | `room_mini` |
| `hw_rev` | string | `A1` |
| `mcu` | enum | `esp32c3` |
| `flash_mb`, `psram_mb` | int | 4, 0 |
| `audio_outputs` | bitset {Speaker, Headphone, LineOut, ZoneMatrix} | Speaker\|Headphone |
| `has_rtc`, `has_sd`, `has_display`, `has_eth` | bool | true, true, true, false |
| `input_kind` | enum {None, Encoder, Thumbwheel, Buttons} | Thumbwheel |
| `indicators` | count | 1 |
| `service_port` | enum {UsbSerialJtag, Uart} | UsbSerialJtag |

## 3. HAL interfaces
| Interface | Key operations | Notes |
|---|---|---|
| `IRtc` | `read(RtcReading&)`, `write(utc)`, `lostPower()`, `batteryLow()` (if supported) | Feeds `athan::decideBootTime` (existing `AthanTime`, reused) |
| `ISystemClock` | `nowUtc()`, `set(utc, TimeSource)`, `source()` | Single source of truth for services |
| `IAudioSink` | `open(PcmFormat)`, `write(frames, n, timeout)`, `drain()`, `close()`, `underruns()` | I²S DMA; frames are already decoded PCM |
| `IAudioControl` | `capabilities()`, `setVolume(Output, dB)`, `mute(Output, bool)`, `route(OutputSet)`, `jackState()` | MAX98357A: software volume + SD_MODE mute only; codec: per-output hardware volume and jack detect |
| `IStorage` | `present()`, `mount()`, `open/read/write/close`, `rename`, `remove`, `stat`, `fsInfo`, `health()` | FATFS on SD; failures never crash, they return `Status` |
| `IKeyValue` | `get/set/erase/commit(namespace, key)` | NVS; secrets in an encrypted namespace where flash encryption is used |
| `INetwork` | `state()`, `ip()`, `rssi()`, `onEvent(cb)`, `connect(profile)` | Wi-Fi or Ethernet (W5500/RMII) behind one interface |
| `IInput` (optional) | event queue of `{Up, Down, Press, LongPress, Rotate(delta)}` | Encoder decoding: GPIO interrupt state machine (C3 has no PCNT) |
| `IDisplay` (optional) | `begin()`, `frame()`, `setBrightness(%)`, `sleep()` | Compiled out on DIN Rail and Home Audio |
| `IIndicator` | `pattern(Status pattern)` | LED codes defined in 07 for DIN Rail |
| `IPower` | `resetReason()`, `brownoutCount()`, `vbusCurrentAdvertised()` (if CC sensing is fitted) | Diagnostics, safe audio volume cap |

## 4. Module contracts (services)
| Module | Owns | Inputs | Outputs / guarantees |
|---|---|---|---|
| Prayer engine | none (pure) | date, location, explicit method parameters (02 §3) | six times in minutes since local midnight, double precision; never returns NaN (status flag instead) |
| Scheduler | event table, ledger | clock, config, engine, content index | at-most-once firing per (event, day) via `EventLedger` (reused); missed-event policy per type (05) |
| Audio manager | decoder task, priority arbitration | scheduler requests, user commands | never blocks scheduler; priority: Athan > Iqama > pre-prayer notification > Takbeer > sermon > other |
| Content manager | staging, active generation pointer | signed content manifest (04) | never deletes the active generation before a new one is verified |
| OTA manager | update state machine | signed release manifest (04) | dual-slot, rollback, offline self-test |
| Config manager | schema, migration, secrets split | web, MQTT, local UI | rejects unknown/invalid fields; versioned |
| Diagnostics | ring log, counters | all modules | rate-limited flash log; no personal data |
| UI manager (optional) | screens | clock, scheduler, audio state | product-specific; never owns business logic |

## 5. Task model (proposal)
| Task | Priority | Stack (initial estimate [A]) | Core (S3) |
|---|---|---|---|
| audio_decode + i2s | highest app priority | 8–12 KB | 1 |
| scheduler (1 Hz) | high | 4 KB | 1 |
| network/MQTT/web | normal | per library | 0 |
| content/OTA download | low | 8 KB (TLS) | 0 |
| UI | low | product-specific | 0 |
On the C3 (single core) the same priorities apply. Measured stack high-water marks from P3 replace these estimates.

## 6. Open items
- Exact decoder library (licence check in 10; helix MP3 licence flagged).
- Whether the C3 roles meet the memory budget (P3 test).
- Encoder implementation on S3 (PCNT vs GPIO state machine) — decided after P3.

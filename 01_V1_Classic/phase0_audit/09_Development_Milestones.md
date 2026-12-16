# 09 — Proposed Development Milestones

Entry/exit criteria are written so that "done" requires evidence. ERC/DRC/simulation are design checks, **not** hardware validation; bench results are recorded with date, unit serial and measured values.

## Phase 0 — Audit & baseline (this delivery)
- Exit: documents 00–09 reviewed and decisions D1–D19 answered or deferred explicitly.

## Phase 1 — Stabilise V1 (branch `v1-stabilize` from tag `v1.11.5`; original files untouched on `main`)
| M | Work | Exit evidence |
|---|---|---|
| 1.1 | Create branch; pin library versions; CI build for `env:nodemcu` | reproducible build hash recorded |
| 1.2 | `board_profile.h` (NODEMCU_V1 default, PCB_V1) | NodeMCU build behaves identically (regression checklist) |
| 1.3 | Decouple local services from Wi-Fi/NTP (B1), non-blocking time init (B4) | Athan plays with Wi-Fi router off (bench test) |
| 1.4 | DS3231 support (B2/C1) | 72 h offline run, drift measured vs NTP |
| 1.5 | Persistent played-event ID (B3) | power-cycle during Athan window → no repeat (10 trials) |
| 1.6 | STOP button + BUSY on A0 (A3/B5) | stop latency < 300 ms; BUSY matches playback in 20 plays |
| 1.7 | Real MQTT + HA discovery (B6) | broker restart → auto-reconnect; entities appear in HA |
| 1.8 | OTA hardening (B7) | OTA rejected without password; interrupted OTA leaves old firmware running |
| 1.9 | V1 PCB: apply D1–D8 to schematic, layout, ERC/DRC | ERC/DRC reports archived (design checks only) |

## Phase 2 — V2 module bring-up on development hardware
ESP32-S3-DevKitC-1 (N16R8) + MAX98357A breakout + microSD breakout + DS3231 + PCF8574 breakouts.
| M | Test | Pass criteria |
|---|---|---|
| 2.1 | Power: USB-C source CC detection, rail droop at full volume | 3V3 stays within module 3.0–3.6 V spec under audio peaks |
| 2.2 | SDMMC 4-bit read rate, hot-remove handling | no crash on removal; read rate logged |
| 2.3 | MP3 → I²S → MAX98357A, 44.1/22.05 kHz, underrun counter | 1 h continuous playback with 0 underruns while web + MQTT active |
| 2.4 | RTC: OSF handling, battery-only retention | time retained after 24 h unpowered |
| 2.5 | PCF8574 keys/LEDs at 100 kHz with RTC/display on the same bus | no I²C errors over 10⁵ transactions |
| 2.6 | Encoder via PCNT/interrupts | no missed detents at fast rotation |
| 2.7 | Wi-Fi RF with enclosure mock-up | RSSI comparison logged |

## Phase 3 — V2 firmware architecture
Modules: Prayer Times Engine (shared), RTC Manager, Prayer Scheduler (shared logic), Audio Manager, MP3 Decoder, SD Storage Manager, Display Manager, Rotary Encoder Manager, Button Manager, MQTT Manager, Wi-Fi Manager, Web Dashboard, OTA Manager (dual partition + rollback), System Diagnostics.
Exit: host unit tests for prayer engine & scheduler (incl. reboot-duplicate and DST/date-change cases); 7-day soak test on dev hardware.

## Phase 4 — V2 schematic & PCB (only after Phase 2 exits)
Exit: schematic review against 04–07, footprint verification against datasheets (land patterns, pin 1, 3D), antenna keep-out per Espressif guidelines, ERC/DRC clean.

## Phase 5 — Review & prototype testing
Exit: electrical review sign-off; bring-up report with measured rails, current, audio, thermal, RF; corrective actions list.

## Phase 6 — Production package
Exit: final BOM with verified LCSC/manufacturer numbers, Gerber/drill/pick-and-place, assembly drawings, test procedure, user documentation, release tags for V1 and V2 firmware.

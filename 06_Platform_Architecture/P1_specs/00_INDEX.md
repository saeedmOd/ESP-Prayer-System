# P1 — Documentation-only interface specifications (index)

Date: 2026-12-05 · Authorised by owner decision of 2026-12-04 (P1 documentation only).
**No source file, firmware, schematic, PCB, library, dependency, branch, tag or repository structure was changed.** All files are in the working-folder audit area, outside the repository.

## Owner decisions recorded (2026-12-04)
| # | Decision | Where reflected |
|---|---|---|
| 1 | Processor split: V2 = ESP32-S3; Living Room = S3 (pending display/memory validation); Room Mini = C3 and DIN Basic = C3 (pending GPIO/peripheral validation); the concurrency test is required before finalising | 01, P3 plan |
| 2 | ESP-IDF with Arduino as a component; preserve D15 where applicable; no migration | 08 |
| 3 | Licence/provenance unresolved; engine not published, redistributed or substantially modified; no LICENSE without approval | 10 |
| 4 | Sermon downloads disabled until rights are confirmed; third-party mirror not a production source | 04 §3 rights gate, 05 §3 |
| 5 | DIN Rail: service-connector-only factory reset; no user controls | 07 |
| 6 | V1 freeze direction approved, but plan first; no tags/branches yet | 09 |
| 7 | P2 PC validation; Friday official-source check; Eid candidate-only principle | `../P2_prayer_validation/P2_PRAYER_VALIDATION_REPORT.md`, 05 §4 |
| 8 | TLV320DAC3100 is an evaluation candidate only | 11 |
| 9 | Home Audio: central controller + external amplifiers; sync is a separate evaluation | product-family audit §D.6, 03 §4 |

## Documents
| File | Content |
|---|---|
| `01_ARCHITECTURE_AND_HAL_INTERFACES.md` | layering rules, board descriptor, HAL interfaces, module contracts, task model |
| `02_CONFIG_SCHEMA.md` | versioned configuration schema; explicit prayer parameters; secrets separation |
| `03_MQTT_AND_HOME_ASSISTANT.md` | topics, commands, idempotency, HA discovery entities, groups, broker security |
| `04_UPDATE_AND_CONTENT_MANIFESTS.md` | key hierarchy, signed release manifest, OTA rules, signed content manifest, rights gate, atomic SD activation, source modes |
| `05_SCHEDULER_EVENTS_FRIDAY_EID.md` | event types and priorities, missed-event policy, Friday settings, Eid confirmation state machine |
| `06_SECURITY_THREAT_MODEL.md` | assets, actors, threats T1–T15 and controls |
| `07_DIN_RAIL_SERVICE_RESET_PROCEDURE.md` | service connector requirements, reset methods A–C, LED patterns, accidental-activation protection |
| `08_FRAMEWORK_DIFFERENCES_D15.md` | current configuration vs ESP-IDF + Arduino component |
| `09_V1_FREEZE_PLAN.md` (+ `09_V1_FREEZE_PLAN_hashes.txt`) | exact shared-code snapshot, freeze mechanism F1–F4, reproducibility, fix handling |
| `10_LICENSING_AND_PROVENANCE.md` (+ `provenance_evidence/`) | engine history and comparison with PrayTimes code, third-party licences, licence options, owner questions Q1–Q4 |
| `11_ROOM_MINI_AUDIO_CODEC_COMPARISON.md` (+ `datasheets/tlv320dac3100_SLAS671.pdf`) | TLV320DAC3100 datasheet values, alternatives, GPIO/power impact |

## Open items carried forward
P2 official comparison BLOCKED (official values to be captured) · Friday primary document not retrieved · owner questions Q1–Q4 (10) · Awqaf letter (sermon rights + timetable data) · exact framework versions and build tool (08) · C3 resource test (P3) · thumbwheel part with manufacturer datasheet · TLV320DAC3100 idle current and HP output coupling · NAU88C22 MCLK/rails · high-latitude rule missing in the current engine.

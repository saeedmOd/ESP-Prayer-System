# V1 Hardware Validation Plan (required before deploying v1-stabilize)

Phase 1 changes are verified only by compilation and host unit tests. Each item below must be executed on
real hardware and recorded (date, unit, firmware sha256, measured values, pass/fail). Start with the NodeMCU
field unit; keep a unit on v1.11.5 as reference. Recovery path: re-flash the archived v1.11.5 image over serial.

## A. NodeMCU field unit (`env:nodemcu`)
| # | Test | Method | Pass criterion |
|---|---|---|---|
| A1 | Boot-strap reliability (GPIO0 buzzer, GPIO15 encoder DT, GPIO2 encoder SW) | 20 cold power-ups with the encoder resting on different detents; 5 with the buzzer driven | 20/20 boots to application; measure GPIO0 and GPIO15 voltage at reset |
| A2 | Settings/config preserved after flashing (no uploadfs) | Flash firmware only | Wi-Fi, prayer and audio settings unchanged |
| A3 | Offline start without RTC | Router off, power on | Display shows "Syncing Time"; no crash; loop responsive (encoder, web AP) |
| A4 | Offline operation with DS3231 fitted | Fit DS3231 (+ CR2032) on I2C; sync once via NTP; router off; power-cycle | Time valid at boot (`time_source: rtc`); Athan plays at the right minute |
| A5 | RTC drift | 72 h without internet, compare to reference clock | Drift recorded; < 2 s/day expected from DS3231 datasheet (±2 ppm at 0–40 °C) |
| A6 | Duplicate prevention | Power-cycle 10 times inside the 2-min Athan window (5 at +0 min, 5 at +1 min) | Athan plays exactly once per prayer |
| A7 | Ledger persistence wear | Inspect `/played.bin`; count writes per day | ≤ ~20 writes/day; file valid after 7 days |
| A8 | DFPlayer queue timing | Volume changes + play/stop from web and encoder; shuffle and sequential folders | All commands executed; no lost/reordered command; shuffle actually plays all files |
| A9 | DFPlayer response diagnostic | With and without module connected | Serial reports "module reply: yes/NO" correctly |
| A10 | MQTT | Configure broker; restart broker; Wi-Fi loss | Reconnects automatically; LWT offline/online; HA entities appear; stop/test/volume commands work |
| A11 | OTA without password | espota upload | Rejected (OTA not started; log entry) |
| A12 | OTA with password | Set password via API; espota with `--auth` | Update succeeds; wrong password rejected |
| A13 | Interrupted OTA | Cut Wi-Fi mid-upload | Device keeps running the old firmware |
| A14 | Safe mode | Test build that crashes in `setup()` 3× | 3rd boot enters safe mode; OTA restores a good image; power cycle exits safe mode |
| A15 | Heap | Log free heap at boot, after MQTT connect, during web settings page load, during playback | No OOM; record minimum free heap (baseline comparison) |
| A16 | Loop latency | Toggle a test GPIO in loop or log max loop time during Wi-Fi reconnect / DFPlayer init | No stall > 500 ms in normal operation |
| A17 | 7-day soak | Normal use with Wi-Fi interruptions | All prayers played once; no unexpected resets (check reset reasons) |

## B. I2C bus checks before adding the DS3231
| # | Check | Pass criterion |
|---|---|---|
| B1 | Measure SDA/SCL idle voltage with the LCD backpack powered | ≤ 3.6 V; if pulled to 5 V, remove backpack pull-ups or add a level shifter |
| B2 | If a ZS-042-style DS3231 module is used with a CR2032 | Remove the module's battery-charging diode/resistor (charging circuit intended for LIR2032) |
| B3 | Bus scan | 0x27/0x3F (LCD) and 0x68 (RTC) present; 0x57 EEPROM on some modules is harmless |

## C. ESP-12F PCB (`env:esp12f_pcb_v1`) — after the schematic corrections, before layout
| # | Item | Status |
|---|---|---|
| C1 | Correct DFPlayer UART in the schematic: GPIO12 receives from DFPlayer TX, GPIO14 drives DFPlayer RX (decision D2) | done in rev B (schematic only); rev B2: R16 and R1 = 1 kΩ (justification in revB2/REVB2_ELECTRICAL_REVIEW.md §6) |
| C2 | Remove 220 V mains section; 5 V input from an external certified isolated adapter (decision D8) | done in rev B (schematic only); rev B2 adds F1 PTC + D1 TVS and '5V ONLY' marking (schematic only) |
| C3 | Verify ESP-12F pin numbering against the Ai-Thinker datasheet drawing | done: Ai-Thinker ESP-12F specification Table 2.2/2.3 matches symbol and footprint pads 1-16 |
| C4 | Board bring-up: boot straps, current consumption, encoder on GPIO16, STOP on GPIO0, buzzer on GPIO15 | after fabrication |

## D. Rev B2 schematic items that need bench confirmation (after a board exists)
| # | Item | Pass criterion |
|---|---|---|
| D1 | Input current at maximum DFPlayer volume + Wi-Fi TX | below F1 derated hold current at the enclosure temperature (1.68 A at 50 °C) |
| D2 | Wrong-adapter test (12 V, current-limited supply) on a sacrificial board | record +5V peak and F1 trip time; decide whether an OVP switch is required |
| D3 | I²C levels on GPIO4/GPIO5 with the actual LCD backpack and OLED | ≤ 3.6 V high level; LCD and OLED both respond |
| D4 | DFPlayer UART with R16 = R1 = 1 kΩ | 1000 commands, 0 errors; responses decoded |
| D5 | AMS1117 tab temperature at full load | within the datasheet limit with margin |
| D6 | A0 with 5.0 V on ADC_EX | reading ≤ 1023 counts, matching ≈ 0.90 V |

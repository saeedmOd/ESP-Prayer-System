# P1-07 DIN Rail Edition — service connector and factory-reset procedure

Status: **DRAFT — documentation only. No hardware is designed by this document.** It records the owner decision of 2026-12-04: *factory reset only through the service connector; no user-facing buttons, display, thumbwheel or physical controls.*

## 1. Service connector requirements (for the future DIN schematic)
| ID | Requirement |
|---|---|
| DIN-SVC-01 | The connector is internal (behind the DIN enclosure front cover or panel cover), keyed and not reachable during normal operation. It is labelled `SERVICE – TECHNICIAN ONLY – UART 3.3 V – NO POWER`. |
| DIN-SVC-02 | **No supply pins** (+3.3 V/+5 V/VBUS) on the connector, consistent with V1 REQ-PROG-01…08. During service the unit is powered from its DIN SELV supply. |
| DIN-SVC-03 | Signals: GND, TXD, RXD (3.3 V logic), EN (reset), BOOT (ESP32-C3 GPIO9 strap, for ROM download), SVC (factory-reset request input). |
| DIN-SVC-04 | SVC has a pull-up and RC filtering; it is sampled **only during the first 2 s after reset**, never at runtime. |
| DIN-SVC-05 | Status LEDs (status only): power, network, fault. Patterns are defined in §4. |
| DIN-SVC-06 | Electrical protection of the service signals (series resistors / ESD) is evaluated in the DIN schematic phase, with the same open question on injection current as V1's UART evaluation. |
| DIN-SVC-07 | If USB (C3 USB-Serial/JTAG) is used as the service port instead of UART, VBUS must **not** power or back-power the board without a reviewed blocking arrangement (lesson from V1 ICSP). Decided in the DIN schematic phase. |

## 2. What a factory reset does
| Erased | Kept |
|---|---|
| Configuration (all sections), Wi-Fi and MQTT credentials, web password, user content preferences, event ledger, logs | Device ID, firmware (both slots), content generations on SD, calibration data, eFuse keys, the per-device setup password printed on the label |
After reset the unit plays nothing until configured. It starts provisioning (setup AP protected by the label password) and shows LED pattern P2.

## 3. Procedures
### Method A — console reset (primary)
1. The technician opens the cover and connects a **3.3 V-logic** USB-UART adapter (TX, RX, GND only) while the unit is powered from its DIN supply.
2. At the 115200 8N1 console, type `service` and the device ID printed on the label. The device answers with a one-time 6-character code and the warning text.
3. Type `factory-reset <code>` within 30 s. Wrong or late code → aborted and logged.
4. The device logs the event, erases (§2) and reboots. LED pattern P2 confirms.
5. Disconnect the adapter **before** removing power; close the cover.

### Method B — strap reset (firmware boots but the console is unusable)
1. With the unit **unpowered**, fit the service jumper SVC–GND (or hold the service tool).
2. Power on. If SVC is low at boot, the LEDs show pattern P3 (fast blink) for 10 s.
3. **Remove the jumper during those 10 s.** Only the sequence "held low at boot, then released inside the window" triggers the reset. Held for the whole window → aborted (prevents a stuck or shorted pin from wiping the unit at every boot). Never fitted → normal boot.
4. The reset is performed; pattern P2.

### Method C — reflash (firmware not bootable)
ROM download mode: BOOT (GPIO9) low during EN reset, then flash a **signed** image with the factory tool. On production units with secure boot / secure download mode only signed images are accepted. This is a factory/maintenance operation, not a user function.

## 4. LED patterns (proposal)
| Pattern | Meaning |
|---|---|
| P0 steady green | running, scheduling OK |
| P1 slow blink amber | network/HA unavailable (scheduling still OK) |
| P2 green/amber alternating | unconfigured / provisioning |
| P3 fast blink amber | service reset window open |
| P4 red | fault (clock invalid, storage failed, update rollback) — details via web/HA |

## 5. Protection against accidental activation (summary)
Physical: an internal, keyed, labelled connector that needs the cover opened. Electrical: SVC pull-up + RC, sampled only at boot. Logical: two-step actions with time windows (code entry or release within the window). Network: no network-initiated factory reset by default. An optional authenticated "reset configuration" in the web UI with password re-entry is an owner decision; proposed default **disabled** on DIN. Every attempt is logged with its reset reason.

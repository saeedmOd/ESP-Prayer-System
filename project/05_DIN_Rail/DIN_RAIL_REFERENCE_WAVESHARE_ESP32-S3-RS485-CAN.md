# DIN Rail Edition — Evaluation of the Waveshare ESP32-S3-RS485-CAN as a design reference

Date: 2026-12-05 · Status: **PLANNING NOTE — nothing purchased, designed, flashed or committed.**
Trigger: owner message 2026-12-05 — photo of the Waveshare ESP32-S3-RS485-CAN DIN-rail module, "this design is for the DIN Rail version".

Tags: **[V]** verified from the Waveshare schematic stored at `05_DIN_Rail/datasheets/ESP32-S3-RS485-CAN-Schematic.pdf` · **[W]** Waveshare web page / wiki (not a datasheet; re-check before relying on it) · **[A]** assumption · **[P]** proposal.

## 1. What the module is

| Item | Value | Source |
|---|---|---|
| MCU | ESP32-S3R8 (8 MB in-package PSRAM) | [V] |
| Flash | 16 MB | [W] |
| Power input | 7–36 V DC on terminal block; buck regulator MP1605GTF-Z | [W] range, [V] part |
| RS485 | SP3485EN, isolated (B0505LS-1W isolated DC/DC), SM712 surge protection, 120 Ω termination | [V] |
| CAN | TJA1051T/3/1J, SM24CANB-02HTG protection | [V] |
| RTC | PCF85063AT on I2C (RTC_SCL / RTC_SDA / RTC_INT) | [V] |
| USB | USB-C (native USB D+/D−), LTVS16H5.0ET5G protection | [V] |
| Free GPIO for the user | SH1.0 header with GND, 3V3, **IO1, IO2 only** | [W] + front label in photo |
| Audio output | **None** (no DAC, no I2S amplifier, no line out) | [V] none found in schematic |
| microSD | Waveshare page: none [W]; the schematic contains an "SD Card" text label → **unresolved, check the physical board** | — |
| Enclosure | DIN-rail housing, ≈ 91.6 × 23.3 × 58.7 mm, pluggable terminal blocks both ends, front label with LEDs (PWR / RS485 / CAN) | [W] |

## 2. Fit against the DIN Rail Edition requirements

| Owner requirement (earlier spec) | This module | Result |
|---|---|---|
| No user-facing controls; Web App + Home Assistant only; status LEDs | No front buttons (BOOT/RESET internal), LEDs only | ✅ matches the concept |
| Certified low-voltage supply in the panel, separation from mains | 7–36 V DC input → works from a DIN-rail 12/24 V PSU | ✅ good |
| Local scheduling, RTC | PCF85063 RTC on board | ✅ |
| **Audio output to an external amplifier** | **None**; only 2 free GPIO, I2S needs 3 (BCLK, WS, DOUT) | ❌ not usable as-is |
| Local audio storage (microSD) | Unclear / probably none | ❌ / to verify |
| Ethernet (Pro) | None | ❌ |
| Processor scope | ESP32-S3 — outside the current scope by rev 2.0 decision (S3 = future) | ⚠ |

**Conclusion [P]:** the Waveshare board itself is an industrial RS485/CAN gateway, not an audio device. Using it would need rework (re-purposing RS485 pins for I2S, adding a DAC and storage) — not recommended. It is an excellent **form-factor reference**: DIN housing, terminal-block 12/24 V input, front label with status LEDs, USB-C service port, no user controls.

## 3. Proposed direction for the DIN Rail Edition [P]

1. **Same look and form factor** as the reference: commercial DIN-rail plastic housing (fire-rated material, e.g., UL94 V-0, chosen from a manufacturer catalogue), pluggable terminal blocks, front label with LEDs, USB-C behind the front as service-only port.
2. **Electronics derived from V2 Smart Basic** (ESP32-C3 core, microSD, RTC, same firmware services) with a **line-level I2S DAC output** (e.g., PCM5102A-class, part to be verified) on terminal blocks or a 3.5 mm jack to the external amplifier — instead of the MAX98357A speaker amplifier.
3. Power: 12/24 V DC from a certified DIN-rail PSU → on-board buck → 3.3 V; reverse-polarity, surge and fuse protection at the input.
4. Factory reset via the service connector only (decision DF-6, P1 spec 07).
5. **3D printing:** suitable for fit/prototype enclosures only. A device installed in an electrical distribution panel should use a commercial housing in a fire-rated material; a printed PLA/PETG case should not be the production enclosure.

## 4. Open items

- Owner confirms whether DIN Rail returns to the current scope (rev 2.0 parked it).
- Owner confirms whether the photo is a **look/form-factor reference** or the **actual board** to use.
- Line-out DAC choice, connector type, and output level for the owner's amplifier.
- microSD presence on the Waveshare board (only relevant if the board itself is used).
- Applicable UAE safety/EMC requirements for panel-mounted devices (tracker F-05).

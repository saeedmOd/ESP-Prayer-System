# Rev B3 — Electrical Review (schematic level)

Working copy: EasyEDA project **Dfplayer_Athan_V1_revB**, sheet `cb058f48a0ce438184a6d0da95785d86`, saved 2026-12-04.
**Classification: schematic review + datasheet desk calculation. NOT physical validation. No PCB routed. Not approved for fabrication.**

## 1. Changes rev B2 → rev B3
| Item | Change | Reason |
|---|---|---|
| D1 SMBJ5.0A | pins renumbered: pin 1 = K (+5V), pin 2 = A (GND); bound to Littelfuse SMBJ5.0A C83333 footprint | B2 numbering was reversed vs. every SMB footprint (pad 1 = cathode band) → would have shorted +5V through a forward-biased diode |
| C17 (new) | 22 µF 16 V solid tantalum, Kyocera AVX TAJB226K016RNJ (C8020), + on +3.3V, in parallel with C4 at the AMS1117 output | AMS1117 datasheet stability clause (see §2) |
| U2 | bound to TI PCA9306DCUR footprint (C33196); pin electrical types per TI Table 5-1 | footprint binding |
| F1 | bound to F1812 land (provisional), MPN MF-MSMF200/16X-2 | footprint binding; Bourns Style-2 land still open |
| R1, R16 | 1 kΩ 1 % UNI-ROYAL 1206W4F1001T5E (C4410) — MPN was QR1206J10KP05 (10 kΩ) | BOM matched to schematic value |
| R9 | 22 kΩ 1 % UNI-ROYAL 1206W4F2202T5E (C25830) — MPN was AECR1206F47K0K9 (47 kΩ) | BOM matched to schematic value |
| C14, C16, R21–R25 | real MPNs + LCSC footprints (C14858, C14663, C25811, C23162, C25804); C16 now 50 V rated | BOM / footprint binding |

Connectivity: only D1 pin numbers and C17 changed (`netlist_diff_revB2_to_revB3.txt`). Rule check 36/36 PASS (`ERC_rules_revB3.txt`).

## 2. AMS1117 output capacitor (C4) — stability
Sources: AMS DS1117 and the LCSC C165482 (SK AMS1117) datasheet, both section *Stability*:
> "The circuit design used in the AMS1117 series requires the use of an output capacitor as part of the device frequency compensation. The addition of 22 µF solid tantalum on the output will ensure stability for all operating conditions. … larger values of output capacitor can be used."

- Neither datasheet gives an ESR window; the only condition stated as sufficient is 22 µF **solid tantalum**.
- Actual C4: HONOR **RVT0J101M0605** (LCSC C87857), 100 µF 6.3 V aluminium electrolytic. The HONOR RVT series sheet gives no ESR or impedance at 100 kHz; only tan δ ≤ 0.22 @120 Hz → ESR(120 Hz) ≤ 0.22 / (2π·120·100 µF) ≈ 2.9 Ω, impedance ratio Z(−40 °C)/Z(+20 °C) ≤ 4. (The RVT standard-rating table lists 6.3 V/100 µF in a 5 × 5.4 case, while the MPN suffix "0605" and the footprint are 6.3 × 5.4 mm — confirm with the supplier.)
- Conclusion: C4 alone is **not shown by the datasheet to guarantee stability** (unspecified ESR at loop frequencies, rising at low temperature).
- Resolution (rev B3): C17 = 22 µF solid tantalum TAJB226K016RNJ (AVX TAJ table: 22 µF/16 V, B case, ESR ≤ 2.3 Ω @100 kHz, DCL ≤ 3.5 µA) placed at the AMS1117 output, C4 kept as additional bulk ("larger values … can be used"). 16 V rating on a 3.3 V rail = ~21 % of rating.
- Layout requirement: C17 must sit next to AMS1117 pin 2/TAB with a short GND return to pin 1.
- Remaining: loop stability is still only datasheet-argued; verify on the built board with a load-step test (NOT PERFORMED).

## 3. PCA9306 wiring (TI SCPS113O, Fig. 9-1, §6.3, §9.2.1)
| Requirement | Rev B3 | Status |
|---|---|---|
| VREF1 (pin 2) = low-side supply, 1.2 V ≤ VREF1 ≤ VREF2 − 0.6 V | +3.3V | ✔ |
| VREF2 (pin 7) tied to EN (pin 8) | net PCA_VREF2 | ✔ |
| VREF2/EN pulled to VDPU through ~200 kΩ | R21 200 kΩ 1 % to +5V | ✔ |
| 100 pF filter capacitor on VREF2 recommended | C14 100 pF C0G to GND | ✔ |
| VREF2 between VREF1 + 0.6 V (3.9 V) and 5.5 V | +5V rail; a 5 V ±5 % adapter gives 4.75–5.25 V | ✔ (needs ≥ 3.9 V) |
| Pull-ups on both sides | SDA1/SCL1: R22/R23 4.7 kΩ to +3.3V; SDA2/SCL2: R24/R25 10 kΩ to +5V | ✔ |
| GND pin 1 | GND | ✔ |
| Low side max voltage | SDA1/SCL1 limited to ≈VREF1 by the pass FET; ESP VIH max 3.6 V | ✔ |

Sink current when any device pulls the line low (switch on, both pull-ups in parallel): 3.3 V/4.7 kΩ + 5 V/10 kΩ = 0.70 + 0.50 = 1.20 mA (≤ 3 mA standard-mode). Typical PCF8574 LCD backpacks add their own 4.7–10 kΩ pull-ups to 5 V (not in this schematic): worst case +1.06 mA → 2.26 mA, still ≤ 3 mA; I_PASS limit 64 mA (abs. recommended). LCD backpack pull-up values must be measured on the actual module (NOT PERFORMED).
OLED header and a future DS3231 are on the 3.3 V side (GPIO4/GPIO5). Note: OLED header pin order is 1 = +3.3V, 2 = SDA (GPIO4), 3 = SCL (GPIO5), 4 = GND — must match the specific OLED module (many are GND-VCC-SCL-SDA).

## 4. 5 V input protection — limitation (must not be read as 12 V protection)
Parts: F1 MF-MSMF200/16X (Ihold 2.00 A, Itrip 3.50 A @23 °C; Ihold 1.48 A @60 °C; Vmax 16 V) and D1 SMBJ5.0A (VR 5.0 V, VBR 6.40–7.00 V, VC 9.2 V @ 65.3 A, IR ≤ 800 µA, PD 5 W *on an infinite heat sink*).

What it does: clamps short ESD/surge pulses on the 5 V input and limits a hard short after F1 trips.

What it does **not** guarantee:
- **9–12 V adapter:** D1 starts conducting at 6.4–7.0 V. If the adapter can deliver ≥ 3.5 A, F1 trips within seconds and the board may survive. If the adapter current-limits below Itrip (e.g. 12 V/1–2 A types), F1 does not trip, D1 dissipates ≈ 7 V × I (7–14 W) continuously — far above what an SMB can dissipate on FR-4 — and the +5V rail sits at ≈ 7 V. DFPlayer (VCC max 5.0 V per DFRobot manual) and the LCD module are over-voltaged; D1 can fail short or open. If it fails open the full adapter voltage reaches the +5V rail.
- **Reverse polarity:** D1 conducts forward; the rail sits near −1 V until F1 trips, if it trips at all. Not a reverse-polarity protection.
- Even a correct 5 V adapter at +5 % (5.25 V) exceeds the DFPlayer's stated 5.0 V maximum (pre-existing V1 condition).
Requirement stays: **external certified isolated 5 V adapter, centre-positive, 5 V ONLY** (silkscreen at DC12). Real over-voltage protection would need e.g. an OVP load switch/eFuse — a design decision for a later revision, not added here.

## 5. DC jack DC12 — SOFNG DC-005 2.0 mm (LCSC C111567)
- Pin/polarity (from SOFNG drawing + verified footprint geometry): pad 1 = rear on-axis terminal = **centre pin (2.0 mm brass)** → VIN_5V_RAW (+). Pad 2 (on-axis, 6.2 mm forward) and pad 3 (side) are the sleeve/switch contacts → both on GND. Because both are grounded, the sleeve is at GND whether or not the switch contact opens with the plug inserted. Mating plug: 5.5 mm OD / 2.0 mm ID barrel, centre positive.
- Current rating: SOFNG sheet lists **24 V 3.0 A (grade A)** and **24 V 1.0 A (grades B/C)**; the approval drawing for DC-005-T20 does not state which grade C111567 is. LCSC lists 12 V 3 A (distributor data). **Use 1.0 A as the design limit until SOFNG/LCSC confirm grade A.** Operating range −10 to +60 °C, contact resistance ≤ 100 mΩ.
- Consequence: F1 Ihold (2.0 A) is above a 1.0 A jack rating, so F1 does not protect the jack between 1 and 2 A. Estimated V1 peak load (ESP8266 TX bursts ~0.2–0.3 A via LDO, DFPlayer + 3 W speaker up to ~0.8 A, LCD backlight, buzzer) ≈ 1 A — an estimate, NOT measured. Decision needed: confirm grade A, or select a 2.0 mm jack rated ≥ 2 A.

## 6. BOM values vs schematic
R1/R16 = 1 kΩ 1 % (1206W4F1001T5E), R9 = 22 kΩ 1 % (1206W4F2202T5E): values in the exported BOM and netlist agree with the schematic. Unchanged pre-existing BOM gaps (no MPN): C2/C7 220 µF, C8, R7/R8, R12–R14, Q1 BC547, U1 DFPlayer module, LCD1, OLED header, BUTTON2 header.

## 7. Open items before PCB layout approval
1. F1 Bourns Style-2 footprint; optional TI DCU land for U2, Littelfuse land for D1.
2. DC jack grade/current rating confirmation or replacement.
3. Over-voltage protection decision (§4).
4. C4 supplier confirmation (case size) — stability now covered by C17.
5. Existing PCB `PCB_Dfplayer_Athan copy` still holds the old mains circuit and old netlist; it must not be updated or used.
6. All bench tests: NOT PERFORMED.

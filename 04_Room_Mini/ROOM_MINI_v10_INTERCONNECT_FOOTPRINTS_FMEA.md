# Room Mini — v10: board interconnect, footprint drawings, 0.1 % FMEA

Date: 2026-12-07 · EasyEDA Std 6.5.61 · `RM_PROTECTION_v04` (7 sheets, all saved)
Tags: [V] datasheet · [W] web/EasyEDA-library snapshot · [C] calculated · [A] assumption · [P] proposed · [NP] not performed
No PCB, fabrication, ordering, flashing, cutting or printing. FreeCAD v00/v01 unchanged.

## 1. Schematic changes (Sheet 4)
| Item | Change |
|---|---|
| J25 (main PCB) + J26 (top PCB) | FFC 0.5 mm, 12 pins, 1:1 (same pin = same net). 1 VSYS · 2 GND · 3 +3V3 · 4 I2C_SCL · 5 GND · 6 I2C_SDA · 7 ENC_A · 8 GND · 9 ENC_B · 10 WHEEL_SW · 11 STOP_SW · 12 BUZZER_EN |
| J22 OLED | Package changed from 2.54 header to `PAD-SMD-8P-P1.5` (wire/FPC solder pads) [P] — pins/nets unchanged |

Crossing nets were derived from the netlist (parts assigned to the top PCB: SW1, SW2, BZ1, Q20, R81, R82, D20, U21, C84, D21–D24, R83–R86, R75–R80, C80–C83) [C]. Loads on the FFC: buzzer ≈ 20 mA at 3 V [V curve], LEDs ≤ 4 × ≈ 13 mA [C], encoder/switch pull-ups µA → ≪ 0.5 A per contact typical of 0.5 mm FFC [A — confirm with the chosen connector].
I2C over FFC: ≈ 1 pF/cm extra [A] → still within the 100 kHz budget (≤ 251 pF with 4.7 kΩ) [C].
Note for layout: EasyEDA will show J25↔J26 as one net (ratsnest across the two outlines) — expected for a single-project two-board design.

Verification: 163 parts, 0 EasyEDA problems, only the 24 new J25/J26 pins changed versus the saved pin→net baseline (`v09_exports/pin_net_baseline_v09.json`), no pin in two nets, link pinout 12/12 correct, 0 duplicate internal IDs. New baseline: `v09_exports/pin_net_baseline_v10.json`.

## 2. Layout requirements recorded (not yet a PCB)
- **ESP32-C3-MINI-1 antenna overhangs the main-PCB edge** (Espressif placement guidance: antenna area outside the board or over a copper-free keep-out) [W — confirm against the module datasheet §PCB layout before placement]. Enclosure check needed: no metal/battery near the antenna region [NP].
- Main-PCB bottom: only parts ≤ 1.1 mm (0402/0603 R/C, X1SON, DSBGA, X2QFN, WSON, test pads).
- 4-layer stack-up (GND / PWR planes inside) [P].
- Battery connector stays JST-PH-3 (2.0 A) — GH (1.0 A) rejected because of 1.22 A peak [user decision].

## 3. 0.1 % resistors — FMEA-driven composition [C]
Rule from the user: a short (or open) of any single element must move the cut-off **earlier** (fail-safe), never above 45 °C.

Direction analysis (channel topology, DESK_REVIEW_v02 §2.3):
| Position | Value ↓ effect | Value ↑ effect | Series pair | **Parallel pair** |
|---|---|---|---|---|
| Rt (VREF→NODE) | NODE ↑ → reads colder → cut later (**unsafe**) | reads hotter → earlier (safe) | element short → Rt ↓ (**unsafe**, e.g. 200 Ω shorted: ≈ +1.1 K, could exceed 45 °C) | element open → Rt ↑ (safe); element short → Rt = 0 → NODE = VREF → open-sensor fault → charge blocked (safe) ✔ |
| Rb (reference, bottom) | IN− ↓ → cut later (**unsafe**) | earlier (safe) | element short → **unsafe** | element open → Rb ↑ (safe); element short → Rb = 0 (same as existing single-Rb short, covered by channel B) ✔ |
| Rh (hysteresis NODE↔G) | stronger pull-up while "safe" → cut later (**unsafe**; e.g. 10 k → no cut at 45 °C) | weaker hysteresis (safe) | element short → **unsafe** | element open → Rh ↑ (safe); element short → Rh = 0 → G tied to NODE → MOSFET off → blocked (safe, as v02) ✔ |
| Rc/Rd (open-sensor detect) | only changes open-detect threshold; no effect on the 45 °C cut | — | acceptable | acceptable |
| R40 (NTC_C → ADC, firmware only) | not a hardware protection path | — | acceptable | acceptable |

**Conclusion: series pairs are NOT acceptable for Rt, Rb, Rh. Use parallel pairs there.** (This also corrects my v09 table: the "2.00k" part C133205 is actually 200 Ω, and the Rt series idea is withdrawn.)

Candidate combinations (nominal error) and stock (EasyEDA/LCSC snapshot 2026-12-07; server rate-limited, so partial):
| Position | Combination | Error | Stock |
|---|---|---|---|
| Rh 110k | **220k ∥ 220k** (RT0603BRE07220KL, C326764) | 0.000 % | ✔ 4 800 |
| Rt 4.42k | 6.2k ∥ 15.4k (C136948 ∥ C861681/C25812724) | 0.008 % | 6.2k ✔ 540 · 15.4k **unknown** |
| Rb 124k | 165k ∥ 499k (C861689/C95612 ∥ C517413) | 0.001 % | 499k ✔ 460 · 165k **unknown** |
| Rc 3.09k | 390 Ω + 2.7k (C861868 + C705844) | 0.000 % | 2.7k ✔ 4 900 · 390 Ω unknown |
| R40 8.2k | **1.4k + 6.8k** (C136956 + C705876) | 0.000 % | ✔ 4 790 / 2 580 |
| Ra/Rd 100k | single (C54345) | — | ✔ 14 080 |

Tolerance: parallel or series combinations of ±0.1 % parts stay within ±0.1 % → worst-case cut-off 41.4–44.3 °C (v02) unchanged, provided nominal error ≤ 0.02 % and TCR ≤ 25 ppm [C].
Not yet applied to the schematic: waiting for stock of 15.4k, 165k, 390 Ω and your approval of the change from "series" to "parallel" for Rt/Rb/Rh.

## 4. Footprint drawings (PyMuPDF installed in `tools/pylibs`, project-local)
### Buzzer CMI-9605IC-0380T [V] (`datasheets/_rendered/BZ_SameSky_CMI-9605IC-0380T_p2.png`)
Body Ø9.6 ± 0.2 × 5.0 mm; pins 2 × Ø0.6 ± 0.05, length 5.5 / 1.5 mm; **pitch 5.0 mm**; recommended PCB: holes 2 × Ø0.8, pads 2 × Ø2.0; (+) marked. Identical body to 0580T [W] → the 0580T library footprint (P5.00) is usable **if its hole is ≥ 0.8 mm** — check when binding.
### Encoder PEC11R-2xxxF-Sxxxx (our 2215F-S0024) [V] (`datasheets/_rendered/PEC11R-2xxxF-S_detail.png`)
- 5 pin holes Ø1.0 +0.1/−0, two rows 2.5 mm apart; A–C–B pitch 2.5 mm (A↔B 5.0 mm); switch pins in the other row.
- 2 mounting-tab slots 2.0 +0.2/−0 × 2.1 +0.2/−0, spaced 10.8 mm.
- Body 12.5 wide × 13.4 high; shaft axis 10 mm above PCB ("side facing 10 mm"); bushing M7 × 0.75; flatted shaft Ø6, L 15 mm.
- Open point [A]: exact x-positions of the two switch holes and the reference edge of the 10.8 mm dimension → verify against Bourns' downloadable footprint/3D model before drawing.
### Molex 104031-0811
Sales drawing still needed (user will provide `1040310811_sd.pdf`), or choose an LCSC-library microSD socket.

## 5. Open
- Stock: 15.4k, 165k, 390 Ω 0.1 % (re-query later, low rate).
- Approve parallel pairs for Rt/Rb/Rh → then apply on Sheet 1 + FMEA table update.
- FFC connector part number (0.5 mm, 12P, height, top/bottom contacts) [P].
- Footprint binding in EasyEDA (library API, throttled) [NP].

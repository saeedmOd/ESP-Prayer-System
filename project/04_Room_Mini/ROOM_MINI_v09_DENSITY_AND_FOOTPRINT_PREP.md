# Room Mini — v09: density reduction + footprint preparation

Date: 2026-12-07 · EasyEDA Std 6.5.61 · project `RM_PROTECTION_v04` (7 sheets, all saved)
Tags: [V] datasheet · [W] web / EasyEDA-library snapshot · [C] calculated · [A] assumption · [P] proposed · [NP] not performed
No PCB, fabrication, ordering, flashing, cutting or printing. FreeCAD v00/v01 unchanged.

## 1. Applied schematic changes
| Change | Sheet | Detail |
|---|---|---|
| CR1220 BT1 + BAT54 D28 removed | 7 | U26 VBAT → GND, as the datasheet requires when VBAT is unused ("If VBAT is not used, connect to ground") [V] |
| TH1/TH2/TH3 → **J24 6-pin** | 1 | Pin order: 1 NODE_A, 2 GND, 3 NODE_B, 4 GND, 5 BAT_NTC_ADC, 6 GND. Each NTC has its own GND pin; adjacent-pin short can only be signal↔GND (= "NTC shorted", already a safe case in FMEA v02: hot → charge blocked) |

Verification: 161 parts, 0 EasyEDA problems, 170 critical-pin expectations / 0 mismatches, no pin in two nets, no shorted 2-pin parts, 0 duplicate internal IDs, EasyEDA BOM export OK.

### Consequences to note
- RTC without backup [C/A]: time is kept as long as +3V3 exists (TPS63802 EN = VSYS, so +3V3 stays on while the cell has charge). Time is lost only if the cell is removed or the PCM disconnects it. After such a loss DS3231 sets OSF = 1 [V] → firmware must treat time as invalid until NTP/manual set (and must not trigger Athan on an invalid time).
- J24 common cause [C]: unplugged connector opens all three NTCs → channels A and B block charging (open-NTC = fault, FMEA v02) and NTC_C open → firmware fault. Fail-safe. The new FMEA item is "single connector = one mechanical common cause"; accepted because its failure direction is safe [P – review].
- I2C fixed at 100 kHz (firmware rule).

## 2. 0.1 % resistors — stocked-value combinations [C, stock partly NP]
Only 100k 0.1 % was confirmed in stock (C54345 TC0325B1003T5E, 14 080 pcs; C326758 RT0603BRE07100KL, 2 160 pcs) and 4.22k 0.1 % (C705864, 4 140 pcs). Exact single values (4.42k, 124k, 3.09k, 110k, 8.2k) exist in the library but have no LCSC stock listing.

Series combinations with **0.000 % nominal error**:
| Position | Target | Combination | LCSC |
|---|---|---|---|
| Rt (R10/R20) | 4.42k | **200 Ω** + 4.22k (C133205 = TC0325B2000T5E = 200 Ω; "2.00k" was a labelling error, corrected 2026-12-07) — superseded by v10 §3 (parallel, fail-safe) | C133205 + C705864 (4.22k in stock) |
| Rb (R12/R22) | 124k | 24.0k + 100k | C60588 + C54345 (100k in stock) |
| Rc (R13/R23) | 3.09k | 390 Ω + 2.7k | C861868 + C705844 |
| Rh (R15/R25) | 110k | 10.0k + 100k | C39050 + C54345 (100k in stock) |
| R40 (NTC_C) | 8.2k | 330 Ω + 7.87k | C85333 + C862288 |

Tolerance [C]: for two ±0.1 % resistors in series, \( \delta_{tot} = \frac{a\,\delta_a + b\,\delta_b}{a+b} \le 0.1\,\% \) → the worst-case thresholds of FMEA v02 (cut-off 41.4–44.3 °C ≤ 45 °C) remain valid, provided both parts are ±0.1 % / ≤25 ppm.
Cost: +11 resistors 0603 (≈ 37 mm², bottom side).
FMEA addition [C]: one resistor of a series pair shorted → value shifts by the other's share (e.g. Rb 124k→100k or 24k). Must be re-run for each pair before adoption [NP].
**Not applied to the schematic yet**: stock of the partner values could not be confirmed (LCSC server returned HTTP 403 after the scan — rate limit). Apply after stock check + your approval (protection circuit).

## 3. Custom / doubtful footprints
| Part | Finding | Status |
|---|---|---|
| PEC11R-2215F-S0024 | Valid code per Bourns "How to order" [V]: 2 = PC pin vertical / side-facing 10 mm, 2 = 24 detents, 15 mm shaft, F flatted, S push switch, 24 pulses | Land pattern dimensions are vector graphics in the PDF — need a PDF renderer or the user to read them |
| Molex 104031-0811 | Local PDF is only the product overview (no drawing). Drawing download (molex.com/pdm_docs/sd/1040310811_sd.pdf) timed out | Need the sales drawing |
| CMI-9605IC-0380T vs 0580T | Both Ø9.6 × 5.0 mm [V/W]; only the rated voltage differs [W]. Pin pitch is in the drawing graphic only; library footprint for 0580T = P5.00 | Pitch to be confirmed visually before using C3811713's footprint |

## 4. Density after the approved measures [C, courtyard estimate A]
Assumptions: 4-layer; main-board bottom only for parts ≤ 1.1 mm (0402/0603 R/C, X1SON, DSBGA, X2QFN, WSON, test pads); 0805 caps, SOT-23, QFN-with-EP, connectors stay on top; UI parts (SW1, SW2, BZ1, D21–D24, PCA9633 + their R/C, Q20/D20) on the top board; 4 mounting-hole keep-outs.

| Area | Before (one side) | Now |
|---|---|---|
| Main board top | 88 % (whole design) | **≈ 71 %** |
| Main board bottom | — | ≈ 16 % |
| Top board 62 × 14 | — | ≈ 67 % (PEC11R 12.5 × 13 in 14 mm depth: 0.5 mm margin [A]) |

71 % is still above the ~50–60 % comfortable guideline [A]. Largest remaining top items: ESP32 module + antenna keep-out 308, microSD 210, DS3231SN 126, TRRS 84, USB-C 72, OLED header 63, TCA9535 61, JST-PH-3 60 mm².
Further options [P]: (1) ESP32 antenna overhanging the board edge (≈ −80 mm²); (2) OLED via FPC/solder pads instead of 2.54 header (≈ −40); (3) battery JST-PH-3 → GH-3 if current rating allows (≈ −35) → ≈ 63 %. Also needed: a top-board ↔ main-board connector (I2C + encoder + STOP + buzzer + power ≈ 10–12 pins) [P].

## 5. Library footprint binding — blocked
Binding real footprints needs the EasyEDA/LCSC library API (footprint UUIDs). After ~400 lookups the server returned HTTP 403 (CloudFront rate limit). I stopped to avoid a longer block. Resume later at low rate [NP].

## 6. Exports
- `electronics/RM_PROTECTION_v04_easyeda/v09_exports/BOM_RM_PROTECTION_v04_2026-12-07.csv` (161 parts)
- `electronics/RM_PROTECTION_v04_easyeda/v09_exports/Sheet_7_2026-12-07.net` (project netlist)

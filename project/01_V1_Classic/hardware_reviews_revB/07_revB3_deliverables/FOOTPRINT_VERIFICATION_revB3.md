# Rev B3 — Symbol & Footprint Verification Report

Project: EasyEDA **Dfplayer_Athan_V1_revB**, sheet `cb058f48a0ce438184a6d0da95785d86` (working copy).
Originals (`Dfplayer_Athan_AC/Sheet_1`, `PCB_Dfplayer_Athan copy`) untouched — verified by canonical JSON hash (see `originals_check_after_revB3.json`).

**Classification: schematic / library review only.** No PCB has been routed, no board built, nothing physically validated.

Method
- Footprints were pulled from the EasyEDA/LCSC library *inside the editor* (`/api/products/<LCSC>/components`, snapshot in `06_revB3_review/lcsc_library_snapshot.json`), pad geometry extracted (mm, origin = footprint centre), and compared with the manufacturer drawings rendered from the PDFs in `datasheets/` (renders in `06_revB3_review/datasheet_renders/`).
- Symbol pin numbers were read from the sheet (`pin.num`), not from the visible names, and compared against the datasheet pin tables and against the footprint pad numbers.
- The rev B2 parts were hand-drawn with a package name only (no footprint bound). In rev B3 each one is bound to a real library footprint (`puuid`) whose pad numbering was verified; the PCB footprint is what *Convert to PCB* will place.

## Verdict summary

| Ref | Part (MPN) | Symbol pins vs datasheet | Footprint bound (rev B3) | Pad map vs datasheet | Land vs mfr recommendation | Result |
|---|---|---|---|---|---|---|
| **D1** | Littelfuse SMBJ5.0A (LCSC C83333) | **B2 defect found & fixed**: B2 had pin1 = A. Now pin1 = K → +5V, pin2 = A → GND | `SMB_L4.6-W3.6-LS5.3-RD` (C83333) | pad 1 = cathode band (silk band + marker at pad 1 side) ✔ | pads 2.05 × 2.19 mm, gap 2.68 mm vs Littelfuse J ≥ 2.16, I ≥ 2.26, K ≤ 2.74: pads ~5 % under the min | **PASS (polarity)**, minor land deviation |
| **U2** | TI PCA9306DCUR (LCSC C33196) | 1 GND, 2 VREF1, 3 SCL1, 4 SDA1, 5 SDA2, 6 SCL2, 7 VREF2, 8 EN = TI Table 5-1 (DCU) ✔; pin types set per TI (EN/VREF = I, SCL/SDA = I/O, GND = power) | `SSOP-8_L2.0-W2.3-P0.50-LS3.1-BR` (C33196) | pads 1–4 one row, 5–8 other row, counter-clockwise from top, pin-1 marker at pad 1 ✔ | pads 0.70 × 0.26 mm, rows 2.70 mm c-c vs TI DCU0008A 0.85 × 0.30, rows 3.10 mm: **shorter toe** | **PASS (pinout)**, land deviation → use TI land before layout |
| **F1** | Bourns MF-MSMF200/16X-2 (not in LCSC library) | 2-terminal, non-polar ✔ | `F1812` (from C210838/C210837, same Bourns MF-MSMF body) | non-polar | pads 1.41 × 3.50 mm, gap 2.30 mm vs Bourns *Style 2* 1.68 × 2.95 mm, gap 3.10 mm | **OPEN**: land does not match Bourns Style 2 → custom footprint required before layout |
| **C17** (new) | Kyocera AVX TAJB226K016RNJ (C8020) | pin 1 = + (anode), wired to +3.3V ✔ | `CASE-B_3528` (C8020) | pad 1 = anode (silk band on pad-1 side) ✔ | body 3.5 × 2.8, W1 2.2, A 0.8 mm (AVX) — pads 1.51 × 2.38 mm cover terminations; AVX gives no land pattern in the TAJ PDF | PASS (polarity), land = library generic |
| **C16** | Yageo CC0603KRX7R9BB104 100 nF X7R 50 V (C14663) | non-polar | `C0603` | — | pads 0.80 × 0.90, gap 0.60, overall 2.20 mm vs Samsung 1608 ±0.10: b 0.60–0.65, c 0.80–0.85, a 0.50–0.55 (a+2b ≤ 1.85) — larger than recommended | PASS, minor land deviation |
| **C14** | Samsung CL10C101JB8NNNC 100 pF C0G 50 V (C14858) | non-polar | `C0603` | — | same as C16 (Samsung table applies directly) | PASS, minor land deviation |
| **R21–R25** | UNI-ROYAL 0603WAF2003T5E / 4701 / 1002 (C25811, C23162, C25804) | non-polar | `R0603` | — | pads 0.81 × 0.86, gap 0.70, overall 2.31 mm vs Uni-Royal §11.3: A 0.9, B 0.65, C 0.8, D 2.1 mm | PASS, minor land deviation |
| **R1, R16** | UNI-ROYAL 1206W4F1001T5E 1 kΩ 1 % (C4410) | non-polar | existing `R1206` (unchanged) | — | pads 1.20 × 1.90, gap 2.00, overall 4.40 mm vs Uni-Royal A 2.0, B 1.1, C 1.6, D 4.2 mm | PASS (gap matches; pads 0.1/0.3 mm larger) |
| **R9** | UNI-ROYAL 1206W4F2202T5E 22 kΩ 1 % (C25830) | non-polar | existing `R1206` | — | as R1 | PASS |
| **AMS1117** (`5V_TO_3.1V`) | SK AMS1117-3.3 (C165482) — TAB net changed in B2 | symbol numbers: 1 = GND, 2 = Out, 3 = In, 4 = TAB ✔ (AMS: 1 GND/ADJ, 2 VOUT, 3 VIN, TAB = VOUT) | existing sheet footprint `SOT-223…` uuid `cc1e17e6…` | pads 1–3 at 2.30 mm pitch, tab pad 4; pad numbers match pins ✔ | pads 2.16 × 1.09 mm, tab 2.16 × 3.51 mm, rows 6.20 mm c-c | PASS |
| **DC12** | SOFNG DC-005 2.0 mm (C111567) | 3 pins | existing sheet footprint `DC-IN-TH_DC005` uuid `13376700…` | pad 1 = rear on-axis = **centre pin**; pad 2 on-axis 6.2 mm ahead; pad 3 side. Matches drawing (on-axis terminals 7.8 and 14.0 mm from front → 6.2 mm) ✔ | slots 1.2 × 3.7 mm in 2.0 × 4.6 mm pads; blades 0.3–0.4 mm thick, ≈2.9 mm wide | PASS (geometry), see rating below |

Pin electrical types: library parts carry type 0 (undefined) everywhere in this design, as before. The only part with datasheet-defined pin directions that changed is U2; its types now follow TI Table 5-1. Two-terminal parts stay "undefined" (EasyEDA Std has no passive type).

## Critical finding (rev B2 → B3)
The rev B2 hand-drawn D1 used pin 1 = A / pin 2 = K. Every SMB footprint in the LCSC library (and the Littelfuse drawing) puts the **cathode band on pad 1**. Converting B2 to a PCB would have placed the anode on +5V and the cathode on GND — a forward-biased diode across the supply. Rev B3 renumbers the pins (pin 1 = K at the +5V end, pin 2 = A at the GND end); the drawn symbol and the wiring are unchanged. Exported netlist: `D1-1 = +5V`, `D1-2 = GND`.

## Open footprint actions before any layout
1. F1: create a Bourns MF-MSMF *Style 2* land (2 × 1.68 × 2.95 mm pads, 3.10 mm gap, 4.78 mm pitch) and bind it.
2. U2: preferably replace the C33196 land with TI DCU0008A (8 × 0.85 × 0.30 mm, 0.5 mm pitch, rows 3.10 mm c-c).
3. D1: optional — enlarge pads to Littelfuse minimum (≥ 2.16 × 2.26 mm, gap ≤ 2.74 mm).
4. Passives: acceptable as generic EIA lands; adopt manufacturer lands if the assembler requests.
5. ESP-12F, DFPlayer, LCD, OLED header, encoder and other unchanged parts were not re-reviewed in this step (verified in Phase 0 / rev B where applicable).

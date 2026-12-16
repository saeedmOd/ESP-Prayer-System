# Rev B4 — Electrical review addendum (schematic level)

**Classification: schematic review + datasheet desk check. NOT physical validation. No PCB routing or fabrication approved. Bench tests: NOT PERFORMED.**

## Changes rev B3 → rev B4
| Ref | Change | Connectivity |
|---|---|---|
| DC12 | SOFNG DC005-2.0MM (C111567, rating grade unspecified) → **Same Sky/CUI PJ-002AH** (C2961147), 5.0 A / 24 Vdc per manufacturer datasheet | unchanged: 1 = VIN_5V_RAW, 2 + 3 = GND |
| F1 | footprint F1812 (LCSC generic) → dedicated `F1812_BOURNS_MF-MSMF_STYLE2` per Bourns p.7 Style 2 | unchanged |
| Sheet note | "Rev B2 input protection …" now names DC12 = PJ-002AH 5 A, centre + | — |

Netlist diff rev B3 → B4: component/footprint changes only, **no pin-to-net change** (`netlist_diff_revB3_to_revB4.txt`). Rule check 18/18 PASS (`ERC_rules_revB4.txt`).

## DC input current chain
Jack 5.0 A ≥ F1 Itrip 3.5 A > F1 Ihold 2.0 A (1.48 A at 60 °C) > estimated V1 peak load ≈ 1 A (estimate, NOT measured). The jack is no longer the weakest element; F1 now trips below the jack rating.

## 5 V input protection — limitation (unchanged, explicit)
The present 5 V input circuit (F1 MF-MSMF200/16X + D1 SMBJ5.0A) is **not guaranteed to protect against a 9–12 V adapter or against reverse polarity**:
- With a 9–12 V adapter that current-limits below F1's 3.5 A trip current, D1 (VBR 6.4–7.0 V) conducts continuously and must dissipate roughly 7 V × I (7–14 W at 1–2 A), far above what an SMB package can dissipate on FR-4. The +5 V rail is held near 7 V, above the DFPlayer's 5.0 V maximum. D1 may fail open, after which the full adapter voltage reaches the +5 V rail.
- With reverse polarity D1 conducts forward; the rail sits near −1 V until F1 trips, if the adapter can supply the trip current at all.
- Requirement remains: external certified isolated **5 V only, centre-positive** adapter. Real over-voltage/reverse protection (eFuse/OVP switch) is an open design decision.

## PCA9306 and AMS1117 — status: UNDER SCHEMATIC REVIEW (not closed)
| Item | Verified so far | Still to verify before closing |
|---|---|---|
| PCA9306 wiring | pinout vs TI Table 5-1; VREF1/VREF2/EN/200 kΩ/100 pF/pull-ups vs Fig. 9-1 and §6.3 | final footprint (C33196 land vs TI DCU0008A land), LCD backpack pull-up values on the actual module, bus capacitance/rise time |
| AMS1117 stability | datasheet clause (22 µF solid tantalum); C17 TAJB226K016RNJ 22 µF/16 V, ESR ≤ 2.3 Ω @100 kHz from the AVX TAJ table | C4 supplier data (HONOR RVT table lists 100 µF/6.3 V as 5 × 5.4 mm while the MPN suffix and footprint say 6.3 × 5.4 mm); C17 land pattern (AVX TAJ PDF gives no land pattern); thermal check of SOT-223 at the measured load; load-step test on hardware (NOT PERFORMED) |

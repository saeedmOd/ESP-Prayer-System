# Room Mini — v10b: FFC cable rule, PEC11R land pattern, 0.1 % stock

Date: 2026-12-07 · Tags: [V] datasheet · [W] web/library snapshot · [C] calculated · [A] assumption · [P] proposed · [NP] not performed
Schematic: only a text note added on Sheet 4 (saved). No protection-circuit change yet.

## 1. FFC J25 ↔ J26 (0.5 mm, 12P, horizontal low-profile, bottom contact — user decision)
Geometry check [C] (two identical bottom-contact connectors, pin 1 on the left when viewed into the opening from above):
| Mounting / routing | Same-side cable (Molex "Type A") | Opposite-side cable (Molex "Type D") |
|---|---|---|
| Both boards coplanar, openings facing each other | 1↔12 (reversed) | **1↔1** |
| Boards stacked, both connectors on the component (top) face, cable makes a U-turn | face mismatch (contacts wrong side) | **1↔1** |
| J26 on the UNDERSIDE of the top PCB facing the main PCB | 1↔12 (reversed) | face mismatch |

Rule recorded (Sheet 4 note + BOM/assembly spec): **with the current 1:1 schematic mapping, use only opposite-side-contact FFC (Type D), and keep both connectors on the component side of their boards.** If the 3-D routing puts J26 on the underside, the J26 pin mapping must be re-issued (13 − n) before layout. Assembly gate: continuity J25.1 (VSYS) ↔ J26.1 and J25.12 ↔ J26.12 before first power [NP].
Note: "Type A/D" are Molex Premo-Flex terms; other vendors use "Type 1/2" or "same/opposite side" — the BOM line must state "contacts on opposite sides", not only a letter.

Connector candidates (EasyEDA/LCSC library [W], datasheets not yet checked for contact side/height [NP]):
| LCSC | Part | Note |
|---|---|---|
| C424659 / C6619603 | Hirose FH34SRJ-12S-0.5SH | brand part; confirm contact side and 1.0 mm height in datasheet |
| C456453 | TXGA FFC05035-12SBD133W5M | listed as H = 1.0 mm, back-lock |
| C388698 | XKB X05B20U12T | horizontal, lower-contact (description "卧式下接") |

## 2. PEC11R-2215F-S0024 land pattern [V, from the vector drawing, `datasheets/_rendered/PEC11R-2xxxF-S_layout_zoom.png`]
Origin = pin C, X along the pin row, Y toward the switch-pin row:
| Feature | Position (mm) | Size |
|---|---|---|
| A / C / B | (−2.5, 0) / (0, 0) / (+2.5, 0) | hole Ø1.0 +0.1/−0 |
| Switch pins S1 / S2 | (−2.5, +2.5) / (+2.5, +2.5) — directly above A and B | hole Ø1.0 +0.1/−0 |
| Mounting slots (2) | (±6.4, +1.25) | 2.0 (+0.2/−0) in X × 2.1 (+0.2/−0) in Y |
- **The 10.8 mm dimension is the inner gap between the two slots** (arrows end on the slot inner edges) → slot centre-to-centre = 10.8 + 2.0 = 12.8 mm. My earlier "10.8 spacing" wording was imprecise.
- Slots are centred on the line midway between the two pin rows (dashed centre line).
- Drawing is not to scale (vector centres give ≈ 11.3 mm) — dimensions above use the dimensioned values only.
- Body 12.5 × 13.4 mm, shaft axis 10 mm above PCB, M7 × 0.75 bushing, Ø6 flatted shaft 15 mm.
- Pad annulus (copper) not specified by Bourns → [P] Ø1.8 mm pads for Ø1.0 holes; slots plated, pad 3.0 × 3.1 mm.
- Cross-check: no Bourns PEC11R footprint in the installed KiCad 10 library (only PEC09/PEC12R) [V].

## 3. Buzzer CMI-9605IC-0380T [V]
Pitch 5.0 mm, holes 2 × Ø0.8, pads 2 × Ø2.0, pins Ø0.6, body Ø9.6 × 5.0 → library footprint of 0580T (P5.00) is acceptable if hole ≥ 0.8 mm.

## 4. 0.1 % resistors — stock status (EasyEDA/LCSC snapshot, rate-limited)
| Position | Arrangement | Parts | Stock |
|---|---|---|---|
| Rh 110k | 220k ∥ 220k | C326764 ×2 | ✔ 4 800 |
| Rb 124k | 165k ∥ 499k | C95612 (TC0325B1653T5E) + C517413 | ✔ 16 780 / ✔ 460 |
| Rt 4.42k | **4.75k ∥ 63.4k** (replaces 6.2k ∥ 15.4k — 15.4k has no LCSC listing) | C705865 + C326723 | ✔ 4 500 / ✔ 4 440 |
| Rc 3.09k | series pair | 390 Ω has no LCSC listing; 1.18k+1.91k / 1.35k+1.74k stock not yet readable (HTTP 403) | **pending** |
| R40 8.2k | 1.4k + 6.8k (series) | C136956 + C705876 | ✔ / ✔ |

Rt substitution effect [C]: \(4.75k \parallel 63.4k = 4418.9\,\Omega\) (−0.024 %). Cut-off shift ≈ \(0.024\,\% / 3.98\,\%/\text{K} \approx 0.006\) K → worst case 44.31 °C (≤ 45 °C, margin ≈ 0.69 K). Both are fail-safe as a parallel pair (element open → Rt ↑ → earlier cut; element short → Rt = 0 → open-sensor fault).
Per the user's gate, nothing is applied until Rc's pair is confirmed.

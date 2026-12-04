# Rev B5 — Footprint verification report

Working copy: EasyEDA **Dfplayer_Athan_V1_revB**, sheet `cb058f48a0ce438184a6d0da95785d86`. Originals unchanged (`originals_check_after_revB5.json`).
**Classification: library/footprint review against manufacturer drawings. No PCB routed. Not approved for fabrication. Not physically validated.**

Method: each custom footprint was created in EasyEDA from the manufacturer's recommended land pattern, saved to the personal library, then **read back from the EasyEDA server** (`footprint_*_server_copy.json`) and checked by script against the drawing values. Pad mask/paste fields in all four custom footprints: `pasteexpansion = 0`, `solderexpansion = 0.2` EasyEDA units (= 0.051 mm if the field is in the editor's 10-mil canvas unit — to be confirmed on the fabricator's Gerber preview; see §5).

## 1. U2 — TI PCA9306DCUR → `VSSOP-8_TI_DCU0008A` (uuid `89e23815cef24a0ea11caef620b665e8`)
Source: TI SCPS113O (rev. Sept 2023), DCU0008A *Package Outline* (4225266/A 09/2014, p.31), *Example Board Layout* (p.32), *Example Stencil Design* (p.33). Renders: `06_revB3_review/datasheet_renders/ti_p31.png`, `ti_p32.png`, `ti_p33.png`.

Why replaced: LCSC C33196 land = 0.70 × 0.26 mm pads, rows 2.70 mm c-c (toe only 0.10–0.20 mm beyond the lead tip; pad 0.26 vs lead width up to 0.25 mm) — does not meet TI's example layout.

| Check | TI drawing | Custom footprint (read back) | Result |
|---|---|---|---|
| Pad size | 8× 0.85 × 0.30 | 0.850 × 0.300 | PASS |
| Pitch | 6× 0.5 | 0.500 | PASS |
| Row spacing (pad centre to centre) | (3.1) | 3.100 | PASS |
| Pin numbering / orientation | Fig. 5-2 top view: 1–4 down one side, 5–8 up the other | 1–4 at x = −1.55 (y −0.75 → +0.75), 5–8 at x = +1.55 (y +0.75 → −0.75); pin 1 opposite pin 8 | PASS |
| Pin-1 mark | pin-1 index area | silk dot Ø0.24 at (−2.30, −0.75), outside pad 1, clear of copper; assembly-layer index circle | PASS |
| Lead fit | E 3.0–3.2, L 0.20–0.35, lead width 0.17–0.25 | lead foot |x| 1.15–1.60 inside pad |x| 1.125–1.975; 0.30 pad vs 0.25 max lead | PASS |
| Solder mask | NSMD, 0.05 max all around (preferred) | solderexpansion field 0.2 units (≈0.05 mm, see §5) | OPEN (fabricator) |
| Stencil | 0.125 mm stencil, apertures = pads (1:1) | pasteexpansion 0 (1:1) | OPEN (assembler) |

Pin-to-function vs TI Table 5-1 (DCU): 1 GND, 2 VREF1, 3 SCL1, 4 SDA1, 5 SDA2, 6 SCL2, 7 VREF2, 8 EN — identical to symbol pin numbers; connectivity unchanged.

## 2. C17 — Kyocera AVX TAJB226K016RNJ → `CASE-B_3528-21_AVX_REFLOW` (uuid `f53c33d292cf4675bb86433429931148`)
Sources: AVX TAJ datasheet (case B: L 3.50 ± 0.20, W 2.80 +0.20/−0.10, H 1.90 +0.20/−0.10, W1 2.20 ± 0.20, A 0.80 +0.30/−0.20 mm; TAJB226*016 = 22 µF/16 V, DCL 3.5 µA, DF 6 %, ESR 2.3 Ω max @100 kHz) — `datasheets/AVX_TAJ_series.pdf`; Kyocera AVX *Tantalum and Niobium Technical Summary and Application Guidelines*, p.15 reflow pad table, case B: **PSL 4.00, PL 1.40, PS 1.20, PW 2.80 mm** — `datasheets/AVX_TechSumAppGuide.pdf`.

Why replaced: LCSC `CASE-B_3528` = 1.51 × 2.38 mm pads with a **2.22 mm gap** (PSL 5.23) vs AVX PS 1.20 / PSL 4.00 / PW 2.80 — does not match.

| Check | AVX | Read back | Result |
|---|---|---|---|
| PL (pad length) | 1.40 | 1.400 | PASS |
| PW (pad width) | 2.80 | 2.800 | PASS |
| PS (gap) | 1.20 | 1.200 | PASS |
| PSL (overall) | 4.00 | 4.000 | PASS |
| Polarity | anode (+) marked by band | pad 1 = +, double silk band on pad-1 side; symbol pin 1 (+) → +3.3V | PASS |
| Termination landing | terminations |x| 0.95–1.75 | pads |x| 0.60–2.00 | PASS |

## 3. C4, C10, C13 — HONOR RVT0J101M0605 → Nichicon **UWX1C101MCL1GB** (LCSC C111600) → `CAP-SMD_D6.3_NICHICON_CHIP_STD` (uuid `919514bbd4ab4b3d84e5c7f16a7816b2`)
Case-size investigation (C4 discrepancy):
- **Correction of the rev B3 report:** the "HONOR RVT series" sheet cited in rev B3 (`datasheets/Honor_RVT_series.pdf`) is a **Shenmao** RVT sheet, and `datasheets/Ystone_HONOR_RVT.pdf` is a **Yellow Stone** RVT sheet. Neither is HONOR documentation.
- HONOR's own website (`datasheets/honorcap_RVT_product182.html`) lists the 100 µF/6.3 V RVT part as **RVT0J101M0505** (5 × 5.4 mm case code). The RVT series specification download link returned HTTP 404. No HONOR document listing **RVT0J101M0605** was found; only distributor listings (LCSC) state 6.3 × 5.4 mm.
- Result: the exact C4 MPN's case size **cannot be confirmed from manufacturer documentation** → replaced (C4, and C10/C13 which carried the same MPN) by a part whose manufacturer datasheet lists the exact MPN.

Nichicon UWX (CAT.8100L, `datasheets/Nichicon_UWX.pdf`): UWX1C101MCL1GB = 100 µF, 16 V, **φ6.3 × 5.4 mm**, tan δ 0.16 @120 Hz, leakage 16 µA, ripple 86 mA rms (85 °C, 120 Hz), −40…+85 °C, Z(−25)/Z(20) ≤ 2, Z(−40)/Z(20) ≤ 4 (16 V). Dimensions φ6.3: A 2.4, B 6.6, C 6.6, E 2.2 mm.
Land: Nichicon *Surface Mount Type — Recommended Land Size* (CAT.8100N, `datasheets/Nichicon_SMD_reflow_land.pdf`), chip type standard, φ6.3: **X 1.6, Y 3.5, a 1.9 mm**.

| Check | Nichicon | Read back | Result |
|---|---|---|---|
| Y (pad length) | 3.5 | 3.500 | PASS |
| X (pad width) | 1.6 | 1.600 | PASS |
| a (gap) | 1.9 | 1.900 | PASS |
| Polarity | + terminal on chamfered-platform side | pad 1 = +, chamfered silk + "+" mark at pad 1; C4/C13 pin 1 → +3.3V, C10 pin 1 → +5V | PASS |
| Terminal landing | terminals |x| 1.1–3.5 (E 2.2, A 2.4) | pads |x| 0.95–4.45 | PASS |

Note: UWX is rated −40…+85 °C (HONOR RVT was 105 °C). Acceptable for an indoor product; revisit if the enclosure runs hotter.

## 4. F1 — Bourns MF-MSMF200/16X-2 (`F1812_BOURNS_MF-MSMF_STYLE2`, uuid `ca86c685b5ca42958b2b43783e45fbf6`) — unchanged since rev B4
Pad geometry PASS (rev B4 report). Bourns gives no solder-mask or stencil recommendation on p.7.

## 5. Solder mask / paste — manufacturing check (all custom footprints)
**No PCB fabricator or assembler has been selected.** No process limits are assumed. OPEN items for when one is chosen:
- confirm the unit of EasyEDA's `solderexpansion = 0.2` field on the Gerber/fabrication preview (intended ≈ 0.05 mm, matching TI's NSMD recommendation) and the fabricator's minimum mask expansion and minimum solder-mask web (relevant for the 0.20 mm gaps between the 0.5 mm-pitch U2 pads);
- stencil thickness and aperture rules (TI example: 0.125 mm stencil, 1:1);
- the fabricator's minimum pad-to-pad and silk-to-pad clearances.

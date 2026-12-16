# Change log — Rev B4 → Rev B5 (schematic working copy)

Working copy: EasyEDA project **Dfplayer_Athan_V1_revB**, sheet `cb058f48a0ce438184a6d0da95785d86`. Originals untouched.

| # | Ref | Rev B4 | Rev B5 | Reason |
|---|---|---|---|---|
| 1 | U2 | footprint `SSOP-8_L2.0-W2.3-P0.50-LS3.1-BR` (LCSC C33196 land: 0.70 × 0.26 mm, rows 2.70 mm) | custom `VSSOP-8_TI_DCU0008A` (0.85 × 0.30 mm, 0.5 mm pitch, rows 3.10 mm) | LCSC land did not meet TI DCU0008A example layout |
| 2 | C17 | footprint `CASE-B_3528` (LCSC: gap 2.22 mm, PSL 5.23 mm) | custom `CASE-B_3528-21_AVX_REFLOW` (PL 1.40, PW 2.80, PS 1.20, PSL 4.00 mm) | match Kyocera AVX case-B reflow pad table |
| 3 | C4, C10, C13 | HONOR RVT0J101M0605 (C87857), footprint `CAP-SMD_BD6.3-L6.6-W6.6-FD`, value "100uF" | Nichicon UWX1C101MCL1GB (C111600), 100 µF 16 V, φ6.3 × 5.4, custom `CAP-SMD_D6.3_NICHICON_CHIP_STD` (X 1.6, Y 3.5, a 1.9 mm), value "100uF 16V" | exact HONOR MPN/case size not confirmable from manufacturer documentation |
| 4 | docs | rev B3 cited a "HONOR RVT" sheet | corrected: that file is a Shenmao RVT sheet | record correction |

Connectivity: **no pin-to-net change** (`netlist_diff_revB4_to_revB5.txt`). Rule check 11/11 PASS (`ERC_rules_revB5.txt`).
New personal-library footprints (EasyEDA uuids): VSSOP-8_TI_DCU0008A `89e23815cef24a0ea11caef620b665e8`, CASE-B_3528-21_AVX_REFLOW `f53c33d292cf4675bb86433429931148`, CAP-SMD_D6.3_NICHICON_CHIP_STD `919514bbd4ab4b3d84e5c7f16a7816b2`; F1812_BOURNS_MF-MSMF_STYLE2 `ca86c685b5ca42958b2b43783e45fbf6` (rev B4).

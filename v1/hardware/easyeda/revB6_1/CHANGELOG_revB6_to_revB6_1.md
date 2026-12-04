# Change log — Rev B6 (c3d6d27) → Rev B6.1 (corrected review candidate)

Working copy only (EasyEDA `Dfplayer_Athan_V1_revB`, Sheet_1 `cb058f48a0ce438184a6d0da95785d86`, Sheet_2 `cc2394f9f8cb4bc7af1df2ea44080daf`). Rev B6 history kept; original schematic/PCB, `main`, `origin/main`, `v1.11.5` untouched.

## Sheet_2
- Removed: direct wire U3 PG → EN.
- Added U4 TI TPS3840DL30DBVR (LCSC C2862542, footprint SOT-23-5_L3.0-W1.7-P0.95-LS2.8-BR = TI DBV0005A land): VDD +3.3V, GND, MR ← U3 PG, RESET → EN, CT → C23.
- Added C23 1 nF C0G (Samsung CL10C102JB8NNNC, C163508) CT → GND; C24 100 nF X7R (Samsung CL10B104KB8NNNC, C1591) VDD → GND.
- R28 2.7 kΩ → **1.0 kΩ** 1 % (Uni-Royal 0603WAF1001T5E, C21190); C22 100 nF Yageo → **10 nF** X7R Samsung CL10B103KB8NNNC (C1589). Topology EN → R28 → C22 → GND kept (noise filter).
- Notes rewritten (Rev B6.1).

## Sheet_1 (metadata only, no connectivity change)
- C16: Yageo CC0603KRX7R9BB104 (stock 0) → Samsung CL10B104KB8NNNC (C1591); footprint → C0603_SAMSUNG_REFLOW.
- R2, R3 MPN → QR1206J10K0P05Z (EVER OHMS); R11 manufacturer → RESI; ICSP1 MPN → 2.54-2*3P; SPIKER1 MPN → XH-2AW (BOOMELE); Q1 → onsemi BC547BZL1G; C8 → Samsung CL21B104KBCNNNC (C1711).
- B6 notes updated to reference the U4 reset supervisor.

## Net changes (`netlist_diff_revB6_to_revB6_1.txt`)
EN: −U3.7, +U4.1 · new net U3_7 = {U3.7, U4.4} · new net U4_5 = {U4.5, C23.1} · +3.3V: +U4.2, +C24.1 · GND: +U4.3, +C23.2, +C24.2. Auto-name only: Q1_1 → BUZ1_1, Q1_2 → R7_1 (members unchanged).

## Placements
55 → 58 (+U4, C23, C24).

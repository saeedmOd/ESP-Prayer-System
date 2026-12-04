# V1 ESP-12F board — open items (Rev B6 review candidate, 2026-12-04)

Status: **OPEN** · **VERIFIED** (by manufacturer documentation only) · **CALCULATED** · **PROPOSED** · **NOT PERFORMED** (physical).
PCB routing / fabrication / ordering: NOT APPROVED. Original schematic and PCB unchanged (hash-checked).

| # | Item | Status |
|---|---|---|
| 1 | PCA9306 wiring and TI DCU0008A land | VERIFIED |
| 2 | LCD backpack pull-up measurement + I2C sink-current recalculation | NOT PERFORMED |
| 3 | C4/C10/C13 Nichicon UWT1C101MCL1GB (provisional engineering approval) | VERIFIED |
| 4 | Capacitor lifetime at real enclosure temperature (estimates are not manufacturer guarantees) | OPEN |
| 5 | C10 ripple current on DFPlayer 5 V rail (C10 unchanged) | NOT PERFORMED |
| 6 | Panasonic EEE-FK1C101P alternate: Panasonic land-pattern document | OPEN |
| 7 | AMS1117 / C17 | CLOSED — removed in B6 |
| 8 | TPS82130 implemented (U3, Sheet_2) per TI application circuit | VERIFIED (datasheet) / schematic implemented |
| 9 | VOUT tolerance 3.216–3.442 V PWM, ≤ 3.476 V PSM (316 k / 100 k 1 %) | CALCULATED |
| 10 | Cin/Cout Samsung CL31A226KAHNNNE: worst Cout 2 × 15.0 µF ≥ 22 µF; worst Cin 11.6 µF ≥ 10 µF (manufacturer DC-bias data) | VERIFIED data / CALCULATED |
| 11 | MLCC temperature: X5R ≤ 85 °C; enclosure ambient unknown | OPEN |
| 12 | Soft start 1.40–2.06 ms; inrush ≈ 0.4–0.7 A | CALCULATED |
| 13 | C4 is on +3.3 V (buck output bulk), not an input capacitor — differs from approval wording; owner to confirm | OPEN (owner decision) |
| 14 | PG → ESP EN, 5 k pull-up to +3.3 V, R28 2.7 k + C22 100 nF EN–GND; PG sink ≤ 2 mA; EN low ≤ 0.11 V; EN to VIH 0.53–0.85 ms | CALCULATED |
| 15 | R28 moved from PG-series (330 Ω) to C22-series (2.7 kΩ) during implementation to respect TI 2 mA PG spec | PROPOSED (owner review) |
| 16 | EN steps to ≈ 35 % of rail at PG release (above VIL); 10 k pull-up alternative needs duplicate-pull-up removal (separate proposal) | OPEN |
| 17 | Brown-out reset pulse width (≥ 200 µs below 0.6 V) and reset-loop margin (VOUT dip < ≈ 190 mV) | NOT PERFORMED |
| 18 | TPS82130 ripple, PSM, load transient, thermal, EMI near ESP/DFPlayer/audio | NOT PERFORMED |
| 19 | TPS82130 footprint vs TI SIL0008D | VERIFIED |
| 20 | TPS82130 EP paste split (2 × 1.04 × 0.85), thermal vias, 0.15 mm pad-to-EP gap vs fab rules | OPEN |
| 21 | TPS82130 17 V rating is NOT system over-voltage protection; 5 V-ONLY input restriction stays | OPEN (documented limitation) |
| 22 | RN1/RN2 YC164-JR-0710KL implemented; pin mapping element k = pin k ↔ k+4 | VERIFIED (datasheet) / netlist PASS |
| 23 | YC164 custom land per Yageo Fig. 5 / Table 3 | VERIFIED |
| 24 | RN placement/fan-out at the ESP-12F pins | PROPOSED (desk check) — layout NOT PERFORMED |
| 25 | Area saving 70 mm² at 0.25 mm courtyard (50–94 mm² range) | CALCULATED |
| 26 | Duplicate pull-ups kept (R2∥RN1e1, R3∥RN1e2, RN2e2∥RN2e3); optional removal = separate proposal | OPEN (owner decision, later) |
| 27 | R7, R8 MPN Uni-Royal 1206W4F1001T5E; R12–R14 now in arrays | VERIFIED |
| 28 | Yageo CC0603KRX7R9BB104 (C16, C22) LCSC stock 0 at query | OPEN (availability) |
| 29 | C22 DC-bias curve (assumed ≤ −15 % at 3.3 V) | OPEN |
| 30 | U3 symbol pin electrical types undefined (EasyEDA API limitation) | OPEN (cosmetic) |
| 31 | F1 / all custom footprints solder-mask and paste vs fabricator rules (no fabricator selected) | OPEN |
| 32 | DC jack PJ-002AH | VERIFIED |
| 33 | 5 V input not protected against 9–12 V or reverse polarity; protection redesign | OPEN |
| 34 | OLED header pin order vs module | OPEN |
| 35 | Existing PCB still holds the original (mains) design; no B6 PCB exists | OPEN — layout not approved |
| 36 | All bench tests | NOT PERFORMED |
| 37 | NodeMCU field-unit backup (awaiting owner's physical COM7 identification) | NOT PERFORMED |

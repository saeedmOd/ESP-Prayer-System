# V1 ESP-12F board — open items (rev B5a baseline + rev B6 evaluation, 2026-12-04)

Status: **OPEN** · **VERIFIED** (by manufacturer documentation only) · **CALCULATED** · **PROPOSED** · **NOT PERFORMED** (physical).
PCB routing / fabrication / ordering: NOT APPROVED. Schematic unchanged since rev B5a. Original schematic and PCB unchanged.

| # | Item | Status |
|---|---|---|
| 1 | PCA9306 wiring and TI DCU0008A land | VERIFIED |
| 2 | LCD backpack pull-up measurement + I2C sink-current recalculation | NOT PERFORMED |
| 3 | C4/C10/C13 Nichicon UWT1C101MCL1GB (provisional engineering approval) | VERIFIED |
| 4 | Capacitor lifetime at real enclosure temperature (estimates are not manufacturer guarantees) | OPEN |
| 5 | C10 ripple current on DFPlayer 5 V rail | NOT PERFORMED |
| 6 | Panasonic EEE-FK1C101P alternate: Panasonic land-pattern document | OPEN |
| 7 | C17 AVX case-B land | VERIFIED |
| 8 | AMS1117 (present design) stability, load-step, thermal tests | NOT PERFORMED |
| 9 | TPS82130 datasheet requirements (pin-out, VFB, C_IN/C_OUT rules, SS, PG, EN, EP) | VERIFIED |
| 10 | TPS82130 divider 316 k / 100 k (3.328 V), C_SS 3.3 nF, tolerance and inrush | CALCULATED |
| 11 | TPS82130 MLCC DC-bias curves (manufacturer data) | OPEN |
| 12 | Keep/remove C17, C4 on buck output; keep C13 | PROPOSED (owner decision) |
| 13 | PG → ESP EN sequencing + 100 nF on EN (Espressif RC recommendation) | PROPOSED |
| 14 | TPS82130 footprint `USIP-8_TI_SIL0008D_TPS82130` vs TI drawing | VERIFIED |
| 15 | TPS82130 EP paste split (2 × 1.04 × 0.85), thermal vias, 0.15 mm pad-to-EP gap vs fab rules | OPEN |
| 16 | TPS82130 ripple, PSM behaviour, load transient, thermal, EMI near ESP/DFPlayer/audio | NOT PERFORMED |
| 17 | Regulator schematic change | PROPOSED — awaiting approval |
| 18 | TPS82130 17 V rating is NOT system over-voltage protection; 5 V-ONLY input restriction stays | OPEN (documented limitation) |
| 19 | Resistor arrays RN1/RN2 (YC164-JR-0710KL) | PROPOSED |
| 20 | YC164 custom land per Yageo (LCSC land outer pads out of tolerance) | PROPOSED |
| 21 | Duplicate pull-ups (R2∥R6, R3∥R19, R14∥R17) — optional removal changes values | PROPOSED (owner decision) |
| 22 | Missing MPNs: R7, R8, R12, R13, R14 | OPEN |
| 23 | F1 / custom footprints solder-mask and paste vs fabricator rules (no fabricator selected) | OPEN |
| 24 | DC jack PJ-002AH | VERIFIED |
| 25 | 5 V input not protected against 9–12 V or reverse polarity; protection redesign | OPEN |
| 26 | OLED header pin order vs module | OPEN |
| 27 | All bench tests | NOT PERFORMED |
| 28 | NodeMCU field-unit backup (awaiting owner's physical COM7 identification) | NOT PERFORMED |

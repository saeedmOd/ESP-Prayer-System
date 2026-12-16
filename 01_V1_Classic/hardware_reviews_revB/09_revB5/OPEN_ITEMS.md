# V1 ESP-12F board — open items after rev B5 (2026-12-04)

Status values: **OPEN** = engineering/manufacturing action outstanding · **VERIFIED BY DATASHEET** = checked against manufacturer documentation only (no physical evidence) · **NOT PERFORMED** = physical test/measurement not yet executed.
PCB routing and fabrication: **NOT APPROVED**. Original schematic and PCB: unchanged (hash-checked).

| # | Item | Status |
|---|---|---|
| 1 | PCA9306 schematic wiring (VREF1, VREF2/EN + 200 kΩ, 100 pF, pull-ups both sides, pinout) vs TI SCPS113O | VERIFIED BY DATASHEET |
| 2 | PCA9306 land pattern = TI DCU0008A (custom footprint, read back and checked) | VERIFIED BY DATASHEET |
| 3 | Measure LCD backpack pull-ups and recalculate I2C sink current (formula in REVB5_ENGINEERING_REVIEW §1) | NOT PERFORMED |
| 4 | C4/C10/C13 exact part and case size (Nichicon UWX1C101MCL1GB, φ6.3 × 5.4) + Nichicon land | VERIFIED BY DATASHEET |
| 5 | C17 exact part (AVX TAJB226K016RNJ) + AVX case-B reflow land | VERIFIED BY DATASHEET |
| 6 | AMS1117 output-capacitor requirement (22 µF solid tantalum) | VERIFIED BY DATASHEET |
| 7 | AMS1117 loop stability with the parallel electrolytics/ceramic; second-source SK device | OPEN |
| 8 | AMS1117 load-step test on hardware | NOT PERFORMED |
| 9 | AMS1117 thermal: copper area ≥ 225 mm² on tab + back copper at layout | OPEN |
| 10 | AMS1117 thermal measurement on hardware | NOT PERFORMED |
| 11 | AMS1117 dropout margin with a 4.75 V adapter (≈1.33 V headroom vs 1.3–1.35 V dropout) — adapter spec or regulator change | OPEN |
| 12 | F1 Bourns Style-2 land geometry | VERIFIED BY DATASHEET |
| 13 | Solder-mask / paste review of custom footprints (F1, U2, C17, C4/C10/C13) against fabricator rules — no fabricator selected | OPEN |
| 14 | DC jack Same Sky PJ-002AH 5 A rating, pinout, footprint | VERIFIED BY DATASHEET |
| 15 | 5 V input: NOT guaranteed to protect against 9–12 V adapters or reverse polarity | OPEN (documented limitation) |
| 16 | Over-voltage / reverse-polarity protection for a later revision | OPEN |
| 17 | OLED header pin order must match the chosen OLED module | OPEN |
| 18 | All bench tests (power-up, rails, I2C, UART, audio) | NOT PERFORMED |

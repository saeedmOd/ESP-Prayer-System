# V1 ESP-12F board — open items after rev B5a (2026-12-04)

Status values: **OPEN** = action outstanding · **VERIFIED BY DATASHEET** = checked against manufacturer documentation only · **NOT PERFORMED** = physical test/measurement not executed.
PCB routing / fabrication / ordering: **NOT APPROVED**. Regulator change: **NOT APPROVED (proposal only)**. Original schematic and PCB unchanged (hash-checked).

| # | Item | Status |
|---|---|---|
| 1 | PCA9306 wiring vs TI SCPS113O | VERIFIED BY DATASHEET |
| 2 | PCA9306 land = TI DCU0008A (custom footprint) | VERIFIED BY DATASHEET |
| 3 | LCD backpack pull-up measurement + I2C sink-current recalculation | NOT PERFORMED |
| 4 | C4/C10/C13 = Nichicon UWT1C101MCL1GB: active status, datasheet, dimensions, Nichicon land | VERIFIED BY DATASHEET |
| 5 | C4/C10/C13 lifetime at real enclosure temperature (1000 h @105 °C part) | OPEN |
| 6 | C10 ripple current on the DFPlayer 5 V rail | NOT PERFORMED |
| 7 | Panasonic EEE-FK1C101P alternate: land-pattern document (download blocked) | OPEN |
| 8 | C17 AVX TAJB226K016RNJ land = AVX case-B reflow pads | VERIFIED BY DATASHEET |
| 9 | Regulator stability with actual capacitor network (AMS1117 or replacement) | OPEN |
| 10 | AMS1117 load-step test | NOT PERFORMED |
| 11 | AMS1117 thermal measurement | NOT PERFORMED |
| 12 | AMS1117 dropout margin with low adapter voltage | OPEN — owner decision: plan buck replacement |
| 13 | Buck regulator selection (recommendation TI TPS82130SILR; alternate TPS62162DSGR) | OPEN — awaiting approval |
| 14 | Buck: µSiL footprint, FB divider, C_out network, PSM noise, antenna keep-out | OPEN (after approval) |
| 15 | Buck load-transient, ripple, thermal, EMI on hardware | NOT PERFORMED |
| 16 | F1 Bourns Style-2 land geometry | VERIFIED BY DATASHEET |
| 17 | Solder-mask / paste review of custom footprints vs fabricator rules (no fabricator selected) | OPEN |
| 18 | DC jack Same Sky PJ-002AH 5 A | VERIFIED BY DATASHEET |
| 19 | 5 V input NOT guaranteed to protect against 9–12 V adapters or reverse polarity | OPEN (documented limitation) |
| 20 | Over-voltage / reverse-polarity protection for a later revision | OPEN |
| 21 | OLED header pin order vs chosen module | OPEN |
| 22 | All bench tests (power-up, rails, I2C, UART, audio) | NOT PERFORMED |
| 23 | NodeMCU field-unit backup (awaiting owner's physical COM7 identification) | NOT PERFORMED |

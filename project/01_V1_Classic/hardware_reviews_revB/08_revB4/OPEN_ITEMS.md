# V1 ESP-12F board — open items after rev B4 (accepted as schematic/component-review milestone, 2026-12-04)

PCB routing and fabrication: **NOT APPROVED**. Bench tests: **NOT PERFORMED**.
Original schematic `Dfplayer_Athan_AC/Sheet_1` and PCB `PCB_Dfplayer_Athan copy`: preserved unchanged (hash-checked).

| # | Item | Status |
|---|---|---|
| 1 | PCA9306 (U2) final land pattern per TI DCU0008A recommended layout (8 x 0.85 x 0.30 mm, 0.5 mm pitch, rows 3.10 mm c-c) | OPEN |
| 2 | Measure the pull-up resistors fitted on the actual LCD1602 PCF8574 backpack; recheck I2C sink current with R24/R25 | OPEN |
| 3 | AMS1117 / C4 / C17: component data (C4 case-size discrepancy in HONOR RVT table), C17 land pattern, footprint dimensions | OPEN |
| 4 | AMS1117 thermal check and load-step stability test on hardware | OPEN - NOT PERFORMED |
| 5 | F1 custom footprint (F1812_BOURNS_MF-MSMF_STYLE2): solder-mask / paste review against the selected PCB fabricator's process | OPEN |
| 6 | 5 V input limitation: present circuit is NOT guaranteed to protect against 9-12 V adapters or reverse polarity; external certified isolated 5 V centre-positive adapter only | DOCUMENTED LIMITATION |
| 7 | Over-voltage / reverse-polarity protection (eFuse/OVP) for a later revision | DESIGN DECISION PENDING |

Closed in rev B4: DC jack rating (Same Sky/CUI PJ-002AH, 5.0 A / 24 Vdc per manufacturer datasheet); F1 dedicated Bourns Style-2 footprint (pad geometry verified).

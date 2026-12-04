# BOM delta rev B -> rev B2 (schematic level)

**New symbols are hand-drawn with package names only; no manufacturer/LCSC fields are attached. Changed resistors still carry the
manufacturer/LCSC part fields of their OLD values. All of this must be corrected before any BOM or PCB work.**

| Ref | Change | Value | Package (to bind to a verified library footprint) | Candidate MPN | Notes |
|---|---|---|---|---|---|
| F1 | added | PTC 2.0 A hold / 3.5 A trip / 16 V | 1812 | Bourns MF-MSMF200/16X | input fuse |
| D1 | added | TVS 5.0 V standoff | SMB (DO-214AA) | Littelfuse SMBJ5.0A (LCSC C83333 — verify) | unidirectional, K to +5V |
| U2 | added | I²C level translator | VSSOP-8 (DCU) | TI PCA9306DCUR | |
| R21 | added | 200 kΩ | 0603 | generic 1 % | VREF2/EN pull-up |
| C14 | added | 100 pF C0G | 0603 | generic | VREF2 filter |
| R22, R23 | added | 4.7 kΩ | 0603 | generic 1 % | 3.3 V-side pull-ups |
| R24, R25 | added | 10 kΩ | 0603 | generic 1 % | 5 V-side pull-ups |
| C16 | added | 100 nF X7R ≥ 16 V | 0603 | generic | at ESP-12F pin 8 |
| R9 | value | 47 kΩ -> **22 kΩ 1 %** | R1206 (unchanged) | MPN field still AECR1206F47K0K9 -> replace with a 22 kΩ 1 % part | A0 divider |
| R16 | value | 10 kΩ -> **1 kΩ** | R1206 | MPN field still QR1206J10KP05 -> replace | DFPlayer RX |
| R1 | value | 10 kΩ -> **1 kΩ** | R1206 | MPN field still QR1206J10KP05 -> replace | DFPlayer TX |
| 1V, R4 | removed | yellow LED + 100 Ω | 0805 / R1206 | — | duplicate 5 V indicator, over-driven |
| 5V_TO_3.1V | connection | TAB pad 4 -> +3.3V | SOT-223 (unchanged, verified) | AMS1117-3.3 C165482 | |
| OLED_I2C | connection | pin 1 -> +3.3V, pin 3 -> GPIO5 | — | — | |
| LCD1 | connection | SDA/SCL -> SDA_5V/SCL_5V | — | — | |

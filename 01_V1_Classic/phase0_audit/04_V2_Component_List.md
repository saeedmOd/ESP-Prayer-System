# 04 — V2 Proposed Component List (preliminary)

Status column: **[DS]** key facts confirmed from the cited datasheet; **[UNVERIFIED]** part chosen but datasheet facts or the LCSC number still need confirmation in Phase 2. LCSC numbers come from web listings and must be re-checked (stock, package, basic/extended) before ordering.

| # | Function | Manufacturer part number | Package | Key facts used | Electrical compatibility check | Datasheet | LCSC (verify) | Status |
|---|---|---|---|---|---|---|---|---|
| 1 | MCU + Wi-Fi module | Espressif **ESP32-S3-WROOM-1-N16R8** | SMD module, PCB antenna | 3.0–3.6 V, supply ≥ 500 mA; 16 MB flash, 8 MB octal PSRAM; IO35–37 used by PSRAM; straps IO0/IO3/IO45/IO46; USB on IO19/20; IO47/48 at 3.3 V on this variant | 3.3 V rail from 2 A buck (item 11) ✔; ≥ 500 mA ✔ | https://documentation.espressif.com/esp32-s3-wroom-1_wroom-1u_datasheet_en.pdf · HW guidelines https://documentation.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32s3/schematic-checklist.html | C2913202 | [DS] |
| 2 | I²S class-D amplifier | Analog Devices **MAX98357AETE+T** | TQFN-16 3×3 mm | VDD 2.5–5.5 V; 3.2 W/4 Ω, 1.8 W/8 Ω @5 V 10 % THD; I²S/TDM 8–96 kHz, no MCLK; SD_MODE: <0.16 V shutdown, >1.4 V left; GAIN pin 3/6/9/12/15 dB; 2.8 A current limit; bypass 0.1 µF + 10 µF | VDD from 5 V rail ✔. SD_MODE driven by 3.3 V GPIO → >1.4 V = left channel ✔. Digital input V_IH at 3.3 V logic [UNVERIFIED — check EC table] | https://www.analog.com/media/en/technical-documentation/data-sheets/MAX98357A-MAX98357B.pdf | C406085 (web listing) | [DS] / LCSC [UNVERIFIED] |
| 3 | Speaker | 4 Ω or 8 Ω, ≥ 3 W, full-range | — | depends on loudness target | 8 Ω halves amp current | — | — | Decision 08 D9 |
| 4 | RTC | Analog Devices **DS3231SN#** | SO-16 W (300 mil) | VCC 2.3–5.5 V, VBAT 2.3–5.5 V; I²C 400 kHz, addr 0x68; ±2 ppm 0–40 °C / ±3.5 ppm −40…85 °C; INT/SQW and 32K open-drain; 0.1–1 µF VCC bypass; no reverse-charge parts needed for primary cell | 3.3 V ✔, pull-ups 4.7 kΩ to 3.3 V on SQW ✔ | https://www.analog.com/media/en/technical-documentation/data-sheets/ds3231.pdf | C316900 (web listing) | [DS] / LCSC [UNVERIFIED] |
| 4a | RTC alternative | **DS3231MZ+** (MEMS, ±5 ppm) | SO-8 | smaller, no crystal | same interface | https://www.analog.com/media/en/technical-documentation/data-sheets/ds3231m.pdf | — | [DS] |
| 5 | Backup cell holder | Keystone **3034** (CR2032, SMD) | SMD | — | polarised holder | Keystone datasheet | C477380 (web listing) | [UNVERIFIED] |
| 6 | Backup cell | CR2032 primary lithium (no charging) | coin | 3 V nominal, within VBAT 2.3–5.5 V | ✔ | — | — | [DS] (range) |
| 7 | I/O expander | TI **PCF8574DWR** | SOIC-16 | 2.5–6 V; **100 kHz max**; addr 0x20–0x27 (PCF8574A: 0x38–0x3F); quasi-bidirectional (weak high, strong low); INT open-drain | 3.3 V ✔; use outputs active-low (sink LEDs); set bus to 100 kHz | https://www.ti.com/lit/ds/symlink/pcf8574.pdf | C2652271 (web listing) | [DS] / LCSC [UNVERIFIED] |
| 8 | microSD socket | Hirose **DM3AT-SF-PEJM5** (push-push, card detect) | SMD | card-detect switch | 3.3 V card supply ✔ | https://www.hirose.com/en/product/p/CL0609-0031-0-00 | C114218 (JLCPCB page) | [DS] (catalogue) |
| 9 | USB-C receptacle | Korean Hroparts **TYPE-C-31-M-12** (alt. GCT **USB4105-GF-A**) | 16-pin SMD + THT shell | USB 2.0 data + VBUS/CC | contact current rating for 3 A [UNVERIFIED] | GCT: https://gct.co/connector/usb4105 | C165948 (web listing) | [UNVERIFIED] |
| 10 | CC termination | 2 × **5.1 kΩ 1 %** (Rd) on CC1, CC2 | 0603 | Type-C sink | ✔ | USB Type-C spec R2.x | basic part | [DS] |
| 11 | 3.3 V regulator (primary) | Diodes **AP63203WU-7** | TSOT-26 | Vin 3.8–32 V, fixed 3.3 V, 2 A, 1.1 MHz, L = 3.9 µH, Cout 2 × 22 µF | 5 V in ✔ (wide margin to OV transients); 2 A ≥ 4× the 3.3 V peak budget ✔ | https://www.diodes.com/assets/Datasheets/AP63200-AP63201-AP63203-AP63205.pdf | [UNVERIFIED] | [DS] |
| 11a | 3.3 V regulator (alt.) | TI **TLV62569DBVR** | SOT-23-5 | Vin 2.5–**5.5 V**, 2 A, FB 0.6 V adjustable, L 1–2.2 µH | ✔ but only 0.25 V above USB 5.25 V max — needs OVP in front | https://www.ti.com/lit/ds/symlink/tlv62569.pdf | — | [DS] |
| 12 | USB data ESD | ST **USBLC6-2SC6** | SOT-23-6 | low capacitance (~3.5 pF) for USB 2.0 | ✔ | https://www.st.com/resource/en/datasheet/usblc6-2.pdf | C2827654 (web listing) | [DS] (summary) |
| 13 | VBUS protection | TI **TPS2595xx** eFuse (variant with 5.7 V OV clamp) + 5 V TVS (e.g. SMF5.0A) | WSON-10 / SOD-123F | 2.7–18 V, 4 A, adjustable current limit, fast OVP | set I_LIM ≈ 2.5 A [CALC from 07] | https://www.ti.com/lit/ds/symlink/tps2595.pdf | — | eFuse [DS], exact variant & TVS [UNVERIFIED] |
| 14 | Rotary encoder | Bourns **PEC11R-4015F-S0024** (same as V1) | THT | mechanical contacts + push switch | 10 kΩ pull-ups to 3.3 V + 10 nF RC | Bourns PEC11R datasheet | C143789 (from V1 BOM) | [UNVERIFIED] rating check |
| 15 | Tactile keys | 6×6 mm THT (same as V1, ReliaPro 6*6*9) | THT | — | via PCF8574 inputs | — | C70910 (from V1 BOM) | [UNVERIFIED] |
| 16 | I²C level shifter (only if a 5 V display module is supported) | TI **PCA9306** | VSSOP-8 | bidirectional I²C translation | 3.3 V ↔ 5 V | ti.com PCA9306 | — | [UNVERIFIED] |
| 17 | Display connectors | JST-SH 4-pin (I²C, Qwiic-style) + 2.54 mm 1×8 SPI header | — | modular display interface | 3.3 V logic | — | — | Decision 08 D11 |
| 18 | Debug/UART | 2.54 mm 1×4 (GND, TX IO43, RX IO44, 3V3) or test pads | — | — | — | — | — | — |

**Not in V2:** DFPlayer Mini, AC-mains module, AMS1117 (excess dissipation, see 07).
**Bulk capacitance (5 V, near MAX98357A):** 220–470 µF low-ESR electrolytic/polymer + 10 µF + 0.1 µF — value to be confirmed by measurement of supply droop during bass transients [CALC/UNVERIFIED].

# 08 — Unresolved Engineering Decisions

| ID | Area | Decision needed | Options | Recommendation | Blocks |
|---|---|---|---|---|---|
| D1 | V1 PCB | Pin map strategy | (a) keep firmware pins (GPIO0 buzzer, GPIO15 DT) on PCB; (b) boot-safe pins (current edited schematic) + `BOARD_PCB_V1` firmware profile | (b) | Phase 1 firmware |
| D2 | V1 PCB | Where to fix DFPlayer RX/TX | schematic swap vs firmware profile swap | schematic (keeps one firmware mapping for both variants) | V1 PCB layout |
| D3 | V1 | STOP button pin | GPIO0/FLASH (PCB) · GPIO16 (NodeMCU) · PCF8574 | GPIO0 on PCB, GPIO16 on NodeMCU | Phase 1 |
| D4 | V1 PCB | 12 V DC jack | remove · add 12→5 V converter | remove (board is mains-powered) | V1 PCB |
| D5 | V1 | Use of A0 | DFPlayer BUSY · external ADC on ICSP pin 5 | BUSY (replaces 15 s heuristic) | Phase 1 |
| D6 | V1 | RTC form | DS3231 module on I²C header · on-board DS3231 | module header for field units, on-board for new PCB | Phase 1 |
| D7 | V1 | 5 V I²C pull-ups from LCD backpack | remove resistors · level shifter · power backpack at 3.3 V (check LCD contrast) | measure first, then decide | Phase 1 |
| D8 | V1 PCB | Fabricate the mains V1 PCB at all? | finish with safety review · drop and keep NodeMCU field build | owner decision; if kept, needs creepage/clearance review | V1 PCB |
| D9 | V2 audio | Speaker impedance / loudness | 4 Ω (3.2 W, ~0.75 A) · 8 Ω (1.8 W, ~0.4 A) | decide from room size; 8 Ω eases power | V2 power, enclosure |
| D10 | V2 power | Input connector | USB-C only (5 V/3 A adapter, CC-based volume cap) · USB-C data + barrel jack power | USB-C only for rev A | V2 schematic |
| D11 | V2 display | Which display(s) first | LCD 16×2 I²C (5 V module) · SSD1306 OLED I²C · SPI TFT (ST7789) | OLED I²C + SPI TFT header; 5 V LCD only with PCA9306 | GPIO map, BOM |
| D12 | V2 audio | Audio file standard | sample rate, mono/stereo, bitrate, naming, manifest | mono 44.1/22.05 kHz, 64–128 kbit/s, manifest with SHA-256 | firmware, content |
| D13 | V2 OTA | Security level | password + HTTPS + SHA-256 · signed images + secure boot v2 · + flash encryption | rev A: rollback + signed images; secure boot/flash encryption only for production (irreversible eFuses) | Phase 3/6 |
| D14 | V2 firmware | MP3 decoder & licence | Helix (RPSL/RCSL) · ESP-ADF decoder (Espressif licence) · other | legal review if product is sold | Phase 3 |
| D15 | V2 firmware | Framework | Arduino-ESP32 3.x (IDF 5 based) · native ESP-IDF 5.x (+ESP-ADF) | Arduino-ESP32 3.x via PlatformIO for code sharing with V1; FreeRTOS tasks for audio | Phase 3 |
| D16 | Both | Prayer-time authority & validation | which official table/city is the reference; high-latitude rule implementation | define reference (e.g. official UAE table for Al Ain) and tolerance (±1 min) | test plan |
| D17 | Both | Catch-up policy after power restore | play late Athan within N min · skip · notify only | skip if > 2 min late, log event | scheduler |
| D18 | Repo | Structure | monorepo `/v1 /v2 /common` · separate V2 repo | monorepo with `common/` (prayer engine, scheduler, settings schema, web assets) | Phase 1 start |
| D19 | Product | Regulatory | ESP32-S3 module is pre-certified, end product EMC/radio/safety still required if sold | decide target markets before Phase 6 | Phase 6 |

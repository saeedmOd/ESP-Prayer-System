# 02 — V1 Hardware-to-Firmware GPIO Verification

Sources: firmware [CODE] `include/hardware.h`, `src/dfplayer.cpp:23-24`, `src/display.cpp:15`; repo docs `pcb/netlist.csv`, `diagrams/connection-map.md`; EasyEDA [NET] original netlist (before session edits), current schematic netlist (after edits), and the PCB snapshot (still on the original netlist).
ESP-12F pin numbers follow the EasyEDA/LCSC symbol (C82891) pin names: 1 RST, 2 ADC, 3 EN, 4 IO16, 5 IO14, 6 IO12, 7 IO13, 8 VCC, 9 GND, 10 IO15, 11 IO2, 12 IO0, 13 IO4, 14 IO5, 15 RXD0, 16 TXD0. **Cross-check against the Ai-Thinker ESP-12F specification drawing before layout** [UNVERIFIED — one web summary returned a different numbering].

Boot strapping (ESP8266) [DS: esptool boot-mode docs https://docs.espressif.com/projects/esptool/en/latest/esp8266/advanced-topics/boot-mode-selection.html]: flash boot requires GPIO15 = LOW, GPIO0 = HIGH, GPIO2 = HIGH.

| # | Function | Firmware (V1-NodeMCU target) | Repo wiring docs | V1-PCB **original** netlist | V1-PCB schematic **after session edits** | Status |
|---|---|---|---|---|---|---|
| 1 | LCD SDA | GPIO4 / D2 (`Wire.begin(4,5)`) | D2 | GPIO4 → LCD1.3, OLED.2 | unchanged | ✅ match |
| 2 | LCD SCL | GPIO5 / D1 | D1 | GPIO5 → LCD1.4 | unchanged | ✅ LCD match · ❌ OLED header SCL is on **TXD0/GPIO1** (net `TX`), not GPIO5 |
| 3 | DFPlayer link: ESP **receives** | GPIO12 / D6 (`DFPLAYER_RX_PIN = D6`) ← DFPlayer TX | D6 ← DFP TX | GPIO12 → R16 → **DFPlayer RX** | unchanged | ❌ **swapped on PCB** |
| 4 | DFPlayer link: ESP **transmits** | GPIO14 / D5 (`DFPLAYER_TX_PIN = D5`) → DFPlayer RX (via 1 kΩ) | D5 → 1 kΩ → DFP RX | GPIO14 → R1 → **DFPlayer TX** | unchanged | ❌ **swapped on PCB** |
| 5 | Encoder CLK (A) | GPIO13 / D7, `INPUT_PULLUP` | D7 | GPIO13 + R12 (100 Ω) pull-up | R12 = 10 kΩ | ✅ |
| 6 | Encoder DT (B) | GPIO15 / D8, `INPUT_PULLUP` | D8 | GPIO15 + R13 (100 Ω) **pull-up** + R18 10 kΩ pull-down → ≈ 3.27 V at boot [CALC] | moved to **GPIO16**, R13 = 10 kΩ; GPIO15 keeps R18 pull-down only | ❌ original PCB violates GPIO15 strap · ⚠ edited PCB needs firmware change (`ROTARY_DT_PIN = D0`, `INPUT` not `INPUT_PULLUP`) |
| 7 | Encoder SW | GPIO2 / D4, `INPUT_PULLUP` | D4 | ESP pin 11 (GPIO2) **tied to GND** (label on SW1 pin 2, which is wired to C/GND); SW1 pin 1 only to R14 | GPIO2 → SW1 pin 1 + R14 10 kΩ + R17 10 kΩ pull-ups | ❌ original PCB cannot boot · ✅ edited PCB matches firmware |
| 8 | Buzzer drive | GPIO0 / D3 (`tone()`) | D3 | GPIO0 (FLASH) → R7 100 Ω → Q1 base; **Q1 collector to GND, emitter to buzzer** (reversed) | GPIO15 → R7 1 kΩ → Q1 base; Q1 E→GND, C→buzzer | ❌ original: GPIO0 held low through base (boot risk) and transistor reversed · ⚠ edited PCB needs `BUZZER_PIN = D8` |
| 9 | STOP button | `STOP_BTN_PIN D2` — **disabled** (conflicts with SDA) | netlist.csv: D0/GPIO16 · connection-map: D2 | none (FLASH key on GPIO0 only) | none | ❌ docs contradict each other; no working stop input |
| 10 | FLASH key | not used | – | GPIO0 + R15 10 kΩ pull-up + FLASH1 to GND | unchanged | ✅ usable as runtime STOP once buzzer leaves GPIO0 |
| 11 | RESET | – | – | RST + R2, R6 pull-ups + buttons "2", RESET1 | unchanged | ✅ (two reset buttons) |
| 12 | EN (CH_PD) | – | – | EN + R3, R19 pull-ups + button "27" to GND; **net named `GPIO3`** | unchanged | ⚠ misleading net name; button disables the chip while pressed |
| 13 | BUTTON2 header (silk: Test Athan / Reset WiFi / Mute / Spare) | – | – | pin1 = RESET, pin2 = EN, pins 3–4 NC, pin5 = GND | unchanged | ❌ labels do not match wiring; no GPIO connected |
| 14 | A0 / TOUT | not used | – | ADC ← R11 100 kΩ ← ICSP pin 5 (`ADC_EX`), R9 47 kΩ to GND | unchanged | ⚠ divider gives 1.055 V at 3.3 V input [CALC] > 1.0 V range |
| 15 | GPIO16 | not used | netlist.csv says STOP_BTN; connection-map says "Not used" | NC | encoder DT | ⚠ |
| 16 | UART0 TX/RX | Serial debug 115200 | TX/RX | ICSP1.1 / ICSP1.3; TX also to OLED SCL | unchanged | ⚠ OLED on TX corrupts debug/programming |
| 17 | GPIO10 | – | – | ESP pin 20 has a lone net label `GPI10` | unchanged | ⚠ flash pin on ESP-12F; leave unconnected |
| 18 | DFPlayer VCC | – | +5V | **through C10 in series** (no DC path) | +5V direct, C10 to GND | ❌ original · ✅ edited |
| 19 | DFPlayer DAC → amp connector CN1 | – | – | CN1.2/CN1.3 on one-pin nets `DAC_R_H`/`DAC_L_H` | DAC_R / DAC_L | ❌ original · ✅ edited |
| 20 | DFPlayer BUSY | not wired (firmware estimates 15 s) | – | NC | NC | ⚠ see 03 §B5 |

## Summary
- **V1-NodeMCU (field) vs firmware:** consistent except the STOP button (disabled) and documentation contradictions. Boot reliability of GPIO15 (encoder module pull-up vs board pull-down) and GPIO0 (buzzer base path) is **not guaranteed by design** and must be verified on the actual unit [UNVERIFIED].
- **V1-PCB original vs firmware:** 7 mismatches (rows 3, 4, 6, 7, 8, 18, 19) — the original PCB would not boot (row 7) and the DFPlayer would not communicate (rows 3–4) or power up (row 18).
- **V1-PCB after edits vs firmware:** boot-safe, but pins differ (rows 6, 8) and DFPlayer UART is still swapped (rows 3–4). Recommended resolution: a compile-time hardware profile (see 03 §A1).

# ESP-12F pin-to-net map — schematic rev B3 (from exported netlist revB3.net)

Schematic review only. Firmware profile: `env:esp12f_pcb_v1` (board_profile.h). Pins 17–22 (flash) are no-connect.

| Pad | Function | Net | Other members of the net |
|---|---|---|---|
| 1 | RST | RESET | 2-1, 2-2, BUTTON2-1, R2-1, R6-1, RESET1-1 |
| 2 | ADC (TOUT) | ADC | R11-2, R9-2 |
| 3 | EN (CH_PD) | EN | 27-1, 27-2, BUTTON2-2, R19-2, R3-2 |
| 4 | GPIO16 | GPIO16 | R13-1, SW1-B |
| 5 | GPIO14 | GPIO14 | R16-1 |
| 6 | GPIO12 | GPIO12 | R1-1 |
| 7 | GPIO13 | GPIO13 | R12-1, SW1-A |
| 8 | VCC | +3.3V | 21 pins (power net) |
| 9 | GND | GND | 35 pins (power net) |
| 10 | GPIO15 | GPIO15 | R18-1, R7-2 |
| 11 | GPIO2 | GPIO2 | R14-1, R17-1, SW1-1 |
| 12 | GPIO0 | FLASH | FLASH1-1, R15-1 |
| 13 | GPIO4 | GPIO4 | OLED_I2C-2, R22-2, U2-4 |
| 14 | GPIO5 | GPIO5 | OLED_I2C-3, R23-2, U2-3 |
| 15 | GPIO3 RXD0 | RX | ICSP1-3 |
| 16 | GPIO1 TXD0 | TX | ICSP1-1 |

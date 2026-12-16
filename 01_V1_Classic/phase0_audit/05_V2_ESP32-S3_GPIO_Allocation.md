# 05 — Preliminary ESP32-S3-WROOM-1-N16R8 GPIO Allocation

Constraints [DS module datasheet + HW guidelines, research/esp32s3.md, s3_io47.md]:
- IO35, IO36, IO37 → octal PSRAM (not available). IO26–IO34 not usable (flash/PSRAM, not all exposed).
- Strapping: IO0 (boot mode, high = SPI boot), IO46 (boot/ROM log, default low), IO45 (VDD_SPI select, default low — must not be pulled high), IO3 (JTAG source select, floating). **Not used for signals**, except IO0 for the BOOT key.
- IO19/IO20 = USB D−/D+ (native USB-Serial-JTAG → flashing + JTAG debug over USB-C), therefore IO39–42 can be used as normal GPIO.
- IO47/IO48 are 3.3 V on N16R8 (1.8 V only on R16V variants).
- ADC1 = IO1–IO10 (ADC2 unusable while Wi-Fi is active on ESP32-family parts — keep analog signals on ADC1).

| GPIO | Net | Dir | Peripheral | External parts / notes |
|---|---|---|---|---|
| EN | EN / RESET key | in | — | 10 kΩ pull-up + 1 µF to GND (RC per Espressif checklist) + RESET key |
| IO0 | BOOT key | in | strap | 10 kΩ pull-up, key to GND; can be read as a user key after boot |
| IO1 | VBUS_SENSE | analog | ADC1_CH0 | divider 100 k/100 k from protected 5 V → 2.5 V max [CALC] |
| IO2 | CC1_SENSE | analog | ADC1_CH1 | direct to CC1 (5.1 kΩ Rd); high-impedance read |
| IO3 | — | — | strap | leave unconnected |
| IO4 | CC2_SENSE | analog | ADC1_CH3 | direct to CC2 |
| IO5 | I2S_BCLK | out | I2S0 | → MAX98357A BCLK, 33 Ω series (optional) |
| IO6 | I2S_LRCLK | out | I2S0 | → MAX98357A LRCLK |
| IO7 | I2S_DOUT | out | I2S0 | → MAX98357A DIN |
| IO8 | I2C_SDA | od | I2C0 | 4.7 kΩ to 3V3; bus 100 kHz (PCF8574 limit) |
| IO9 | SD_D2 | io | SDMMC | 10 kΩ pull-up |
| IO10 | SD_D3 | io | SDMMC | 10 kΩ pull-up |
| IO11 | SD_CMD | io | SDMMC | 10 kΩ pull-up |
| IO12 | SD_CLK | out | SDMMC | 0–33 Ω series footprint |
| IO13 | SD_D0 | io | SDMMC | 10 kΩ pull-up |
| IO14 | SD_D1 | io | SDMMC | 10 kΩ pull-up |
| IO15 | AMP_SD_MODE | out | GPIO | low = amp shutdown (MAX98357A internal 100 kΩ pull-down keeps amp off during boot), high = left channel |
| IO16 | EXP_INT | in | GPIO | PCF8574 INT (open-drain), 10 kΩ pull-up |
| IO17 | I2C_SCL | od | I2C0 | 4.7 kΩ to 3V3 |
| IO18 | DISP_BL | out | LEDC PWM | backlight via N-MOSFET (display dependent) |
| IO19 | USB_D− | — | USB | USBLC6-2SC6 |
| IO20 | USB_D+ | — | USB | USBLC6-2SC6 |
| IO21 | RTC_INT | in | GPIO | DS3231 INT/SQW (open-drain), 10 kΩ pull-up; 1 Hz tick / alarm |
| IO35–37 | (PSRAM) | — | — | not available |
| IO38 | ENC_SW | in | GPIO | 10 kΩ pull-up + 10 nF |
| IO39 | DISP_SCK | out | SPI2 | (JTAG MTCK — free because USB-JTAG is used) |
| IO40 | DISP_MOSI | out | SPI2 | (MTDO) |
| IO41 | DISP_DC | out | GPIO | (MTDI) |
| IO42 | DISP_CS | out | GPIO | (MTMS) |
| IO43 | U0TXD | out | UART0 | debug header |
| IO44 | U0RXD | in | UART0 | debug header |
| IO45 | — | — | strap | leave unconnected |
| IO46 | — | — | strap | leave unconnected |
| IO47 | ENC_A | in | GPIO/PCNT | 10 kΩ pull-up + 10 nF |
| IO48 | ENC_B | in | GPIO/PCNT | 10 kΩ pull-up + 10 nF |

Spare GPIO: none after this allocation; if a pin is needed, CC2_SENSE (IO4) can be dropped by combining CC sensing, or the SPI display can move to I²C-only.

### PCF8574 (address 0x20; LCD backpacks use 0x27/0x3F, SSD1306 OLED 0x3C, DS3231 0x68 → no conflicts)
| Pin | Function | Notes |
|---|---|---|
| P0 | BTN_STOP | key to GND |
| P1 | BTN_MUTE | key to GND |
| P2 | BTN_TEST_ATHAN | key to GND |
| P3 | BTN_USER / Wi-Fi reset (long press) | key to GND |
| P4 | SD_CARD_DETECT | socket switch |
| P5 | LED_STATUS | active-low (sink) |
| P6 | LED_WIFI | active-low |
| P7 | DISP_RST | display reset (open-drain-like; verify display requirement) |

All assignments are preliminary until verified against the module datasheet pin table and checked in a breadboard prototype (Phase 2).

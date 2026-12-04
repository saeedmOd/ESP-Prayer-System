#ifndef BOARD_PROFILE_H
#define BOARD_PROFILE_H

// =================================================================
// Board profiles - SINGLE SOURCE OF TRUTH for V1 GPIO assignments
// =================================================================
//
// BOARD_NODEMCU_V1     (default, env:nodemcu)
//   The NodeMCU field unit. Pin numbers are IDENTICAL to v1.11.5.
//
// BOARD_ESP12F_PCB_V1  (env:esp12f_pcb_v1)
//   The unmanufactured ESP-12F EasyEDA board, schematic rev B3
//   (EasyEDA project Dfplayer_Athan_V1_revB): boot-safe strapping (D1),
//   DFPlayer UART corrected (D2), no mains section (D8), PCA9306 I2C level
//   shifter (rev B2). Pin numbers unchanged since rev B. NOT electrically
//   equivalent to the NodeMCU unit and NOT validated on hardware.
//
// v1/docs/GPIO_MAP.md is generated from / checked against this file by
// v1/tools/check_gpio_docs.py.
//
// Each pin line has the form:  #define NAME  value  // GPIOn | note
// (STOP_BTN_PIN = -1 means "not fitted").

#include <Arduino.h>

#if defined(BOARD_ESP12F_PCB_V1)

#define BOARD_NAME            "ESP-12F PCB V1"
#define ROTARY_CLK_PIN        13   // GPIO13 | encoder A, external 10k pull-up (R12)
#define ROTARY_DT_PIN         16   // GPIO16 | encoder B, external 10k pull-up (R13); GPIO16 has no internal pull-up / interrupt
#define ROTARY_DT_PINMODE     INPUT
#define ROTARY_SW_PIN         2    // GPIO2  | encoder push switch, external pull-ups R14 + R17 (must be HIGH at boot)
#define STOP_BTN_PIN          0    // GPIO0  | FLASH key used as STOP after boot, external 10k pull-up (R15)
#define BUZZER_PIN            15   // GPIO15 | buzzer driver base via 1k (R7); R18 10k pull-down keeps it LOW at boot
#define DFPLAYER_RX_PIN       12   // GPIO12 | ESP receives <- R1 (1k 1%) <- DFPlayer TX (corrected in schematic rev B, D2)
#define DFPLAYER_TX_PIN       14   // GPIO14 | ESP transmits -> R16 (1k 1%, rev B2) -> DFPlayer RX (rev B, D2)
#define I2C_SDA_PIN           4    // GPIO4  | 3.3 V side (R22 4.7k), OLED header; LCD via PCA9306 SDA1->SDA2 (rev B2)
#define I2C_SCL_PIN           5    // GPIO5  | 3.3 V side (R23 4.7k), OLED header; LCD via PCA9306 SCL1->SCL2 (rev B2)

#else  // BOARD_NODEMCU_V1 (default)

#ifndef BOARD_NODEMCU_V1
#define BOARD_NODEMCU_V1
#endif

#define BOARD_NAME            "NodeMCU V1 field unit"
#define ROTARY_CLK_PIN        D7   // GPIO13 | encoder CLK (KY-040 module)
#define ROTARY_DT_PIN         D8   // GPIO15 | encoder DT; boot strap pin, must be LOW at boot (hardware check pending)
#define ROTARY_DT_PINMODE     INPUT_PULLUP
#define ROTARY_SW_PIN         D4   // GPIO2  | encoder push switch; boot strap pin, must be HIGH at boot
#define STOP_BTN_PIN          -1   // none   | no STOP button on the field unit (D2 is LCD SDA)
#define BUZZER_PIN            D3   // GPIO0  | buzzer; boot strap pin, must be HIGH at boot (hardware check pending)
#define DFPLAYER_RX_PIN       D6   // GPIO12 | ESP receives <- DFPlayer TX
#define DFPLAYER_TX_PIN       D5   // GPIO14 | ESP transmits -> 1k -> DFPlayer RX
#define I2C_SDA_PIN           4    // GPIO4  | D2, LCD backpack (+ optional DS3231)
#define I2C_SCL_PIN           5    // GPIO5  | D1, LCD backpack (+ optional DS3231)

#endif

#endif

# esp32s3

Query: ESP32-S3-WROOM-1 module datasheet (Espressif): for the N16R8 variant (16MB flash, 8MB octal PSRAM) list exactly which GPIOs are unavailable or reserved (octal PSRAM GPIO35/36/37, flash pins), the strapping pins (GPIO0, GPIO3, GPIO45, GPIO46) and their required boot levels, USB D-/D+ pins (GPIO19/GPIO20), JTAG pins, supply voltage range and the minimum recommended supply current. Also the module antenna keep-out / placement recommendation from the ESP32-S3 hardware design guidelines. Give the official datasheet and hardware design guideline URLs.

For the ESP32-S3-WROOM-1 (N16R8) module, the following details apply:

Unavailable GPIOs: Pins GPIO33, GPIO34, GPIO35, GPIO36, and GPIO37 are reserved and occupied by the octal SPI PSRAM [1][2].

Strapping Pins: 
GPIO0 (default high, pull-up) and GPIO46 (default low, pull-down) control boot mode [3][1][2].
GPIO45 (default low, pull-down) controls VDD_SPI voltage [3][2].
GPIO3 (floating) controls the JTAG signal source [3][2]. 

USB Pins: GPIO19 (D-) and GPIO20 (D+) [1][2].

JTAG Pins: MTDI (GPIO41), MTCK (GPIO39), MTMS (GPIO42), and MTDO (GPIO40) [2].

Power: Operating range is 3.0 V to 3.6 V, with a minimum recommended supply current of 500 mA [1][2][4].

Antenna Recommendation: Place the antenna area extending beyond the baseboard edge, with the feed point near the board edge. If this is not possible, the antenna must be placed near the board edge and the baseboard material beneath and surrounding the antenna area should be cut away to create a large keep-out zone [5]. 

Datasheets/Guidelines:
https://www.espressif.com/documentation/esp32-s3-wroom-1_wroom-1u_datasheet_en.pdf [2]
https://documentation.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32s3/schematic-checklist.html [1]

Sources:
- ESP32-S3 Hardware Design Guidelines | Espressif Documentation
  https://documentation.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32s3/schematic-checklist.html?title=ESP32-S3+Hardware+Design+Guidelines
- ESP32-S3-WROOM-1U
  https://documentation.espressif.com/esp32-s3-wroom-1_wroom-1u_datasheet_en.pdf
- ESP32-S3 Series
  https://documentation.espressif.com/esp32-s3_datasheet_en.pdf
- ESP32­S3­WROOM­1
  http://www.micros.com.pl/mediaserver/RF_ESP32S3-WROOM-1U-N16R8_ESPRESSIF_0001.pdf
- ESP32-S3
  https://documentation.espressif.com/esp-hardware-design-guidelines/zh_CN/latest/esp32s3/esp-hardware-design-guidelines-zh_CN-master-esp32s3.pdf?title=ESP32-S3+%E7%A1%AC%E4%BB%B6%E8%AE%BE%E8%AE%A1%E6%8C%87%E5%8D%97
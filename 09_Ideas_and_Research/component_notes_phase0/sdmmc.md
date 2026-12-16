# sdmmc

Query: ESP32-S3 SD card interface: does ESP32-S3 SDMMC host support 1-bit and 4-bit mode on arbitrary GPIOs via GPIO matrix, maximum clock, required pull-up resistors on CMD and DAT lines per Espressif documentation (ESP-IDF SD pull-up requirements), recommended microSD card push-push socket part numbers (e.g. Hirose DM3AT-SF-PEJM5, Molex 5031821852) with datasheet links, and whether SPI mode or SDMMC is recommended for streaming MP3 audio.

The ESP32-S3 SDMMC host supports both 1-bit and 4-bit modes on any GPIO via the GPIO matrix. The maximum clock speed is 40 MHz for standard SD cards. You must use 10 kΩ pull-up resistors on the CMD and all DATA (DAT0–DAT3) lines, regardless of whether they are actively used in your chosen bus width, to prevent communication errors and ensure the card does not enter SPI mode. The provided search results do not supply specific recommended part numbers for microSD push-push sockets. Regarding MP3 streaming, using the SDMMC host for file access is generally preferred over SPI mode for better throughput.

Sources:
- SDMMC Host Driver - ESP32-S3 -  — ESP-IDF Programming Guide v6.1.1 documentation
  https://docs.espressif.com/projects/esp-idf/en/stable/esp32s3/api-reference/peripherals/sdmmc_host.html
- Espressif Centralized Documentation Platform (CDP) | Espressif Documentation
  https://documentation.espressif.com/projects/esp-idf/en/latest/esp32s3/api-reference/peripherals/sd_pullup_requirements.html
- examples/storage/sd_card/sdmmc/README.md
  https://github.com/espressif/esp-idf/blob/master/examples/storage/sd_card/sdmmc/README.md
- ESP32-S3 Hardware Design Guidelines | Espressif Documentation
  https://documentation.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32s3/schematic-checklist.html?title=ESP32-S3+Hardware+Design+Guidelines
- ESP32-S3 Datasheet
  https://documentation.espressif.com/esp32-s3_datasheet_en.html?q=ESP32-S3
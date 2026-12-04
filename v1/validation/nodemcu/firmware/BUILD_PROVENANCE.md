# Build provenance — candidate image

| Item | Value |
|---|---|
| File | `firmware_nodemcu_1.12.0-rc1.bin` (543376 bytes) |
| SHA-256 | `b9e3bb58b3f0bb19e097400e795a1bf9e878362f8f73b745887cf5984b9a6a28` |
| Firmware version string | `1.12.0-rc1` (serial banner "Version   : 1.12.0-rc1", Hardware: "NodeMCU V1 field unit") |
| Source | branch `v1-stabilize`, built from commit `63d33f3` and rebuilt identically from `4684407` (only hardware docs / comments changed in between) |
| Environment | `env:nodemcu`, board `nodemcu`, `eagle.flash.4m1m.ld` (4 MB flash, LittleFS 0x300000–0x3FA000), flash mode DOUT |
| Toolchain | PlatformIO 6.1.19, espressif8266 4.2.1, framework-arduinoespressif8266 3.30102.0 (core 3.1.2), toolchain-xtensa 2.100300.220621 |
| Libraries | pinned in `v1/firmware/platformio.ini` (RTClib 2.1.4, NTPClient 3.2.1, ArduinoJson 7.4.3, PubSubClient 2.8.0, LiquidCrystal_I2C 1.1.4, ESPAsyncWebServer-esphome 3.4.0, ESPAsyncTCP-esphome 2.0.0, DFRobotDFPlayerMini 1.0.6, Adafruit BusIO 1.17.4) |
| Reproducibility | two builds from an empty `.pio` and one from a fresh clone gave the same SHA-256 [SOFTWARE BUILD] |
| Host tests | 23/23 PASS (`pio test -e native`) [SOFTWARE TEST] |
| esptool `image_info` | header valid (see `image_info.txt`) [SOFTWARE CHECK] |
| GPIO map | NodeMCU profile identical to v1.11.5 (pin refactor produced a byte-identical image) |

Reference image `reference/firmware_nodemcu_v1.11.5_rebuild.bin` (`d67f377ef8d78a4bec8f335f5b3120104b31ce51b07f71e15143a0c54e826653`) is a rebuild of tag v1.11.5 with today's
library versions. It is **not proven identical** to the firmware on the field unit, whose library versions are unknown. The
authoritative rollback image is the unit's own full-flash backup (procedure step B).

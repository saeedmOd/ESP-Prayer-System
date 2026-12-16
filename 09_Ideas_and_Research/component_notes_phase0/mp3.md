# mp3

Query: MP3 decoding on ESP32-S3 for I2S output: compare arduino-audio-tools with libhelix MP3 decoder, ESP8266Audio library, and Espressif esp-libhelix-mp3 / ESP-ADF. CPU and RAM requirements for 44.1kHz stereo MP3 decode on ESP32 (approximate CPU % and heap), whether PSRAM is recommended for buffering, and licensing of libhelix (RPSL/RCSL). Give source links.

For MP3 decoding on ESP32-S3, you can use arduino-audio-tools combined with arduino-libhelix, which uses the highly optimized fixed-point Helix decoder. ESP8266Audio is an alternative that supports multiple codecs but is primarily designed for ESP8266/ESP32 compatibility, while ESP-ADF is the Espressif-native framework for advanced audio pipelines.

Helix is licensed under RealNetworks' RPSL/RCSL. 

Regarding resources: 
- CPU: Decoding 44.1kHz stereo MP3 requires significant overhead. Use at least 160MHz or 240MHz for stability. 
- RAM: PSRAM is highly recommended for HTTP/HTTPS buffering to prevent stuttering. Place network buffers in PSRAM and PCM buffers in internal RAM for optimal performance.

Sources:
- Stuttering mp3 stream on ESP32 — how to optimize or increase buffer? · pschatzmann/arduino-audio-tools · Discussion #1930 · GitHub
  2025-02-25
  https://github.com/pschatzmann/arduino-audio-tools/discussions/1930
- README.md at main · pschatzmann/arduino-libhelix
  https://github.com/pschatzmann/arduino-libhelix/blob/main/README.md
- ESP-ADF Guide | Espressif Documentation
  https://documentation.espressif.com/projects/esp-adf/en/latest/api-reference/codecs/mp3_decoder.html?title=ESP-ADF+Guide
- ICYStream with hiccups · pschatzmann/arduino-audio-tools · Discussion #441 · GitHub
  pschatzmann | 2022-11-04
  https://github.com/pschatzmann/arduino-audio-tools/discussions/441
- earlephilhower/ESP8266Audio
  https://github.com/earlephilhower/ESP8266Audio/
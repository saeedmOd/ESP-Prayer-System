# P3 development-kit evaluation firmware (TEMPORARY — evaluation only)

Authorised by the owner on 2026-12-05 for the **newly purchased development kits only**. It is **not** product firmware, is **not** part of the project repository, is not to be merged into V2, and must never be flashed to an existing project device (NodeMCU field unit, ESP-12F board, MOSFET module).

**Status (2026-12-05): source written; isolated ESP-IDF v5.5.6 installed (`../toolchain/INSTALL_RECORD.md`); NOT COMPILED and NOT RUN — building, flashing and hardware tests wait for kit selection/availability and the owner's approval of test execution.**

## Layout
| Path | Content |
|---|---|
| `firmware/` | ESP-IDF 5.5.x project (pure ESP-IDF, C). Targets `esp32c3`, `esp32s3` |
| `firmware/main/third_party/` | `minimp3.h` (CC0, unmodified, see `SOURCE.txt`) |
| `firmware/main/idf_component.yml` | pins `espressif/esp_audio_codec` == 2.6.2 (Espressif-only licence; fetched by the IDF component manager at build time) |
| `host/` | `capture_serial.py`, `load_web.py`, `analyze_log.py`, `make_test_media.py` (stdlib + pyserial) |
| `host/selftest_SYNTHETIC/` | synthetic inputs used only to test the host tools — **not device data** |
| `logs/` | real run logs go here |
| `docs/` | TLV320DAC3100 datasheet text extract used for the codec register sequence |

## What the firmware does
Concurrently: loops an MP3 from SD (decoder selectable: esp_audio_codec or minimp3) → software volume → I²S (MAX98357A or TLV320DAC3100); HTTPS download loop (≥ 10 MB, GitHub release-asset redirects, Range resume, SHA-256 re-read) into `/sdcard/staging`; authenticated web server (`/`, `/status`, `/cmd`); 1 Hz scheduler tick with jitter measurement; task watchdog on the audio task.
Output (115200 baud): `H,` header, `M,` metrics each second (heap internal/PSRAM, CPU per core, underruns, lead, decode time, download rate, TLS time, web counts, Wi-Fi, jitter, SD, headset), `T,` per-task CPU and stack every 10 s, `E,` events.
**Underrun definition:** audio lead (PCM handed to I²S minus elapsed time) ≤ 0 ms means the DMA ring ran empty. This is an indirect measurement and must be cross-checked by listening (recorded as subjective).

## Wiring (development kits)
| Signal | ESP32-C3-DevKitM-1 | ESP32-S3-DevKitC-1-N16R8 |
|---|---|---|
| I²S BCLK / WS / DOUT | GPIO1 / GPIO0 / GPIO3 | GPIO5 / GPIO6 / GPIO7 |
| I²C SDA / SCL (TLV320) | GPIO4 / GPIO2 (strap pin, held high by pull-ups) | GPIO1 / GPIO2 |
| SD | SPI: SCK 6, MOSI 7, MISO 5, CS 10 | SDMMC 4-bit: CLK 12, CMD 11, D0 13, D1 14, D2 9, D3 10 (or SPI on 12/11/13/10) |
| Power | 5 V USB; amp VIN from 5 V; SD/codec logic 3.3 V | same |
| MAX98357A | BCLK, LRC=WS, DIN=DOUT, VIN 5 V, GND; GAIN/SD left at board defaults | same |
| TLV320DAC3100 (#6309) | BCLK, WSEL=WS, DIN=DOUT, SCL/SDA, VIN; MCLK not connected (PLL from BCLK) | same |
Pin choices avoid C3 GPIO8/9 (straps) and GPIO18/19 (native USB), and S3 GPIO26–37 (flash/octal PSRAM). They are development-kit choices only, not a product pin map.

## Build (only after the owner approves test execution)
```
. ..\toolchain\activate_idf.ps1   # isolated environment, current session only
idf.py set-target esp32c3        # or esp32s3
idf.py menuconfig                # P3 evaluation: Wi-Fi, download URL, web password, decoder, audio board
idf.py build
idf.py size                      # flash usage record
idf.py -p COMx flash             # ONLY a newly purchased dev kit - check the COM port first
```
Note: the working-folder path contains spaces. ESP-IDF tooling may require building from a path without spaces, e.g. via `subst X: "D:\Project\Dfplayer Athan\Dfplayer Athan\evaluation"`. To be checked when the toolchain is installed.

## Test procedure (maps to P3 plan §3)
1. Prepare the SD card: `host/make_test_media.py <mp3 you have rights to> --outdir <card>`; files `test.mp3`, `corrupt.mp3`.
2. `host/capture_serial.py --port COMx --out logs/<board>_<config>.log --duration 7200` and in parallel `host/load_web.py --host <ip> --password <pw> --duration 7200 --out logs/<board>_<config>_web.csv`.
3. Configurations per board: decoder {esp_audio_codec, minimp3} × audio {MAX98357A, TLV320DAC3100} × bitrate {128, 192 kbit/s}; 2 h each, then a 24 h soak of the selected configuration.
4. Fault tests (console or `/cmd?c=`): `wifi_off`/`wifi_on` and switching the access point off for real, `dl_abort`, `sd_release`/`sd_mount` and physically pulling the card, `corrupt_on`, `ballast <KB>` stepping, `wdt`, power cut during download (unplug), weak USB supply (brown-out).
5. `host/analyze_log.py logs/<file>.log --target c3|s3 --web logs/<web>.csv --out logs/<file>_report.md`.

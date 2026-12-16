# 06 — V2 I²S Audio and MicroSD Architecture

## 1. Signal chain
```
microSD (SDMMC 4-bit, FATFS)                       ESP32-S3                                   MAX98357A        Speaker
 ┌─────────┐  file read  ┌──────────────┐  MP3 frames ┌──────────────┐  PCM  ┌───────────┐ I2S ┌──────────┐ BTL ┌─────┐
 │ /athan  │───────────▶│ Reader task  │────────────▶│ MP3 decoder  │──────▶│ PCM ring  │────▶│ BCLK/LR/ │────▶│ 4/8Ω│
 │ /iqama  │            │ (PSRAM buf)  │             │ (Helix, core1)│       │ + volume  │ DMA │ DIN      │     └─────┘
 │ /notify │            └──────────────┘             └──────────────┘       │ + fades   │     │ SD_MODE◀── IO15 (enable/mute)
 └─────────┘                                                                └───────────┘     └──────────┘
 fallback: short tones / clip in internal flash (LittleFS) when SD missing or file corrupt
```
**The MAX98357A only accepts PCM over I²S — it does not decode MP3** [DS]. Decoding runs on the ESP32-S3.

## 2. MicroSD
- Interface: SDMMC host, 4-bit (1-bit fallback), GPIO-matrix routed (05). 10 kΩ pull-ups on CMD, D0–D3 even in 1-bit mode [DS ESP-IDF SD pull-up requirements: https://docs.espressif.com/projects/esp-idf/en/latest/esp32s3/api-reference/peripherals/sd_pullup_requirements.html].
- Clock: start at 20 MHz (default speed); 40 MHz high-speed after validation [DS ESP-IDF SDMMC host].
- Throughput need: 128 kbit/s MP3 = 16 kB/s → orders of magnitude below SDMMC capability; SPI mode would also work, SDMMC chosen for margin and fewer CPU cycles.
- Card detect via socket switch → PCF8574 P4 → mount/unmount events; never access FATFS from the audio callback.
- Supply: card from 3.3 V rail; ~100 mA read current budgeted (07) [spec typical — verify].
- File layout (proposal): `/athan/NN_name.mp3`, `/iqama/…`, `/notify/…`, `/quran/…`, plus `/manifest.json` with SHA-256 per file for integrity checks.
- Recommended encoding: MP3, mono, 44.1 kHz or 22.05 kHz, 64–128 kbit/s (decision 08 D12).

## 3. Decoder and buffering
- Candidate libraries: arduino-audio-tools + arduino-libhelix, ESP8266Audio, or ESP-ADF `esp_mp3_dec` [research/mp3.md]. Helix is under RealNetworks RPSL/RCSL → license review before production (08 D14).
- Run at 240 MHz. Decoder task pinned to core 1, high priority; Wi-Fi/network stack on core 0.
- Buffers (initial sizing, tune in Phase 2):
  - compressed input buffer in PSRAM: 64 kB (≈ 4 s at 128 kbit/s) [CALC];
  - PCM ring in internal RAM: 16 kB = $\frac{16384}{2\cdot 44100}\approx 0.19\,s$ of mono 16-bit at 44.1 kHz [CALC];
  - I²S DMA: 6–8 descriptors × 240–512 frames.
- Mono down-mix in firmware (stereo sources averaged) → amplifier in "left" mode (SD_MODE high). 

## 4. Playback state machine
`IDLE → OPENING → BUFFERING → PLAYING ⇄ PAUSED → FADING_OUT → STOPPED → IDLE`, plus `ERROR`.
- Priorities: Athan > Iqama > notification > scheduled Quran/Adhkar > test. Higher priority pre-empts lower (fade out 200 ms).
- Volume: software gain (0–100 %, log curve) on PCM; amplifier hardware gain fixed by GAIN pin (default 9 dB, resistor options for 3–15 dB) [DS].
- Mute: fade to zero, then SD_MODE low (amplifier drops outputs to GND instantly in shutdown → fade first to avoid clicks) [DS].
- Stop: user (STOP key / web / MQTT) → FADING_OUT → STOPPED; event logged.

## 5. Error handling
| Condition | Behaviour |
|---|---|
| No card / mount failure | Play built-in fallback from internal flash; raise `sd_missing` diagnostic + MQTT state |
| File missing | Try next configured file → fallback clip |
| Corrupt frame / decode error | Skip frame (Helix resync); abort after N consecutive errors → fallback |
| Buffer underrun | Insert silence, count underruns, report in diagnostics |
| Sample-rate change | Re-configure I²S clock between files only |
| Card removed while playing | Stop with fade, fallback tone if event was Athan |

## 6. Non-blocking guarantees
Scheduler decides *what/when*; Audio Manager owns playback through a command queue. No component waits on audio completion; completion is an event. Prayer scheduling, MQTT and web keep running during playback.

# P3 — Development-kit procurement plan and evaluation test plan (FOR APPROVAL — nothing purchased)

Date: 2026-12-05 · Status: **plan only. No purchase, no firmware written, no device flashed.**
Prices are USD list prices from the sources named, or marked *estimate*. Stock was **not** reliably determined, so check it at order time. UAE import: 5 % VAT on goods + shipping, plus courier/brokerage fees [S: Adafruit shipping page]. Shipping is not included below.

## 1. Purchase list
| # | Group | Item | Exact model / part | Qty | Unit | Line | Price basis | Purpose |
|---|---|---|---|---|---|---|---|---|
| 1 | Core | ESP32-S3 dev kit | Espressif ESP32-S3-DevKitC-1-N16R8 (WROOM-1-N16R8 = V2 target module) | 2 | $17.00 | $34.00 | estimate (~$17 list; DigiKey N8R8 obsolete; buy from Espressif official store/Mouser) | V2 + Home Audio controller role; concurrency test |
| 2 | Core | ESP32-C3 dev kit | Espressif ESP32-C3-DevKitM-1 (ESP32-C3-DEVKITM-1-N4X, MINI-1, 4 MB) | 2 | $8.00 | $16.00 | DigiKey list price (search result) | Room Mini + DIN Basic roles; concurrency test |
| 3 | Core | 4.3-inch display S3 board | Waveshare ESP32-S3-Touch-LCD-4.3 (WROOM-1-N16R8, 800x480 RGB, GT911, CH422G, microSD) | 1 | $51.99 | $51.99 | Amazon list price (search result) | Living Room display + PSRAM frame-buffer feasibility |
| 4 | Core | I2S Class-D amp | Adafruit #3006 MAX98357A breakout | 2 | $5.95 | $11.90 | adafruit.com list price | V2 audio, 4 ohm/3 W check, thermal/brown-out |
| 5 | Core | I2S codec (speaker+HP) | Adafruit #6309 TLV320DAC3100 breakout | 2 | $6.95 | $13.90 | adafruit.com list price | Room Mini codec evaluation (power at 5 V, HP, detect) |
| 6 | Core | RTC | Adafruit #3013 DS3231 Precision RTC breakout | 2 | $17.50 | $35.00 | adafruit.com list price | offline timekeeping on S3 and C3 |
| 7 | Core | microSD breakout | Adafruit #4682 Micro SD SPI/SDIO breakout (3 V only) | 2 | $3.50 | $7.00 | adafruit.com list price | SD SPI (C3) and SDIO/SDMMC (S3) tests |
| 8 | Core | Speaker 4 ohm 3 W (enclosed) | Adafruit #4445 mono enclosed speaker 3 W 4 ohm | 2 | $3.95 | $7.90 | adafruit.com list price | realistic load |
| 9 | Core | Speaker 4 ohm 3 W (3-inch) | Adafruit #1314 speaker 3" 4 ohm 3 W | 1 | $1.95 | $1.95 | adafruit.com list price | louder reference load |
| 10 | Core | Rotary encoder | Adafruit #377 rotary encoder + extras | 1 | $4.50 | $4.50 | adafruit.com list price | Living Room / V2 encoder decoding on S3 and C3 |
| 11 | Core | Small OLED | Adafruit #326 0.96" 128x64 OLED (STEMMA QT) | 1 | $17.50 | $17.50 | adafruit.com list price | Room Mini UI + I2C bus load with codec/RTC |
| 12 | Core | microSD cards | High-endurance microSD 32 GB (e.g. SanDisk High Endurance) | 4 | $10.00 | $40.00 | estimate | content/corruption/power-cut tests |
| 13 | Core | RTC backup cells | CR1220 coin cell | 2 | $1.00 | $2.00 | estimate | DS3231 breakout backup |
| 14 | Core | USB power meter | USB-C inline power meter with logging | 1 | $35.00 | $35.00 | estimate | current/power budget measurements |
| 15 | Core | Prototyping | Breadboards, jumper wires, headers | 1 | $15.00 | $15.00 | estimate | wiring |
| 16 | Core | 5 V supply | Certified USB-C PD adapter, 5 V / 3 A | 1 | $15.00 | $15.00 | estimate (skip if already owned) | full-volume audio tests |
| 17 | Optional | Ambient light sensor | Adafruit #4162 VEML7700 | 1 | $4.95 | $4.95 | adafruit.com list price | Living Room auto-brightness |
| 18 | Optional | Proximity sensor | Adafruit #4161 VCNL4040 | 1 | $5.95 | $5.95 | adafruit.com list price | Living Room wake/brighten |
| 19 | Optional | SPI Ethernet | WIZnet WIZ850io (W5500) | 1 | $16.00 | $16.00 | WIZnet shop $14–18.50 (search result) | DIN Pro Ethernet feasibility (can be deferred) |
| 20 | Optional | Logic analyser | 8-channel 24 MHz class USB logic analyser | 1 | $20.00 | $20.00 | estimate | I2S/I2C/SPI timing debug |

| Total | USD |
|---|---|
| Core items | **$308.64** |
| Optional items | $46.90 |
| Core + optional | $355.54 |
| 5 % UAE VAT on core (excl. shipping) | ≈ $15.43 |
| Shipping/brokerage | not estimated [OPEN]; depends on vendor (Adafruit direct via DHL, DigiKey, or local UAE resellers such as TechMaze [S]) |

Notes:
- Adafruit's N8R8 S3 board (#5336, $19.95) is an acceptable substitute if the N16R8 is unavailable (same chip and PSRAM, 8 MB flash).
- ESP32-C3-DevKitC-02 (WROOM-02) is EOL [S]; DevKitM-1 (MINI-1) matches the Room Mini module class.
- **Thumbwheel not included:** no manufacturer datasheet is available. Samples from a marketplace would only allow mechanical evaluation, not a footprint decision. Proposed: identify a part with a manufacturer drawing first.
- Headphones for testing: the owner's own (16–32 Ω) are assumed available.

## 2. Mapping kits to product roles
| Role to validate | Hardware |
|---|---|
| V2 (S3) | S3 DevKitC-1 + MAX98357A + 4 Ω speaker + DS3231 + microSD (SDMMC 4-bit and SPI) + encoder |
| Living Room (S3 + display) | Waveshare 4.3" board (+ VEML7700/VCNL4040 optional) |
| Room Mini (C3) | C3 DevKitM-1 + TLV320DAC3100 + 0.96" OLED + DS3231 + microSD (SPI) + speaker + headphones |
| DIN Basic (C3) | C3 DevKitM-1 + TLV320DAC3100 headphone/line output used as line-out + DS3231 + microSD; no UI |
| Home Audio controller (S3) | S3 DevKitC-1 (2× I²S) + 2 audio boards as zone outputs (line level) |
| DIN Pro (later) | S3 + WIZ850io (optional) |

## 3. Concurrency and resource test (required before finalising the C3/S3 split)
**Firmware for these tests is not written yet.** Writing test firmware (outside the repository, in the working folder) needs approval as the next step.

### 3.1 Load scenario (run on each MCU role)
1. MP3 playback from SD: 128 kbit/s and 192 kbit/s, 44.1 kHz stereo (mono for the C3 speaker path) → I²S.
2. Concurrently: HTTPS download of a ≥ 10 MB file from a GitHub release asset (TLS 1.2/1.3, CA bundle), written to SD staging.
3. Concurrently: authenticated web server with 3 clients polling a JSON status endpoint at 1 Hz, plus a page load every 10 s.
4. Concurrently: MQTT publish at 1 Hz (TLS optional variant) and the scheduler tick at 1 Hz.
5. Living Room board: LVGL clock screen at 800×480, partial refresh each second, full refresh each minute.
Duration: 2 h per configuration, then a 24 h soak of the chosen configuration.

### 3.2 Measurements
| Metric | How |
|---|---|
| Free heap, minimum free heap, largest free block (internal and PSRAM separately) | `heap_caps_get_*` sampled every 1 s |
| CPU load per task/core | FreeRTOS run-time stats every 10 s |
| Audio stability | I²S underrun/DMA-empty counter, decoder frame errors; audible listening check (subjective, recorded as such) |
| Download throughput and TLS handshake time | timestamps |
| Web latency | client-side p50/p95 |
| Scheduler jitter | tick timestamp deviation |
| Stack high-water marks | `uxTaskGetStackHighWaterMark` |
| Current draw | USB power meter (peak/average at volume steps) |
| Temperature of amp/codec | touch probe or IR thermometer if available [optional] |

### 3.3 Failure-recovery tests
Wi-Fi AP switched off mid-download (audio continues; staging is discarded or resumed; no crash) · SD card pulled during playback (error state, no crash, recovery on re-insert) · corrupted / truncated MP3 · wrong TLS certificate (fails closed) · server returns 404/500/slow drip · forced low memory (allocate ballast) · watchdog trigger in a test task · power cut during download and during content commit (staging intact, active generation unchanged) · brown-out by plugging in a weak USB supply (observe reset reason).

### 3.4 Proposed pass criteria (for owner approval)
- 0 audio underruns in the 2 h run under full load.
- Minimum free internal heap ≥ 30 KB on C3 and ≥ 60 KB internal on S3 throughout (largest block ≥ 16 KB).
- No watchdog resets; scheduler jitter < 100 ms.
- All recovery tests end in a defined state without a reboot loop.
- C3 roles are confirmed only if they pass with the full Room Mini / DIN Basic load. Otherwise that edition moves to S3 (or the feature set is reduced, with the owner's decision).

## 4. Approval requested
1. Purchase list (core $308.64 USD + optional $46.90 USD, plus VAT/shipping).
2. Permission to write test firmware **outside the repository** (working folder) for §3, using the pinned framework chosen in P1-08.

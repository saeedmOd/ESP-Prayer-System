# V2 Smart Basic — Architecture, Preliminary BOM, GPIO Allocation and Compatibility Assessment

Date: 2026-12-05 · Status: **PLANNING DRAFT for owner review — nothing implemented, purchased, installed, flashed or committed.**
Scope decision source: owner message of 2026-12-05 (two primary versions: V1 Classic + V2 Smart Basic; ESP32-S3 = future only).

Classification used throughout:

| Tag | Meaning |
|---|---|
| **[V]** | VERIFIED from a manufacturer datasheet stored in `02_V2_Smart_Basic/datasheets/` (page/section given) |
| **[C]** | CALCULATED from [V] values (equation shown) |
| **[A]** | ASSUMPTION / estimate — must be confirmed |
| **[P]** | PROPOSED design choice — needs owner approval |
| **[NP]** | NOT PERFORMED — physical or measured test still required |

Datasheets used (local copies):

- ESP32-C3 Series Datasheet v2.5 — `02_V2_Smart_Basic/datasheets/esp32-c3_datasheet_en.pdf`
- ESP32-C3-MINI-1 / MINI-1U Datasheet v2.2 — `02_V2_Smart_Basic/datasheets/esp32-c3-mini-1_datasheet_en.pdf`
- MAX98357A/MAX98357B Datasheet (Maxim/ADI, rev. with TQFN THD+N) — `02_V2_Smart_Basic/datasheets/MAX98357A-MAX98357B.pdf`

---

## 1. Revised product roadmap (two primary versions)

| Version | Hardware | Status | Rules |
|---|---|---|---|
| **V1 Classic** | ESP8266 (ESP-12F / NodeMCU) + DFPlayer Mini | Frozen. Tag `v1-common-baseline-1` → `a83ec41`; branch `v1-stabilize` at `e36aa79`; `main`/`v1.11.5` untouched | No redesign, no migration, no new features. Open V1 items (COM7 identification, read-only backup, bench tests, Rev B6.1a conditional items) stay as they are |
| **V2 Smart Basic** | ESP32-C3 + MAX98357A + microSD | Planning (this document) | Separate hardware and firmware project. No V1 code copied or merged without review |
| *Future Advanced* | ESP32-S3 | Parked | Not in current purchase or development scope. Earlier S3 work (Option B, antenna, TLV320DAC3100 study) kept as reference only |

Products previously listed (Room Mini, Living Room, Home Audio, DIN Rail Basic/Pro) are **parked**, not cancelled; their P1 specifications remain as reference. The P1 firmware architecture is reused but scoped to one target (C3) and one audio path (MAX98357A).

---

## 2. V2 Smart Basic — functional requirements (from owner)

| # | Requirement | V2 handling |
|---|---|---|
| R1 | ESP32-C3 main controller | ESP32-C3-MINI-1 module family [P] (§4) |
| R2 | MAX98357A I2S audio | Mono BTL speaker output, software volume [P] |
| R3 | microSD local audio | SPI mode, FAT32 [P] |
| R4 | Wi-Fi | 2.4 GHz 802.11 b/g/n [V: C3 datasheet §1] |
| R5 | OTA updates | Dual-slot OTA + rollback, signed images (P1 spec 04) [P] |
| R6 | Web App configuration | Authenticated local web server (P1 specs 02, 06) [P] |
| R7 | Home Assistant | MQTT discovery (P1 spec 03); HA is optional, never a runtime dependency [P] |
| R8 | Expandable firmware | Layered core/services/HAL (P1 spec 01), feature flags, I2C expansion header [P] |
| R9 | Evaluate GPIO, memory, audio quality, power, compatibility before finalizing | §5–§9; measurement items marked [NP] |

Carried-over constraints: offline-first prayer scheduling; Friday time configurable; Eid dates = candidates until manual/official confirmation; **sermon downloads disabled**; official prayer comparison blocked until Awqaf data.

---

## 3. System architecture

### 3.1 Hardware block diagram

```
USB-C (5 V sink, 5.1 kΩ Rd on CC1/CC2)
   │  ESD (D+/D-/CC) ── USB D+/D- ──────────────► GPIO19/GPIO18 (USB Serial/JTAG: flash + logs)
   │
   ├─ PTC/eFuse ─ TVS ─► 5V_SYS ──┬──► MAX98357A VDD (10 µF + 0.1 µF + bulk) ──► Speaker (BTL, mono)
   │                              │
   │                              └──► 3.3 V regulator ──► 3V3 ──┬─► ESP32-C3-MINI-1 (H8X proposed)
   │                                                            ├─► microSD (SPI)
   │                                                            ├─► RTC + backup cell/supercap (I2C)
   │                                                            └─► I2C expansion header (3V3, SDA, SCL, GND)
   │
ESP32-C3 ── I2S (BCLK, LRCLK, DIN) ─────────► MAX98357A
         ── SD_MODE (GPIO, 100 kΩ internal pull-down keeps amp OFF during boot)
         ── BOOT/USER button (GPIO9), status LED, card-detect
```

### 3.2 Firmware architecture (scoped from P1 specs to the C3)

| Layer | Modules | Notes |
|---|---|---|
| Application | Prayer Scheduler, Event Manager (Athan, pre-alert, scheduled mute, Friday reminder, Eid takbeerat with confirmation gate) | Offline-first; P1 spec 05 |
| Services | Audio Manager (queue, priority, ramp-in/out, software volume), Content Manager (manifest, SHA-256, atomic replace, rights gate), OTA Manager (dual slot, signature, rollback), Config Manager (NVS, schema-versioned), Network Manager (STA + provisioning AP), MQTT/HA Manager, Web Server, Time Manager (RTC ↔ SNTP), Diagnostics/Logging | P1 specs 01–06 |
| Prayer engine | **Replacement engine required** (V1 engine provenance unknown → not used). Candidate: `adhan-cpp` v1.0.2, MIT — exceptions vs patch decision (EXC) still open | P1 specs 13–15 |
| HAL | `hal_audio_out` (I2S std, MAX98357A), `hal_storage` (SDSPI + FATFS), `hal_rtc`, `hal_input` (button), `hal_led`, `hal_board` (pin map per board revision) | One board-definition header per hardware revision |
| Platform | ESP-IDF 5.5.x (Arduino-as-component only if a specific library needs it — D15 differences in P1 spec 08) | Isolated toolchain already installed for evaluation only |

Expansion strategy [P]: (a) feature flags in Kconfig per board; (b) I2C expansion header (Qwiic/STEMMA-QT-compatible pinout) for optional OLED, I/O expander, sensors; (c) HAL interfaces identical to those planned for the future S3 platform so services can be reused later without forcing S3 hardware decisions now.

### 3.3 Flash partition proposal (8 MB module) [P][A]

| Partition | Size | Purpose |
|---|---|---|
| bootloader + partition table | per IDF default | — |
| nvs | 64 KB | configuration, Wi-Fi credentials (NVS encryption to be evaluated with flash encryption) |
| otadata | 8 KB | OTA slot selection |
| phy_init | 4 KB | RF calibration |
| ota_0 | 3 MB | application slot A |
| ota_1 | 3 MB | application slot B |
| storage (LittleFS) | ~1.8 MB | fallback web UI, default Athan prompt/beep, factory content manifest |
| coredump | 64 KB | crash diagnostics |

With a 4 MB module each OTA slot drops to ≈1.9 MB; an app with Wi-Fi + TLS + HTTP server + MQTT + MP3 decoder + web assets may not leave adequate margin [A] — size to be measured in the devkit build [NP]. Hence the 8 MB preference.

---

## 4. Module selection — ESP32-C3-MINI-1 family

| Variant | Flash | Temp range | Antenna | Notes |
|---|---|---|---|---|
| ESP32-C3-MINI-1-N4X | 4 MB | –40…85 °C | PCB | [V: MINI-1 datasheet ordering table] |
| ESP32-C3-MINI-1-H4X | 4 MB | –40…105 °C | PCB | [V] |
| **ESP32-C3-MINI-1-H8X** | **8 MB** | –40…105 °C | PCB | [V] chip revision v1.1 — **proposed** [P] |
| ESP32-C3-MINI-1U-N4X / H4X | 4 MB | — | U.FL | [V] external antenna option |

Key [V] module facts: exposed GPIO = IO0–IO10, IO18 (USB D−), IO19 (USB D+), IO20 (U0RXD), IO21 (U0TXD) → **15 GPIO**; EN must not float; Wi-Fi TX peak 350 mA (802.11b, 20.5 dBm); RX 82–84 mA; BLE TX peak 340 mA. SoC: single-core RISC-V up to 160 MHz, 400 KB SRAM (16 KB used as cache), 384 KB ROM, **no PSRAM, no FPU**, one I2S, 2 × 12-bit SAR ADC (ADC1 5 channels factory-calibrated on GPIO0–4; ADC2 1 channel, not calibrated, inoperable on some revisions per datasheet note), USB Serial/JTAG controller, Deep-sleep 5 µA [V: C3 datasheet §1, §4.2.2.1, §5].

Availability and price of H8X: **not verified** [A] — check before any selection.

---

## 5. GPIO allocation (proposed) [P]

Strapping facts [V: C3 datasheet §3, Table 3-3/3-4]: GPIO9 = 0 at reset → download boot (default weak pull-up); GPIO8 must be 1 for download boot (ignored for SPI boot); GPIO2 "recommended pull-up due to glitches"; GPIO8 can also affect UART0 ROM-message printing only when the related eFuse is programmed (not planned). Straps are latched at reset and usable as normal IO afterwards.

| GPIO | Function | Direction | External parts | Strap/constraint handling |
|---|---|---|---|---|
| GPIO0 | MAX98357A **SD_MODE** | Out | Direct drive = left channel; optional series R (Table 6 p.17: 210 kΩ right / 634 kΩ L/2+R/2 at 3.3 V) | Amp internal 100 kΩ ±8 % pull-down [V p.7] holds amp in shutdown while GPIO is high-Z at boot → no boot noise. VDD (5 V) > VDDIO (3.3 V) so direct drive respects SD_MODE abs-max [V p.17] |
| GPIO1 | I2C **SCL** | OD | 4.7 kΩ pull-up to 3V3 | — |
| GPIO2 | microSD **MISO** (FSPIQ, IO-MUX) | In | 10 kΩ pull-up (also SD DAT0 pull-up) | Pull-up satisfies "GPIO2 recommended high" [V] |
| GPIO3 | I2S **DIN** (data to amp) | Out | — | ADC1_CH3 not available |
| GPIO4 | I2S **BCLK** | Out | — | JTAG MTMS function given up (USB JTAG remains) |
| GPIO5 | I2S **LRCLK/WS** | Out | — | — |
| GPIO6 | microSD **SCK** (FSPICLK, IO-MUX) | Out | series 22–33 Ω [A] | — |
| GPIO7 | microSD **MOSI** (FSPID, IO-MUX) | Out | 10 kΩ pull-up (SD CMD) | — |
| GPIO8 | I2C **SDA** | OD | 4.7 kΩ pull-up to 3V3 | Pull-up keeps GPIO8 = 1 at reset (download boot works). A stuck I2C slave could only block *download* mode, not normal SPI boot [V Table 3-3] |
| GPIO9 | **BOOT / USER button** | In | 10 kΩ pull-up + button to GND (+ 100 nF optional) | Held at reset = download mode (intended recovery path). Normal use: short = stop/mute current audio; long = Wi-Fi provisioning; very long + confirmation = factory reset [P] |
| GPIO10 | microSD **CS** (FSPICS0, IO-MUX) | Out | 10 kΩ pull-up | Card deselected during boot |
| GPIO18 | USB D− | — | USB ESD array | Native USB Serial/JTAG (flashing, console) — reserved |
| GPIO19 | USB D+ | — | USB ESD array | reserved |
| GPIO20 | microSD **card-detect** (U0RXD) | In | 10 kΩ pull-up; socket CD switch to GND | UART0 RX given up; test pad kept for emergency UART |
| GPIO21 | **Status LED** (U0TXD) | Out | LED + resistor | ROM boot messages on UART0 TX make the LED flicker briefly at reset (cosmetic) [V §3.2]. Test pad kept |

**Result: 15 / 15 GPIO used — zero spare.** [C]

Consequences and alternatives:

- No GPIO left for VBUS/battery ADC sensing or USB-C CC current-advertisement detection → firmware cannot know adapter capability; mitigated by adapter specification + volume cap (§7) [P].
- Expansion beyond this set must use the I2C header: an 8-bit I2C I/O expander (e.g., TCA9534/PCA9554 class — part not yet verified) would add LED(s), extra buttons (volume, next) and card-detect, freeing GPIO20/21 back to UART0 service [P, option G3].
- Option G2: keep UART0 (GPIO20/21) as a service UART and drop card-detect (detect card by mount attempts) and LED → not recommended (no local status indication).
- Development kit note: the existing isolated evaluation firmware (`evaluation/P3_devkit_test_firmware/firmware/main/eval.h`) uses a different C3 devkit pin map; that is acceptable for evaluation but the product map above should be mirrored on the devkit before V2 firmware work starts [P].

---

## 6. Audio subsystem — MAX98357A compatibility

Verified device facts [V, MAX98357A datasheet]:

| Item | Value | Ref |
|---|---|---|
| Supply | 2.5–5.5 V; UVLO 1.4–2.3 V | EC table p.4 |
| Quiescent / standby / shutdown | 2.75 mA typ (3.35 max) @5 V; standby 340 µA (BCLK removed); shutdown 0.6 µA typ | p.4, p.16–17 |
| Output power @5 V, 1 % THD+N | 2.5 W / 4 Ω; 1.4 W / 8 Ω (10 % THD+N: 3.2 W / 1.8 W) | p.5 |
| Gain (GAIN_SLOT) | 15 dB (100 kΩ to GND), 12 dB (GND), 9 dB (open), 6 dB (VDD), 3 dB (100 kΩ to VDD) | p.5, Table 8 p.28 |
| Output level | \(L_{out}[\mathrm{dBV}] = L_{in}[\mathrm{dBFS}] + 2.1 + A_V\) | p.28 |
| Sample rates | **only 8, 16, 32, 44.1, 48, 88.2, 96 kHz. 11.025, 12, 22.05, 24 kHz NOT supported** | p.16, p.19 |
| BCLK | must be 32, 48 or 64 × LRCLK; no MCLK needed | p.6 |
| Logic levels | VIH 1.3 V min, VIL 0.6 V max → 3.3 V GPIO compatible | p.6–7 |
| Jitter tolerance | 0.5 ns RMS < 40 kHz, 12 ns wideband | p.6, Table 1 p.16 |
| Clock rule | **Do not remove LRCLK while BCLK is present** (can cause large DC output) | p.16 |
| Click/pop | ramp-in at startup; **no ramp-down on shutdown** → ramp digital data down before SD_MODE low | p.28 |
| Speaker | filterless; speaker series inductance > 10 µH | p.33 |
| Decoupling | 0.1 µF + 10 µF on VDD; extra bulk if long supply traces | p.33 |
| Thermal | TQFN θJA 48 °C/W (4-layer JEDEC), abs-max 1.6 A continuous VDD/GND/OUT | p.4 |
| Package / order code | MAX98357AETE+T (16-TQFN 3 × 3 mm) | Ordering info p.34 |

Calculated implications [C]:

- Full-scale level per gain: \(10^{(2.1+A_V)/20}\) V<sub>RMS</sub> → 6 dB: 2.54 V; 9 dB: 3.59 V; 12 dB: 5.07 V.
- Level at 1 % THD+N at 5 V: \(\sqrt{P R}\) → 4 Ω: \(\sqrt{2.5 \times 4} = 3.16\) V<sub>RMS</sub>; 8 Ω: \(\sqrt{1.4 \times 8} = 3.35\) V<sub>RMS</sub>.
- ⇒ At 12 dB a 0 dBFS signal is well into clipping; at 9 dB (breakout default) slightly above the 1 % point; **6 dB gives clean headroom (≈1.6 W into 4 Ω at 0 dBFS)**. Proposed: GAIN_SLOT → VDD (6 dB) or 9 dB with a firmware digital ceiling [P]; confirm by listening test [NP].
- Software volume: digital attenuation by \(n\) dB costs \(n\) dB of resolution; with 32-bit I2S slots the amplifier's 105 dB dynamic range (24/32-bit data, p.5) is preserved at practical volumes [V]+[C]. ESP-IDF I2S std mode with 32-bit slots gives BCLK = 64 × fs (allowed) [C].

Compatibility findings:

| # | Finding | Severity | Mitigation |
|---|---|---|---|
| A1 | Many Athan MP3 files are 22.05 kHz or 24 kHz — **unsupported by MAX98357A** | **High** | Content manifest requires 44.1/48 kHz (or 16/32 kHz for voice prompts); offline transcode step in the content pipeline; firmware rejects unsupported rates (or resamples — CPU cost unmeasured [NP]). Existing eval firmware sets I2S to the file rate → test files must be 44.1/48 kHz |
| A2 | No hardware volume, no headphone output (BTL) | Medium | Software volume; **no 3.5 mm jack on V2 Smart Basic** (never wire BTL outputs to a grounded jack) |
| A3 | Pop on stop | Low | Firmware ramp-down 20–50 ms then SD_MODE low [P] |
| A4 | Clock stop order | Medium | Disable I2S channel (both clocks together) only after SD_MODE low [P] |
| A5 | Single mono speaker | Info | Stereo content mixed to mono: SD_MODE via 634 kΩ (L/2+R/2) or firmware downmix to left [P] |
| A6 | Audio quality on real speaker/enclosure | — | Listening + THD/noise check on devkit [NP] |

---

## 7. Power budget (5 V USB-C input)

| Load | Value | Basis |
|---|---|---|
| ESP32-C3 module peak (Wi-Fi TX) | 350 mA @3.3 V | [V] |
| ESP32-C3 RX/listen | 82–84 mA @3.3 V | [V] |
| microSD write peak | ~100 mA @3.3 V | [A] card-dependent |
| Amp quiescent | 2.75 mA typ @5 V | [V] |
| Amp, 4 Ω @2.5 W (1 % THD) load peak current | \(\sqrt{2P/R} = \sqrt{2 \times 2.5/4} = 1.12\) A | [C] |
| Amp, 8 Ω @1.4 W load peak current | \(\sqrt{2 \times 1.4/8} = 0.59\) A | [C] |
| Amp supply, continuous sine (η = 85 % [A]) | 4 Ω: \(2.5/(0.85 \times 5) = 0.59\) A; 8 Ω: 0.33 A | [C][A] |

5 V worst-case peak (amp peak + digital, buck η = 85 % [A]): 3.3 V loads reflected = \(0.45 \times 3.3/(0.85 \times 5) = 0.35\) A →
**4 Ω: ≈1.47 A; 8 Ω: ≈0.94 A** [C]. With a linear regulator instead of a buck: 4 Ω ≈1.57 A, 8 Ω ≈1.04 A [C].

Proposals [P]:
- Baseline speaker **8 Ω, 2–3 W** (keeps peak ≈1 A, works from common 5 V/2 A adapters); 4 Ω only with a firmware power cap.
- Adapter specification: USB-C 5 V ≥ 2 A (3 A recommended, consistent with D10). The plain 5.1 kΩ Rd sink cannot tell what the source supports and no GPIO is left to read CC (§5) → default volume cap until owner sets otherwise.
- Amp thermal at 4 Ω/2.5 W: \(P_D = 2.5(1/0.85 - 1) = 0.44\) W → \(\Delta T = 0.44 \times 48 = 21\) °C rise [C][A: η, 4-layer θJA; 2-layer board will be worse].
- 3.3 V regulator: buck (e.g., TPS82130 already reviewed for V1 Rev B6, footprint exists; or AP63203 from Phase 0) vs 1 A-class LDO (lower noise near audio, lower cost; average dissipation \((5-3.3) \times 0.12 \approx 0.2\) W [C][A: 120 mA average]). Decision deferred to schematic phase after devkit current measurements [NP].
- Input protection: PTC/eFuse + TVS with standoff ≥ 5.5 V (USB VBUS can reach 5.25 V; MAX98357A abs-max VDD 6 V [V]) — exact parts TBD. **Like V1, a 5 V-only input is not protected against 9–12 V adapters unless an OVP stage is added** — to be decided explicitly.
- Brown-out: amp peaks on a weak cable can drag 3V3; ESP brown-out detector + firmware audio limiter; measure droop [NP].

---

## 8. Memory and CPU budget (C3, no PSRAM)

All figures below are planning estimates [A]; they are exactly what the devkit test must measure [NP].

| Consumer | Typical heap (est.) | Notes |
|---|---|---|
| Wi-Fi + LwIP stack | 50–70 KB | depends on buffer config |
| TLS session (mbedTLS) | 30–45 KB peak during handshake | one HTTPS download at a time [P] |
| MP3 decoder | ~10–30 KB | `esp_audio_codec` (fixed-point) vs `minimp3` (float; C3 has no FPU → soft-float, slower) |
| I2S DMA + audio ring buffer | 16–32 KB | ≥ 300 ms buffer to ride through flash/SD/Wi-Fi stalls [P] |
| HTTP server (2–3 sockets) | 10–20 KB | web assets served from flash/SD in chunks |
| MQTT client | 5–10 KB | — |
| FATFS + SDSPI | ~5–10 KB | — |

Concurrency rules [P]: one TLS connection at a time; content downloads paused or throttled while Athan plays; audio task highest application priority; watchdog on audio and network tasks; acceptance = zero underruns during simultaneous MP3 + HTTPS + authenticated web load (P3 test plan).

---

## 9. Compatibility and risk assessment (ESP32-C3 + MAX98357A)

| ID | Risk | Likelihood | Impact | Status / mitigation |
|---|---|---|---|---|
| K1 | GPIO exhaustion (15/15 used) | Certain | Medium | I2C expansion header + optional I/O expander [P] |
| K2 | RAM shortage with TLS + MP3 + web + MQTT (no PSRAM) | Medium | High | Measure on devkit [NP]; serialize TLS; tune buffers |
| K3 | Audio underruns on single core with Wi-Fi | Medium | High | Large ring buffer, priorities, pause downloads during Athan; measure [NP] |
| K4 | Unsupported sample rates (22.05/24 kHz) | High | High | Content pipeline transcode + manifest field `sample_rate` [P] |
| K5 | 4 MB flash too small for dual OTA | Medium | High | H8X 8 MB module [P]; measure binary size [NP] |
| K6 | Supply droop at loud audio on weak adapters | Medium | Medium | 8 Ω baseline, volume cap, bulk capacitance, droop test [NP] |
| K7 | RF performance degraded by enclosure/speaker magnet/ground copper | Medium | Medium | Follow module antenna keep-out; RF check in final enclosure [NP] |
| K8 | Strap misuse (GPIO2/8/9) | Low | High | Pull-ups as in §5; boot test with SD card inserted/removed and I2C devices attached [NP] |
| K9 | Pop/click, DC output on clock misuse | Low | Medium | Ramp-down + SD_MODE sequencing (A3, A4) |
| K10 | Overvoltage/reverse input not protected | Medium | High | Explicit decision on OVP stage; document limitation until then |
| K11 | Decoder licensing (`esp_audio_codec` Espressif licence — Espressif-chip use; redistribution terms to confirm) | Medium | Medium | Licence review before integration; `minimp3` (CC0) as fallback; avoid Helix (RPSL/RCSL) |
| K12 | Prayer engine | — | High | V1 engine **not used** (provenance unknown); adhan-cpp MIT candidate, EXC decision open; official accuracy unproven until Awqaf data |
| K13 | Audio content rights unknown (Athan recordings, images) | — | High | Rights register stays "unknown"; no commercial redistribution assumptions |
| K14 | Arduino-ESP32 (LGPL-2.1) if used as component | Low | Medium | Prefer pure ESP-IDF; LGPL compliance package if used (F-04) |

---

## 10. Preliminary BOM (product PCB) — **candidates only, not a production selection**

Prices are not quoted here: none have been re-verified for this BOM and no purchase is authorized. Every part requires datasheet + footprint verification in the schematic phase.

| Ref | Function | Candidate | Status |
|---|---|---|---|
| U1 | MCU module | ESP32-C3-MINI-1-H8X (alt. N4X if 4 MB proves sufficient; 1U variant if external antenna needed) | [V] datasheet; availability [A] |
| U2 | Class-D amp | MAX98357AETE+T (16-TQFN 3 × 3) | [V] datasheet |
| C(amp) | Amp decoupling | 10 µF + 0.1 µF X7R at VDD + ≥ 100 µF bulk on 5V_SYS | [V] recommendation + [A] bulk value |
| R(gain) | GAIN_SLOT strap | to VDD (6 dB) or open (9 dB) | [P] |
| LS1 | Speaker | 8 Ω, 2–3 W, L > 10 µH, enclosure-dependent | [A] |
| J1 | microSD socket | push-push with card-detect switch (exact part TBD) | [A] |
| U3 | RTC | DS3231SN (TCXO, I2C) **or** RV-3028-C7 (low-power, I2C) — comparison pending | [A] |
| BT1 | RTC backup | CR1220/CR2032 holder (DS3231) or supercap/rechargeable (RV-3028) | [A] |
| J2 | USB-C receptacle | 16-pin USB 2.0 Type-C, 2 × 5.1 kΩ Rd | [A] |
| U4 | USB ESD | low-capacitance ESD array on D+/D− (e.g., USBLC6-2SC6 class) | [A] |
| F1/D1 | VBUS protection | PTC or eFuse + TVS (standoff ≥ 5.5 V); OVP stage optional | [A] decision open (K10) |
| U5 | 3.3 V regulator | TPS82130SILR (buck module, reviewed for V1) **or** 1 A-class LDO | [A] decision after measurements |
| SW1 | BOOT/USER button | tactile switch on GPIO9 | [P] |
| SW2 | Reset (EN) | tactile switch + EN RC (10 kΩ / 1 µF per Espressif reference — verify) | [A] |
| D2 | Status LED | single-colour LED + resistor on GPIO21 | [P] |
| J3 | I2C expansion | 4-pin JST-SH (3V3, GND, SDA, SCL) | [P] |
| TP | Service | test pads: U0TXD, U0RXD, EN, GPIO9, 3V3, GND | [P] |
| R/C | Pull-ups and passives | 10 kΩ (GPIO2, GPIO7, GPIO9, GPIO10, GPIO20), 4.7 kΩ (SDA, SCL) | [P] |

Not in V2 Smart Basic: display, rotary encoder, headphone jack, battery operation, Ethernet, PSRAM.

---

## 11. Development-kit evaluation — revised C3-only lean kit (**for review, not a purchase**)

The P3 kit scope shrinks: ESP32-S3-DevKitC-1U-N16R8 boards, U.FL antennas, Waveshare board and TLV320DAC3100 items move to *Future Advanced* reference and are **removed** from the current list.

| Qty | Item | Purpose |
|---|---|---|
| 2 | ESP32-C3-DevKitM-1 (ESP32-C3-MINI-1 module, PCB antenna — same module family as the V2 proposal) | main test target + spare |
| 2 | MAX98357A breakout (e.g., Adafruit #3006) | audio path |
| 1–2 | DS3231 RTC breakout (e.g., Adafruit #3013) | RTC/I2C path (RV-3028 breakout optional if that RTC is chosen) |
| 2 | microSD SPI breakout, 3.3 V (e.g., Adafruit #4682) | storage path |
| 2–3 | 4 Ω and 8 Ω 3 W speakers (e.g., Adafruit #1314 for 4 Ω) | load comparison |
| — | Data-capable micro-USB cables, USB power meter, breadboards, jumpers, microSD cards, card reader | confirm what the owner already owns |

Earlier lookup put the C3-only goods at roughly US $80 before shipping/VAT [A — must be re-quoted]. A single-vendor order is preferred. **No order will be placed by Vector; the owner purchases.**

Tests to run once kits exist and execution is approved [NP]: build size vs partition table; concurrent MP3 (44.1/48 kHz) + HTTPS download + authenticated web load + MQTT; heap minimum and fragmentation; CPU load; underrun counters; 5 V current and 3V3 droop at max volume with 4 Ω and 8 Ω; boot behaviour with straps loaded (SD in/out, I2C attached, button held); Wi-Fi loss/recovery; download interruption; watchdog/restart; 24 h soak.

---

## 12. PC-only work that can continue now (no purchase, no install)

1. Partition-table sizing and Kconfig/menuconfig profile for C3 (paper, then build only when approved).
2. Content-pipeline specification: required sample rates (44.1/48 kHz), loudness target, manifest fields (`sample_rate`, `channels`, `rights_status`).
3. Memory budget model refined from ESP-IDF documentation.
4. adhan-cpp EXC decision support (already prepared in P1 spec 15).
5. RTC comparison (DS3231SN vs RV-3028-C7) from manufacturer datasheets.
6. Input-protection options study (PTC/eFuse/TVS/OVP) for USB-C 5 V.

---

## 13. Decisions requested from the owner

| # | Decision | Recommendation |
|---|---|---|
| V2-D1 | Accept the two-version roadmap and park the other editions | Accept |
| V2-D2 | Module flash size | ESP32-C3-MINI-1-H8X (8 MB) |
| V2-D3 | GPIO map §5 (15/15 used, I2C expansion header) | Accept as baseline; I/O expander optional |
| V2-D4 | Baseline speaker impedance | 8 Ω 2–3 W |
| V2-D5 | Amp gain | 6 dB (or 9 dB + digital ceiling) after listening test |
| V2-D6 | Input protection level | Decide whether to add OVP/reverse protection (lesson from V1) |
| V2-D7 | Revised C3-only kit list | Review; owner purchases if approved |
| V2-D8 | Where V2 firmware lives (new separate repository vs folder) | New separate repository, created only after approval |

No product PCB design, firmware integration, repository change, purchase, installation or flashing is authorized by this document.

# Room Mini — Review of the Owner's Reference Projects and a Combined Concept

Date: 2026-12-05 · Status: **IDEAS / PLANNING DRAFT — nothing designed, purchased, flashed or committed.**
Owner note: "these are all ideas; we take what we want, or combine them into a new idea."

Tags: **[W]** from the project page/README via web lookup (not a datasheet; re-check before use) · **[V]** from a manufacturer datasheet already stored in the project · **[C]** calculated · **[A]** assumption · **[P]** proposal.

---

## 1. Reference projects — what each one offers

| # | Project | Core hardware [W] | Useful idea for Room Mini | Licence [W] | How we may use it |
|---|---|---|---|---|---|
| 1 | 0.96" OLED small TV (oshwlab) | ESP8266 (ESP-12F), 0.96" SPI OLED, USB-C, 400 mAh LiPo, ETA6003 power-path charger, 2 side buttons, printed case | Tiny desk form factor; power-path charging (run while charging); battery ADC monitoring | GPL-3.0 | Ideas only |
| 2 | Portable two-colour fill light (oshwlab) | STM32, 1.47" ST7789 LCD 320 × 172, 21700 cell, 2 pots + switch, NTC, printed case | **Warm/cool dimmable light** (analog, flicker-free); NTC thermal protection | GPL-3.0 | Ideas only |
| 3 | AI desktop robot "Echo" (oshwlab) | Rockchip RV1106 Linux, 2.4" LCD + touch, mic/speaker, SLA case | Expressive animated "face"/character UI | **CC BY-NC-SA 4.0 (non-commercial)** | Inspiration only — no files may be reused commercially |
| 4 | "Always on for 24 days" low-power clock (oshwlab) | STC32 MCU, 1.3" SSD1315 OLED, 1000 mAh LiPo, ME4059 charger, TPS62740 buck, 5 buttons, buzzer | **Low-power clock techniques**: sleep between tasks, partial screen refresh, peripheral power gating | GPL-3.0 | Ideas only |
| 5 | TV-Pro dual-firmware mini TV (oshwlab) | ESP32-S3R8N8, 1.3" ST7789, **MAX98357 + 8 Ω 1 W speaker**, INMP441 mic, 3-part printed case | Same audio chain as V2 Smart Basic; clean 3-part enclosure (front / board / back) with vents | GPL-3.0 | Ideas only |
| 6 | Z-SolderingStation SMD v2 (wagiminator) | ATmega328P, 0.96" I2C OLED, **rotary encoder (Bourns PEC11R)**, buzzer, printed case | One-knob UI: rotate = navigate/volume, press = select | CC BY-SA 3.0 | Ideas only (share-alike if files reused) |
| 7 | MPY Cassette Player (jd3096) | RP2040, 1.14" ST7789, VS1053B decoder, **3.5 mm headphone**, 600 mAh, AXP2101 PMU, printed case | Retro cassette/walkman styling; proper headphone path with a codec | Public domain (stated on project page — verify) | Could reuse if licence confirmed |
| 8 | Reddit "3D-printed hi-fi speaker" → Retro Smart Speaker V2 (MostlyBuilds) | ESP32-WROVER-E N16R8, 2.8" capacitive touch, MAX98357A, PETG fuzzy-skin case | **Magnetic speaker grille**, front-accessible microSD extension, volume knob, printed acoustic chamber | Not stated | Ideas only until licence known |
| 9 | ATtiny85 TinyDFPlayer (wagiminator) | ATtiny85, 128 × 64 OLED, DFPlayer Mini, 3 W/4 Ω speaker, TP4056 + DW01A protection | **Wheel potentiometer for volume** (instant, intuitive); minimal BOM | CC BY-SA 3.0 | Ideas only |
| 10 | waken (Shaurya-Ashu) | ESP32-S3-WROOM-1-N16R8, RTC, IMU, heart-rate, LiPo charger + load sharing, 3.3 V buck-boost, **400 V "zap" circuit** | Silent personal wake-up (alarm without waking others); load-sharing charger | MIT | Silent-wake concept only. **The high-voltage shock circuit is rejected on safety grounds** — vibration is the safe equivalent |

Licence rule [P]: ideas and concepts are free to use, but copying schematics, PCB layouts, enclosure files or code brings their licence obligations (GPL / share-alike), and CC BY-NC-SA forbids commercial use. To keep the commercial option open (decision Q4), **Room Mini is designed from scratch**, and no third-party design files enter the project without a licence review.

---

## 2. Combined concept [P]: "Room Mini — bedside Athan clock with Fajr light"

| Block | Proposal | Taken from |
|---|---|---|
| Core | **Same ESP32-C3 core, microSD, RTC and firmware as V2 Smart Basic** | V2 plan |
| Audio | MAX98357A + 40 mm full-range speaker in a sealed printed chamber; night volume profile | #5, #8, V2 |
| Display | 1.3" I2C OLED (SSD1306/SH1106/SSD1315 class) — true black at night, shares the I2C bus with the RTC; pixel-shift + dimming against burn-in | #1, #4, #6 |
| Main control | **Rotary encoder with push** (rotate = volume/menu, press = select, long press = back) | #6 |
| Dedicated control | Large **STOP/MUTE** key on top (stop Athan instantly, mute pre-alerts) | owner spec |
| Fajr light (new) | Warm-white LED with slow fade-in before Fajr (sunrise-style), also usable as night light | #2 |
| Silent wake (option) | Small vibration motor or pillow puck instead of loud audio, for one person | #10 (safe version) |
| Auto-dim | Ambient-light sensor on I2C → night mode for display and light | owner spec |
| Power | USB-C 5 V; **optional** small protected LiPo with power-path charger only to keep time and finish an Athan during an outage | #1, #4, #10 |
| Enclosure | 3-part print (front, inner frame, back), magnetic fabric/printed grille, PETG fuzzy-skin finish; style options: mini-TV, cassette, or rounded cube | #5, #7, #8 |
| Headphone | **Not in the base concept** (see §3); add only if required → codec (TLV320DAC3100 candidate) | #7, earlier P1 spec 11 |

### GPIO check on ESP32-C3-MINI-1 (15 GPIO) [C][P]

| Function | GPIO count |
|---|---|
| USB D+/D− (programming/console) | 2 |
| I2S to MAX98357A (BCLK, LRCLK, DIN) | 3 |
| microSD SPI (SCK, MOSI, MISO, CS) | 4 |
| I2C (RTC + OLED + light sensor) | 2 |
| Encoder A/B | 2 |
| Encoder push | shared with BOOT (GPIO9) |
| STOP/MUTE key | 1 |
| Fajr light PWM (MOSFET) | 1 |
| **Total** | **15 / 15** |

Consequences: MAX98357A SD_MODE is strapped (amplifier enters standby automatically when BCLK stops, 340 µA [V MAX98357A p.16]); no card-detect, no status LED, no vibration motor and no headphone codec reset pin unless an **I2C I/O expander** is added. A colour SPI display (ST7789) would need 2–3 more pins → not possible on C3 without an expander; it would push the design toward ESP32-S3.

### Battery estimate [A]
A 1000 mAh cell with Wi-Fi off, display dimmed and the light off: tens of hours of timekeeping and Athan playback are plausible, but the actual consumption must be measured on the dev kit before claiming any figure. Battery adds charger, protection, NTC and bedroom-safety considerations; recommended only if outage ride-through is really wanted.

---

## 3. Decisions for the owner

1. Accept the combined concept (C3 core shared with V2 + OLED + encoder + STOP key + Fajr light)?
2. Headphone jack: drop it from Room Mini (simpler, fits C3), or keep it (codec + likely I/O expander or S3)?
3. Battery: none / small backup LiPo.
4. Display: 1.3" OLED (recommended for C3) or small colour IPS (needs more pins).
5. Silent-wake vibration option: yes/no.
6. Enclosure style: mini-TV, cassette, or rounded cube.
7. Thumbwheel from the earlier request: replace with the rotary encoder (datasheet-backed part), or keep evaluating it once its datasheet is found.


---

## 4. Additional reference (2026-12-05): "Power Ultra" mini digital power supply (OSHWHub)

- Page: https://oshwhub.com/eda_jfdyucwo/project_jhfyxnsb — 「Power Ultra 高精度迷你数控电源」 [W]
- What it is [W]: a compact USB-C PD bench power supply (LM73606), **1.54" ST7789 colour TFT**, **side-mounted encoder wheel** + push buttons. No audio. 3D files not listed.
- Licence [W]: **CC BY-NC-SA 4.0 (non-commercial)** → ideas only; no files may be reused.

Ideas worth taking for Room Mini [P]:
1. **Side thumb-wheel encoder** (wheel partly protruding from the side wall) — a datasheet-backed way to get the "thumbwheel" feel the owner asked for, with push-to-select.
2. Very compact "brick" proportions with the screen filling the front face.
3. Small colour IPS (1.54" 240 × 240) instead of OLED — sharper colours, no burn-in.

GPIO impact on ESP32-C3 [C]: a 1.54" ST7789 is SPI. It can share SCK/MOSI with the microSD, but needs its own CS and D/C (RESET can follow EN, backlight PWM optional) → **+2 GPIO** over the OLED concept, which already uses 15/15. Options: an I2C I/O expander (moves STOP key / Fajr-light enable / backlight off the C3), or ESP32-S3 (out of current scope). OLED remains the C3-friendly choice.


---

## 5. Owner decision 2026-12-05 — thumb-wheel on TOP

- **Decision:** the rotary control is a thumb-wheel (replaces the front/side knob) and is placed **on the top surface**.
- Proposed implementation [P]: horizontal-axis rotary encoder **with push switch**, mounted under the top wall; a printed knurled wheel (Ø ≈ 22–25 mm) protrudes ≈ 3–4 mm through a ≈ 30 × 7 mm slot with a dust lip. Roll = volume / menu, press down = select, long press = back. Large STOP/MUTE key next to it.
- Why top works well: pressing down pushes the device into the table (no tipping, unlike a side wheel); reachable in the dark.
- Open checks [NP]: exact encoder part (detent count, push force, shaft type) from a manufacturer datasheet; wheel/slot clearance and dust ingress on a printed prototype.
- GPIO: unchanged (encoder A/B + push on GPIO9 as in §2).
- Sketch: `04_Room_Mini/concept_sketches/ROOM_MINI_TOP_WHEEL_CONCEPT.png`.


---

## 6. Owner decision 2026-12-05 — speaker + battery + vibration motor + buzzer

**Decision:** Room Mini includes the **speaker amplifier (MAX98357A)**, a **rechargeable battery**, a **vibration motor for the alarm**, and a **buzzer**. (Headphone jack: not mentioned in the decision — to be confirmed separately.)

### Correction to §2 [C]
The GPIO table in §2 was **wrong by one pin**: after USB (GPIO18/19) the ESP32-C3-MINI-1 has **13** usable GPIO (0–10, 20, 21), but §2 needed 14 (it counted the encoder push on GPIO9 as "shared" without counting GPIO9 itself). The concept as drawn in §2 did not fit. This section supersedes §2.

### Revised GPIO plan with an I2C I/O expander [P]
| Direct on C3 | GPIO |
|---|---|
| I2S to MAX98357A (BCLK, LRCLK, DIN) | 3 |
| microSD SPI (SCK, MOSI, MISO, CS) | 4 |
| I2C (RTC, OLED, ambient-light sensor, fuel gauge, I/O expander) | 2 |
| Thumb-wheel encoder A/B | 2 |
| Thumb-wheel push (GPIO9 / BOOT strap) | 1 |
| Fajr light PWM (MOSFET) | 1 |
| **Total** | **13 / 13** |

| On the 8-bit I2C I/O expander (polled ≈ 20 ms; no INT pin left) | Direction |
|---|---|
| Vibration motor driver enable (transistor/MOSFET + flyback diode) | out |
| Active buzzer enable (self-oscillating buzzer → on/off is enough) | out |
| MAX98357A SD_MODE (true shutdown on battery) | out |
| Status LED | out |
| STOP / MUTE key | in |
| Charger status (CHG / power-good) | in |
| microSD card-detect | in |
| spare | — |

Battery level: an I2C **fuel gauge** (no ADC pin is free). A passive (tone) buzzer would need a PWM pin, which is not available → **active buzzer** proposed; melodies come from the speaker, the buzzer is the **independent fallback alarm** if the audio path or SD card fails.

### Power and safety notes [P][A]
- MAX98357A can run from the battery directly (2.5–5.5 V); output is lower than at 5 V (datasheet: 0.77 W into 8 Ω at 3.7 V, 1 % THD+N [V MAX98357A p.5]).
- Charger with **power path** (device runs while charging), protected 1S LiPo, NTC thermistor, charge-current limit sized to the cell; thermal check inside the closed enclosure [NP].
- Battery runtime: not estimated yet — needs measured currents (Wi-Fi, display, audio, motor) on the dev kit [NP].
- Bedroom product: no charging when cell temperature is out of range; vent near the charger; for sale/shipping the cell must carry transport certification (UN 38.3) — production item, not prototype.
- Vibration alarm mode: motor pulses + optional buzzer, speaker off — "silent alarm" for one person.

Block diagram: `04_Room_Mini/concept_sketches/ROOM_MINI_BLOCK_DIAGRAM.png`.

# Global research — ideas from GitHub and international maker/product sites

Date: 2026-12-05 · Status: **research notes / ideas only — nothing copied into the project, nothing purchased or built.**

Sources were found by web search; repository licence, stars and last activity were checked through the GitHub API on 2026-12-05 where marked **[API]**. Everything else is **[W]** (web page or search summary — re-check before relying on it). Images in `09_Ideas_and_Research/global_research/images/` belong to their authors and are kept **for internal reference only** (not for publication or product use).

Mood boards: `09_Ideas_and_Research/global_research/BOARD_1_SCREEN_UI_IDEAS.jpg`, `09_Ideas_and_Research/global_research/BOARD_2_ENCLOSURE_IDEAS.jpg`, `09_Ideas_and_Research/global_research/BOARD_3_DIN_AND_AUDIO_IDEAS.jpg`.

---

## 1. Open-source Athan / prayer clocks (GitHub)

| Project | Hardware | Notable ideas | Licence | Use for us |
|---|---|---|---|---|
| [MedMA07/Adhan-clock](https://github.com/MedMA07/Adhan-clock) | ESP32, 1.8" TFT, TTP223 touch, buzzer | Full Arabic UI, Hijri date, adhkar screens, **QR-code phone setup** | MIT [API], active 2026-10 | QR setup + adhkar screen ideas |
| [zakj1968/solatTime](https://github.com/zakj1968/solatTime) | ESP32, 20×4 LCD, **MAX98357A**, SD card | Web config, NTP, local API | MIT [API], last push 2021 | Confirms ESP32 + MAX98357A + SD architecture |
| [miladhalabi/Led-Matrix-Dashboard](https://github.com/miladhalabi/Led-Matrix-Dashboard) | ESP32, MAX7219 LED matrix, DS3231, DFPlayer | Telegram control, OTA, captive portal | none stated [API] | Ideas only (no licence = all rights reserved) |
| [blotfi/ESP32-Radio-with-SalatTime](https://github.com/blotfi/ESP32-Radio-with-SalatTime) | ESP32, ILI9341, VS1053b | Web radio + Athan + spectrum display | none stated [API] | Ideas only |
| shajahans/ArduinoPrayerTimeClock | ESP8266, ILI9225, DS1307, DFPlayer | Hourly/prayer notifications | not specified [W] | Ideas only |
| r1di/mawaqit-prayer-display | ESP32-S3, 4.3" touch, I2S | Mawaqit API, themes, multi-language | MIT [W] — **repository not reachable via API (404); unverified** | Do not rely on it |
| "Adhan Clock by Mumin" (itch.io) | ESP32, 3.5" TFT, DS3231, MAX98357A | Web dashboard, countdowns | proprietary [W] | Market reference only |

## 2. Commercial products (feature benchmark)

| Product | Key features [W] | Price [W] |
|---|---|---|
| Muadhin Adhan Clock (NL) | 8" touch, Quran player, live Makkah/Madinah feed | ≈ €169 |
| Waqtly | tablet-based companion, app control, children's content | ≈ €99–289 |
| Nidaa (UK) | compact clock, automatic time zone, Qibla | ≈ £35–69 |
| AzaanBox 3.0 Max | 8" display, live mosque streaming | ≈ $199 |
| AL-FAJIA 4008-PRO | LED wall/desk clock, 8 Azan sounds, remote | ≈ $70 |
| CRONY AZ4030-6 (UAE) | mosque digital display | ≈ AED 217 |

Features worth adopting: **Iqama countdown**, Qibla direction, adhkar after prayer, night mode, app/web control, mosque-time sync (Mawaqit-style), Friday reminder. Price window for a home device: about $35–$250.

## 3. Home Assistant / smart-home ecosystem

| Project | What it does | Licence |
|---|---|---|
| [mawaqit/home-assistant](https://github.com/mawaqit/home-assistant) | Mosque-specific prayer times + Adhan media in HA (111★) | Apache-2.0 [API] |
| [Bewinxed/minaret](https://github.com/Bewinxed/minaret) | Prayer times (AlAdhan API) + azan playback automations for HA | MIT [API] |
| joohann/Nida, melad/athan-sonos | HA dashboards / Sonos playback | MIT [W] / not checked |

Ideas for our firmware: expose **MQTT entities** (next prayer, countdown, mute switch, volume, playing state) so HA dashboards like Minaret/Mawaqit can show and control our devices; keep the schedule local on the device (HA is optional, as already decided).

## 4. Enclosures and 3D models (Printables / MakerWorld / Cults)

| Model | Fits | Features [W] | Licence |
|---|---|---|---|
| 45° desktop stand for ESP32-3248S035 (MakerWorld) | 3.5" ESP32 display | snap-fit front frame, M3 screws from the back, light guide, no supports | check page |
| ESP32-3248S035C case + stand (MakerWorld) | 3.5" | adjustable tilt, wall mount, M3 knobs | check page |
| CYD SnapCase (Cults) | 2.8" CYD | screwless snap-fit, 15/30/45° stands | check page |
| CYD desk enclosure "Commuter Buddy" (MakerWorld) | 2.8" CYD | 34° tilt, rear USB-C panel mount | check page |
| mdkendall CYD enclosure (Printables) | 2.8" CYD | self-tapping or heat-set inserts | check page |
| [asherflynt/voice-clock](https://github.com/asherflynt/voice-clock) | CrowPanel 2.1" knob display | **knit-textured 3D-printed sphere**, rotary knob display, TPU speaker isolation, ballast weight; CAD + print files | MIT [API] |
| Chime & Siren HA speaker (Printables) | ESP32 + MAX98357A | grille design; gain/LRCLK tips | check page |

Note: the 3.5" display these models fit (ESP32-3248S035) is **not the same board** as the E32R35T (LCDwiki); hole pattern and connectors must be compared before reusing any idea.

## 5. Fajr light / sunrise alarm projects

| Project | Approach | Licence |
|---|---|---|
| [solderdev/wakeuplight_v2](https://github.com/solderdev/wakeuplight_v2) | ESP32, MOSFET + gate driver, 24 V warm-white strip, PWA, audio stream | GPL-3.0 [API] |
| saharco540/SunriseLEDs, ArwedMeinert/Light-Alarm-Clock, Christoph-D/esp8266-wakelight, JAndrassy/SunriseClock | PWM warm-white or WS2812 fade-in | not checked [W] |

Idea: warm → neutral colour shift during the fade (two LED channels), high PWM frequency to avoid visible flicker.

## 6. DIN-rail and audio endpoints

| Product | Notes [W] | Licence |
|---|---|---|
| Sonocotta **Esparagus Audio Brick** | DIN-rail ESP32-S3 audio endpoint, TAS5825M DAC/amp, Ethernet, 5–28 V | Apache-2.0 [API: esparagus-media-center] |
| NORVI ESP32 DIN controllers | industrial DIN, 24 V, RS-485, Ethernet | commercial |
| Sonocotta esp32-audio-dock | OpenSCAD printable enclosures | check repo |

Closest real-world match to our DIN idea: an ESP32 audio endpoint on DIN rail with line-out/amp — confirms the direction (C3 core + line-out DAC). Fire-rated commercial housing for panel installation remains required.

## 7. Libraries useful for firmware (licence must be reviewed before any use)

| Library | Purpose | Licence |
|---|---|---|
| [4SWED/ArabicGFX](https://github.com/4SWED/ArabicGFX) | Arabic shaping, lam-alef, bidi for TFT_eSPI / LVGL | **unclear (API: NOASSERTION)** |
| Dalal-Nsrallah/Dal-Arabic | Arabic text for LovyanGFX / TFT_eSPI | MIT [W] |
| [muslimtify-org/libmuslim](https://github.com/muslimtify-org/libmuslim) | header-only C: prayer times (21 methods) + Hijri | Apache-2.0 [API] |
| [a-saab/PrayerTimes](https://github.com/a-saab/PrayerTimes) | Arduino/ESP32 prayer times | MIT [API] |
| arabeyes-org/ITL | prayer, Qibla, Hijri | "other" [W] |
| Lotconn/adhan-cpp (already evaluated, P1 spec 14) | prayer times | MIT |

libmuslim (Apache-2.0, includes Hijri) is a new candidate worth adding to the prayer-engine comparison alongside adhan-cpp — PC-only evaluation would need owner approval.

---

## 8. Ideas shortlist for our products [P]

| Idea | Source | Product |
|---|---|---|
| QR-code Wi-Fi/phone setup on screen | MedMA07 | Living Room, Room Mini |
| Iqama countdown + adhkar screen after prayer | commercial + MedMA07 | Living Room |
| Mawaqit/HA-compatible MQTT entities | mawaqit/HA, Minaret | all |
| Snap-fit front frame + screws from back, no supports | MakerWorld stands | Living Room |
| Knit/fabric-textured printed shell, ballast for stability | voice-clock | Room Mini (cube) |
| Rotary knob with display / light ring | voice-clock | Room Mini |
| Warm Fajr light with colour shift, flicker-free PWM | sunrise projects | Room Mini |
| DIN audio endpoint with line-out | Sonocotta | DIN Rail |
| 220–470 µF bulk cap at MAX98357A, avoid strap pins for LRCLK | Chime & Siren notes | V2 / Room Mini (already consistent with V2 plan) |
| Arabic UI via shaping library | ArabicGFX / Dal-Arabic | Living Room |

Licence rule (unchanged): ideas are free; files and code are not. Nothing from these projects enters the repository without a licence review and owner approval.


---

## 9. Owner favourite: Project Aura AQ (21CNCStudio) — style reference

- Video: https://youtu.be/TNsyDGNrN-w ("Project Aura AQ: The Ultimate DIY Air Monitor — LIVE on MakerWorld!") [oEmbed]
- What it is [W]: ESP32-S3 air-quality station (Waveshare ESP32-S3-Touch-LCD 4.3" or 7", Sensirion SEN66), LVGL card-style dashboard, web interface, MQTT/Home Assistant. Enclosures: four 4.3" styles + 7" XL, multi-colour 3MF/STL plates.
- Firmware: https://github.com/21cncstudio/project_aura — **GPL-3.0 [API]**, 826★, active 2026-12-02.
- Enclosure files: distributed to backers via MakerWorld crowdfunding — licence of the 3D files not confirmed.
- Images: `09_Ideas_and_Research/global_research/video_TNsyDGNrN-w/` (thumbnails, internal reference only).

What we take (ideas only, own design): faceted/chamfered prism shell, dark slatted or fabric side panels (speaker exit), top/bottom vent slots, card-style tile UI with status dots, two-tone multi-colour print.
What we do not take: their CAD files or GPL firmware (would impose GPL on our product firmware).
Our sketch: `03_Living_Room/concept_sketches/LIVING_ROOM_AURA_STYLE_CONCEPT.png`.
Note: Aura uses a 4.3" ESP32-S3 board; with our 3.5" E32R35T the same style gives a smaller body (≈ 136 × 82 mm). If the owner prefers Aura's size and touch quality, the Waveshare ESP32-S3-Touch-LCD-4.3 would be the matching board — but S3 is outside the current scope by decision rev 2.0.

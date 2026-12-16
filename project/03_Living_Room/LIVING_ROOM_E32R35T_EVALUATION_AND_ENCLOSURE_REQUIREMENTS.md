# Living Room Edition — E32R35T Display Module Evaluation and 3D-Printed Enclosure Requirements

Date: 2026-12-05 · Status: **PLANNING DRAFT — nothing purchased, built, flashed or committed. No CAD model exists yet.**
Trigger: owner message 2026-12-05 ("the living-room version should be Living Room, and we will design a 3D-printed body for it"), with photos of the Surenoo/LCDwiki 3.5" ESP32-32E HMI module, a 2.8" ESP32 HMI module, and two wedge-shaped desk-stand references.

Tags: **[V]** verified from a manufacturer document stored in `03_Living_Room/datasheets/` · **[C]** calculated · **[A]** assumption · **[P]** proposal · **[NP]** not performed.

Sources (local copies):
- LCDwiki / QDtech E32R35T & E32N35T Specification V1.0 (2024-08-15) — `03_Living_Room/datasheets/E32R35T_E32N35T_Specification_V1.0.pdf`
- LCDwiki E32N35T outline drawing — `03_Living_Room/datasheets/E32N35T_Size.pdf`
- FM8002E amplifier datasheet (Chinese, v1.1) — `03_Living_Room/datasheets/FM8002E.pdf`
- LCDwiki user manual — `03_Living_Room/datasheets/E32R35T_E32N35T_User_Manual.pdf` (AES-encrypted; not machine-read)

---

## 1. Roadmap impact (needs owner confirmation)

The two-version roadmap (rev 2.0) parked Living Room. This request re-activates it as a **third current product** built on a ready-made HMI module rather than a custom PCB [P]:

| Product | Platform | Status |
|---|---|---|
| V1 Classic | ESP8266 + DFPlayer | Frozen |
| V2 Smart Basic | ESP32-C3 + MAX98357A + microSD | Planning |
| **Living Room** | **ESP32 (WROOM-32E) on E32R35T 3.5" HMI module** + 3D-printed enclosure | **Proposed — awaiting confirmation** |
| Future Advanced | ESP32-S3 | Parked |

Consequence: a third chip family (classic ESP32, Xtensa dual-core) alongside C3. ESP-IDF supports both; the layered architecture (P1 spec 01) keeps services shared and puts differences in the HAL/board layer.

---

## 2. Module facts — E32R35T (3.5", resistive touch) [V: Specification V1.0]

| Item | Value |
|---|---|
| MCU module | ESP32-WROOM-32E (ESP32-D0WD-V3, dual-core LX6, 240 MHz), 520 KB SRAM, **4 MB flash, no PSRAM** |
| Radio | Wi-Fi 2.4 GHz b/g/n; Bluetooth 4.2 BR/EDR + BLE |
| Display | 3.5" TN TFT, ST7796U, 320 × 480, 4-line SPI, 300 cd/m² typ, viewing direction 12 o'clock |
| Touch | Resistive, XPT2046 (SPI, shares bus with LCD) |
| Power | 5 V via USB-C; current 40 mA (reset), 170 mA (display only), 520 mA (display + speaker + battery charging); backlight 118 mA |
| Audio | IO26 DAC → **FM8002E** amplifier, enable IO4 (low = on), 1.25 mm 2-pin speaker connector |
| FM8002E [V: FM8002E datasheet] | SOP-8, 5 V: 1.1 W (THD+N < 1 %) / 1.6 W (< 10 %) into 8 Ω; 1.6 W / 2.4 W into 4 Ω; THD+N 0.1 % at 0.5 W |
| Storage | microSD (SPI: CS IO5, MOSI IO23, SCK IO18, MISO IO19 — shared with SPI header) |
| RGB LED | IO22 R, IO16 G, IO17 B (common anode, active low) |
| Buttons | BOOT (IO0), RESET (EN, also resets LCD) |
| Connectors (1.25 mm) | UART (IO1/IO3), SPI (CS IO21 + shared SD bus), I2C (SCL IO25, SDA IO32, onboard pull-ups R33/R34), 2-pin input-only (IO35, IO39), battery (3.7 V Li-polymer, onboard charger ≈290 mA), speaker |
| Battery voltage sense | IO34 (ADC) |
| Operating temp | display −10…50 °C |

### Mechanical data [V: outline drawing + spec §3.4]

| Item | Value (mm) |
|---|---|
| PCB | 55.50 × 101.50, thickness 1.60, corner radius R3.50 |
| Mounting holes | 4 × Ø3.20 (pad Ø5.60), pitch **94.50 × 47.90** |
| LCD outline (backlight) | 55.50 ± 0.20 × 84.96 ± 0.20, thickness 2.50 ± 0.10 + 0.50 tape |
| Touch panel outline | 55.00 ± 0.20 × 84.36 ± 0.20, thickness 1.20 |
| LCD active area | 48.96 × 73.44 |
| Touch visible area | 50.56 × 77.84 (drawing) / 49.50 × 77.24 (table — inconsistent, see §6) |
| Total thickness (front stack incl. PCB) | 5.80 (E32R35T); back-side SMD max 5.09 |
| Weight | 112 g incl. package |

Position of the LCD on the PCB (offset toward one short edge — ~16.5 mm of PCB is not covered by the LCD [C: 101.50 − 84.96]) and the exact connector, USB-C, microSD and button positions **could not be read reliably from the PDF text**; they must be measured on a physical board with calipers before the enclosure CAD is frozen [NP].

---

## 3. Fit against the Living Room requirements

| Requirement (earlier owner spec) | E32R35T | Assessment |
|---|---|---|
| Large display readable across the room (target ≈4.3") | 3.5", 320 × 480 | **Smaller than target** — big digits for time/next prayer needed; viewing distance test [NP] |
| Time, Gregorian/Hijri date, weekday, 5 prayers + sunrise, next prayer, countdown, status | 320 × 480 is enough for this layout | OK with LVGL partial buffers (no PSRAM: no full framebuffer, \(320 \times 480 \times 2 = 307\) KB [C]) |
| Arabic text | LVGL Arabic shaping + subset fonts | Flash budget risk with 4 MB (see §4) |
| Rotary encoder with push | Not on module | Possible: encoder A/B on IO35/IO39 (input-only, **external pull-ups required** — these pins have no internal pull-ups) + push on BOOT (IO0, strap) or on touch only. Alternatively touch-only UI [decision] |
| Good speaker quality | 8-bit DAC + FM8002E (~1.1 W/8 Ω at 1 %) | **Quality risk** for Athan; listening test [NP]. Better option: external I2S MAX98357A on IO25/IO32/IO21 — but that consumes the I2C and SPI-CS header pins (conflicts with an external RTC) |
| Offline timekeeping after power loss | **No RTC on module** | Needs an I2C RTC (IO25/IO32) — conflicts with external I2S unless one is moved to the RGB-LED pins (solder work) [decision] |
| Wi-Fi, web app, HA, OTA | Yes | 4 MB flash → dual OTA slots ≈1.9 MB each; tight with LVGL + fonts + TLS + MP3 [A/NP] |
| Ambient light / proximity sensors | Not on module | Only via I2C (shares the RTC bus) |
| USB-C power | Yes | Adapter 5 V ≥ 1 A (spec max 520 mA incl. charging) |

**2.8" module (second photo):** ESP32-WROOM-32, 240 × 320 — too small for the across-room requirement; not recommended for Living Room [P]. (Exact model/datasheet not yet identified.)

**Capacitive / PSRAM alternative:** 3.5–4.3" ESP32-S3 HMI modules with PSRAM and capacitive touch exist, but S3 is outside the current scope by the rev 2.0 decision; listed only as a fallback if E32R35T fails the audio/flash/readability checks.

---

## 4. Key risks

| ID | Risk | Mitigation |
|---|---|---|
| L1 | Audio quality from 8-bit DAC + small class-AB amp | Listening test first; fallback external I2S amp with pin trade-off |
| L2 | 4 MB flash too small for dual OTA + Arabic fonts + LVGL | Font subsetting; measure binary size [NP]; assets on microSD |
| L3 | No RTC → wrong time after outage without Wi-Fi | Add I2C RTC module inside the enclosure |
| L4 | Resistive touch feel (pressure, calibration) | Large touch targets; optional encoder |
| L5 | TN panel viewing angle (12 o'clock) | Choose enclosure tilt so the viewer is inside the good angle; test [NP] |
| L6 | Li-polymer battery inside a permanently powered desk device | Recommend **no battery** (mains-powered device; charging heat in a closed plastic box) |
| L7 | Wi-Fi antenna (module edge) inside enclosure | No metal, screws or speaker magnet near the antenna end |
| L8 | Module supply/revision changes (marketplace product) | Freeze the exact SKU and keep a sample board as mechanical reference |

---

## 5. 3D-printed enclosure — requirements and concept [P]

Concept from the owner's references: **wedge (prism) desk stand**, screen on the inclined front face, front bezel frame that clamps the module, rear shell with speaker grille.

| # | Requirement | Proposed value |
|---|---|---|
| E1 | Screen tilt | 15–20° back from vertical (TN panel: verify against viewing direction) |
| E2 | Module retention | 4 × M2.5 or M3 screws through the module holes into heat-set brass inserts in printed bosses (pitch 94.50 × 47.90); bosses must clear the Ø5.60 pads |
| E3 | Bezel window | Touch visible area + ~0.5 mm per side; bezel lip overlaps the touch panel edge so glass edges are hidden; window position from caliper measurement |
| E4 | Clearances | 0.3–0.5 mm around PCB outline; back side ≥ 5.09 mm components + connector plug height (≈ 6–8 mm [A]) |
| E5 | Access | USB-C cutout (power cable), microSD slot access or service door, pinholes for RESET and BOOT |
| E6 | Speaker | 40–50 mm round speaker (8 Ω for FM8002E headroom) in a closed rear chamber, grille on side or back, foam/gasket; wired to the 1.25 mm speaker connector |
| E7 | RGB LED | Light pipe or diffuse glow window (optional status indication) |
| E8 | RF | Antenna end of the module free of metal; plastic wall only |
| E9 | Ventilation | Small slots at bottom and top (backlight + amp heat; display −10…50 °C) |
| E10 | Internal space for optional RTC and (if chosen) MAX98357A + encoder |
| E11 | Material | PETG or ASA preferred over PLA for heat near windows; wall 2.0–2.4 mm; prints without supports where possible (split: front bezel, wedge body, bottom/back cover) |
| E12 | Feet | Rubber pads or printed TPU feet; low centre of gravity so touch presses don't tip it |

Estimated envelope [C/A]: front face ≈ 115 × 70 mm (board 101.5 × 55.5 + walls/bezel), base depth ≈ 65–75 mm, height ≈ 75–80 mm at 15–20° tilt. To be fixed in CAD.

---

## 6. Open items

1. Owner confirms Living Room is back in current scope and the E32R35T (3.5", resistive) is the chosen module.
2. Orientation: landscape (480 × 320) or portrait (320 × 480).
3. Controls: touch only, or touch + rotary encoder.
4. Audio: onboard FM8002E first, or external I2S amplifier from the start.
5. RTC: add I2C RTC (recommended).
6. Caliper measurements of the physical board (LCD offset, connector/USB-C/SD/button positions, back-side heights) [NP].
7. Touch visible-area inconsistency in the vendor documents (50.56 × 77.84 vs 49.50 × 77.24) — resolve by measurement.
8. **CAD tool:** no 3D CAD application is installed on this PC (Fusion, SOLIDWORKS, FreeCAD and Blender are all absent). A native parametric model needs one of them installed — installation requires owner approval.
9. Printer model, bed size, material and colour.

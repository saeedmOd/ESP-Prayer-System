# Room Mini — v08: RTC sheet + start of PCB preparation

Date: 2026-12-07 · EasyEDA Std 6.5.61 · project `RM_PROTECTION_v04` (7 sheets)
Tags: [V] manufacturer datasheet · [W] web/distributor/EasyEDA-library snapshot · [C] calculated · [A] assumption · [P] proposed · [NP] not performed

> No PCB, fabrication, ordering, flashing, cutting or printing performed. v00 FreeCAD file unchanged (SHA `1938e54a…`), v01 unchanged (SHA `438e88d6…`).

## 1. Sheet 7 — RTC (DS3231SN + CR1220)

| Item | Implementation | Basis |
|---|---|---|
| U26 DS3231SN (SO-16W) | VCC = +3V3, C108 100 nF at VCC | [V] datasheet: 0.1–1 µF decoupling |
| I2C | SDA/SCL on `I2C_SDA`/`I2C_SCL` (pull-ups R61/R62 4.7k, Sheet 2). Address 0x68 — bus now 0x18/0x20/0x3C/0x47/0x62/0x68, no conflict | [V] |
| INT/SQW, RST, 32kHz | Left open (TCA9535 full, user decision) | [V] "may be left open"; RST has internal pull-up |
| N.C. pins 5–12 | Tied to GND | [V] "Must be connected to ground" |
| VBAT | BT1 CR1220 → D28 BAT54 (anode at cell) → VBAT, net `RTC_VBAT` | User decision |
| Reverse-charge | DS3231 is UL-recognized against reverse charging of a primary lithium cell → D28 is a second, redundant layer | [V] |

Margin calc [C]:
- VBAT min = 2.3 V [V]. Temperature-conversion current IBATTC up to 575 µA [V]. BAT54 VF ≤ 240 mV @ 0.1 mA, ≤ 320 mV @ 1 mA [W, Nexperia via search; PDF download blocked] → VF ≈ 0.30 V at 575 µA.
- Cell needed during conversion ≈ 2.3 + 0.30 + I·R_int (R_int ≈ 30 Ω [A] → 17 mV) ≈ **2.62 V**. CR1220 plateau ~2.8–3.0 V [A] → most of the capacity is usable, the last ~10–20 % is lost because of the diode [A].
- Backup life (cell used only when +3V3 is absent): IBATT 0.84 µA typ / 3.0 µA max [V]; CR1220 ≈ 35–40 mAh [A] → ≈ 1.3 yr (max current) to ≈ 4.7 yr (typical) of continuous backup, excluding self-discharge.
- Firmware: clear EN32kHz at first boot (32 kHz output is enabled after POR [V]).

## 2. Verification (whole project, 7 sheets)

- `sch.check()` on every sheet: **0 problems, 0 unconnected**.
- Merged connectivity: **165 parts**, **168 critical-pin expectations, 0 mismatches**, no pin in two nets, no shorted 2-pin part. Single-pin nets are intentional NCs only (incl. U26.1/3/4).
- I2C load [C]: with 4.7 kΩ, \(t_r \le 300\,\text{ns}\) at 400 kHz allows \(C_{bus} \le 75\) pF; at 100 kHz \(\le 251\) pF. 7 loads (ESP, TCA9535, PCA9633, DAC3100, DS3231, TUSB320, OLED module) → use 100 kHz by default; 400 kHz only after measuring rise time [NP].

## 3. Duplicate internal IDs — FIXED

- Cause: each sheet numbers its parts from its own counter (`gge10xxx`), so 16 parts shared an internal ID with a part on another sheet (designators were always unique).
- Fix: re-created each duplicate with a unique ID (`gge<sheet>0<old>`) using EasyEDA's own `createShape` with the identical part data, then deleted the old one. Sheet 1 untouched; designators, values, packages unchanged.
- Checks: nets before = after on every sheet; text positions restored from the backup; all sheets saved. Duplicate-ID count now **0**.
- **EasyEDA BOM export now succeeds** (previously failed with "duplicated component IDs").
- Backup of all 7 sheet sources before the change: `04_Room_Mini/electronics/RM_PROTECTION_v04_easyeda/backups/pre_reid_20261207/`.

## 4. Footprints & LCSC numbers (candidates)

Source of footprint/stock data: **JLCEDA/EasyEDA official library** queried from the editor on 2026-12-07 [W]. Full table: `v08_exports/RM_v08_LCSC_candidates.csv`.

Important: the current symbols are hand-drawn with a package *name* only. Converting to PCB needs real footprints → planned step: assign the library footprints below (or replace symbols with library parts), keeping designators.

Issues found:
| # | Issue | Proposal |
|---|---|---|
| 1 | **0.1 % resistors** (battery-protection dividers): 100k 0.1 % C122538 stock **0**; 4.42k/124k/3.09k/8.2k stock unknown | Find alternatives (Yageo RT / Panasonic ERA-3A, other suppliers) — protection accuracy depends on them |
| 2 | **Molex 104031-0811** not in library | Custom footprint from Molex drawing, or switch to an LCSC microSD socket (re-check pinout) |
| 3 | **PEC11R-2215F-S0024** not in library | Custom footprint from Bourns drawing |
| 4 | **CMI-9605IC-0380T** not in library (0580T is) | Use 0580T footprint after confirming the same body [A] |
| 5 | TPS63802: two library footprints | Use VSON-HR **C704850** (datasheet: 10-pin VSON-HR [V]) |
| 6 | MAX98357A: EP1.5 vs EP1.1 variants | Check against the ADI package drawing [NP] |
| 7 | XFL4015 footprint named "XFL4020" | Check pads against Coilcraft drawing [NP] |
| 8 | ESP32-C3-MINI-1-N4X and green LED only as unclassified C99… numbers | Confirm availability |
| 9 | 470 nF 0603 (C43), 220 µF polymer, TRRS jack, JST orientation | Still to choose |

## 5. Board area vs v01 (read-only FreeCAD parameter check) — **important**

v01 parameters (read from the saved file, no change): main PCB 70 × 32 mm, top PCB 62 × 14 mm → 3108 mm² per side.
Estimated courtyard area of all 165 parts [C, approx. courtyards A]: **≈ 2735 mm² ≈ 88 %** of one side. Typical routable limit for 2-layer, one-sided placement is ~50–60 % [A]. Largest items: ESP32 module + antenna keep-out ≈ 308, **CR1220 holder ≈ 272**, 5 × JST-PH-2 ≈ 225, microSD ≈ 210, PEC11R ≈ 189, B3F ≈ 169, **DS3231SN SO-16W ≈ 126** mm².
Also: Study B puts the battery under the main PCB with a 1.5 mm gap → bottom-side placement there is very limited.

Options for decision [P]:
- A. Place parts on both sides where height allows + 4-layer board.
- B. Enlarge the main PCB (needs v01 rework).
- C. Reduce big parts: CR1220 → small holder elsewhere/on a flying lead, DS3231SN → DS3231M (SO-8, ±5 ppm [W]), merge NTC/motor/speaker leads into one multi-pin connector.
- D. Move UI parts (PEC11R/B3F/buzzer/LEDs) fully to the top board (already intended) and confirm the top board can hold them in 14 mm depth (PEC11R body ≈ 13 mm [A]).

## 6. Exports (v08)
- `v08_exports/BOM_RM_PROTECTION_v04_2026-12-07.csv` (EasyEDA native BOM, 165 parts)
- `v08_exports/Sheet_7_2026-12-07.net` (project netlist, Protel)
- `v08_exports/png_sheets/Sheet_1..7.png`, `v08_exports/RM_v08_Sheet_7_RTC_crop.png`
- `v08_exports/RM_v08_LCSC_candidates.csv`

## 7. Open items
- Decisions: board-area option (§5), 0.1 % resistor source, microSD/encoder custom footprints, TRRS jack, JST orientation.
- Still open from before: 22 µF DC-bias, Molex/Adafruit pinout, EEMB/Vybronics replies, all physical tests [NP].

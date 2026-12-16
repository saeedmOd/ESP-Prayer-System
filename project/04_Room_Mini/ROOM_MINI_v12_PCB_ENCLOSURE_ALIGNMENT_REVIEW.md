# Room Mini — v12: PCB outline ↔ enclosure (FreeCAD v01) alignment review

Date: 2026-12-07 · Tags: [V] datasheet · [W] web · [C] calculated/measured in the CAD model · [A] assumption · [P] proposed · [NP] not performed
Read-only: v01 opened in FreeCAD, measured, not saved (SHA unchanged `438e88d6…`); v00 unchanged (`1938e54a…`). No PCB started.

## 0. Coordinate frame of v01 (measured)
X = width (−45…45), Y = depth (0 front/bezel … 62 back), Z = height (0 floor … 66 top). Wall 2.4 mm → inner X ±42.6, inner back wall Y 59.6, flat roof z 63.6 up to y ≈ 34, then steep slope (z 60.7 at y 36).

| Item (v01) | Position (mm) |
|---|---|
| Main PCB | x −32…38, y 24…56, z 12.9…14.5 (70 × 32 × 1.6) |
| Main bosses Ø6 / pilots Ø2.2 | (−29.5, 28) (35.5, 28) (−29.5, 52) (35.5, 52), floor → z 12.9 |
| Battery LP803450 | x −24.5…30.5, y 7…42, z 2.9…11.4 → 1.5 mm under PCB |
| USB-C body / wall cut-out | x 5.5…14.5, y 49.5…57 / x 4…16, z 12.85…19.35 (12 × 6.5) |
| Top PCB | x −29…33, y 22…36, z 47.9…49.5; bosses from roof Ø6 at (−26, 29) (29, 29) |
| Wheel Ø20 × 6 | centre x −12, z 59.5, y 14.5…20.5; protrudes 3.5 mm |
| Encoder box | x −18.25…−5.75, y 20.5…33.5, z 49.5…61.5 |
| STOP key B3F | x 12…24, y 23…35, z 49.5…56.8 |
| Speaker chamber | x −2…42, y 0…21.5, z 12…56 |
| Vibration motor | x −41.6…−34.6, y 16…39, z 20.5…27.5 |
| Fajr LED bar / diffuser | x −25…25, y 0.5…2.5, z 5…9 (front, bottom) |
| Battery rib | x −35.8…−33.8, y 13…55, up to z 17 (1.8 mm from PCB left edge) |

## 1. Findings that change the PCB plan
### F1 — USB-C is recessed 5 mm [C]
Receptacle face y 57; outer wall y 62 → 5 mm recess. Typical cable overmolds must then enter the 12 × 6.5 opening → many cables will not seat fully [A].
**[P] D1:** extend main PCB back edge to y 59.0 (0.6 mm to the inner wall; depth 32 → 35 mm) with the receptacle face at the board edge; thin the wall locally to 1.2 mm around the opening (inside pocket) and enlarge the opening to ≈ 13 × 7 mm with a 0.5 mm chamfer → effective recess ≈ 1.4 mm. Needs FreeCAD parameters (main_d, usb_w/usb_h, new pocket).

### F2 — Bottom side over the battery must stay empty [C/A]
Gap PCB-to-cell = 1.5 mm. A 0603 part (≈0.9 mm + solder) leaves ≈0.55 mm. LiPo pouch thickness growth over life of ≈ 8 % [A – EEMB value to be confirmed] = 0.68 mm on 8.5 mm → parts could press into the pouch.
**[P] D2 (revises the v09 rule):** no components on the bottom inside the battery footprint (x −24.5…30.5, y 24…42) — copper + solder mask only, plus a 0.1 mm polyimide sheet on the cell. **New bottom zones with ≈ 10 mm free height:** y 42…59 across the full width and the side strips outside the battery → ≈ 1 380 mm² (after boss keep-outs). Any part ≤ 9 mm may go there (e.g. TCA9535, DS3231SN, SOT-23, 0805), which also relieves the top side.

### F3 — ESP32-C3-MINI-1 antenna: 15 mm clearance is not achievable in this enclosure [C]
Module 13.2 × 16.6 × 2.4 mm; antenna area ≈ 4.6 mm at one short end [V datasheet Fig. 10-1/11-1]. Espressif: antenna outside the board edge (or board cut away under it) and ≥ 15 mm clearance in the housing [W, ESP32-C3 HW Design Guidelines].
Measured distances (antenna box to nearest metal part in v01):
| Option | Wall | Nearest metal |
|---|---|---|
| A right edge, antenna → +X | 0.6 | battery 7.8 |
| B back edge, antenna → +Y | 0 | USB-C 5.5 (battery 13.4) |
| C left edge, antenna → −X | 1.6 | motor 5.5, battery 8.2 |
**[P] D3:** option B modified — module at the back-right, antenna over a board cut-out (notch ≈ 14 × 4.6 mm in the main PCB at x ≈ 19…33, y 55…59), and **move USB-C to the left (centre x ≈ −8)** so the nearest metal is the battery at ≈ 13 mm. Keep-out on all 4 layers under/around the antenna area, module feed edge at the notch. RF range/throughput test mandatory [NP]. (Boss at (35.5, 52) is ≈ 0.5 mm from the module edge — plastic, acceptable.)

### F4 — Encoder PEC11R-2215F vs. wheel position and roof [C/V]
- Real part: shaft axis 10 mm above PCB [V] → top PCB at z 49.5 gives axis z 59.5 = wheel centre ✔ (v01 already matches).
- Body height 13.4 mm [V] (box in v01 = 12) → top z 62.9; roof 63.6 only while y ≤ 34 → **0.7 mm clearance**.
- The wheel (knob) must sit on the flatted part, in front of the 5 mm bushing [V: L 15, LB 5, F 7]. With the wheel at y 14.5…20.5 the mounting surface would have to be at y ≥ 28.5, putting the body (6.5 mm deep) under the sloped roof → clash.
**[P] D4:** move the wheel 2 mm forward (wheel y 12.5…18.5, wheel slot 11.5…19.5) and place the encoder mounting surface at y = 27 (body y 27…33.5, under the flat roof). Optional: lower the top PCB 0.5 mm (top_z 47.4) → roof clearance 1.2 mm, wheel protrusion 3.0 mm.
- Footprint (v10b): pins A–C–B 2.5 mm, switch row 2.5 mm, mounting slots 2.0 × 2.1 mm at 12.8 mm centre-to-centre.

### F5 — Fajr LEDs cannot be on the top PCB [C]
The diffuser is at the front bottom (z 5…9, y 0.5…2.5); the top PCB is at z 48, the main PCB starts at y 24 behind the speaker chamber and above the battery.
**[P] D5:** a small third PCB "LED bar" (≈ 50 × 5 mm) behind the diffuser carrying D21–D24 + R83–R86, wired with 5 conductors (+3V3, FAJR0, FAJR1, FAJR2, STATUS_LED). PCA9633 (U21, C84) moves to the main PCB. The top PCB then needs no I2C: FFC pins 4/6 (SCL/SDA) become spare (GND or reserved) — schematic update after approval.

### F6 — FFC route [C]
J25/J26 both on the component (top) side, as agreed → the cable must loop around an edge of the top PCB (front edge is blocked by the wheel/speaker chamber; back edge is under the sloped roof). A U-loop around the back edge (y 36) needs ≈ 4 mm free below the roof slope — to be modelled in FreeCAD before layout [NP]. Alternative (needs your decision): J26 on the underside of the top PCB with a short straight cable → mapping becomes 13 − n and a same-side cable is required.

### F7 — Other parts
- Buzzer Ø9.6 × 5 [V] on the top PCB between encoder and STOP key (x ≈ −4…+6) — fits (roof clearance > 9 mm).
- Motor connector at the left edge (motor at x < −34.6); speaker connector at the front edge near the chamber; J24 NTC and J2 battery at the front edge (y 24, cell side).
- OLED Adafruit 938 (y 0.2…6.4) → wire pads J22 at the front-left edge of the main PCB.

## 2. Proposed outlines (for approval)
- **Main PCB:** 70 × 35 mm (x −32…38, y 24…59), 4 × Ø2.9 mm mounting holes at the existing bosses, corner radius 1 mm, antenna notch ≈ 14 × 4.6 mm at the back-right, USB-C receptacle flush with the back edge at x ≈ −8.
- **Top PCB:** 62 × 14 mm unchanged (x −29…33, y 22…36), 2 × Ø2.9 mm holes at (−26, 29) and (29, 29); encoder mounting surface at y 27.
- **LED bar PCB:** ≈ 50 × 5 mm behind the diffuser [P].

Density with D1–D5 [C, courtyard estimate A]: main PCB top ≈ 2 245 mm² usable + bottom free-height zones ≈ 1 380 mm² → overall fill ≈ 49 % (was 71 % on the top side).

## 3. 4-layer rules (to apply at layout)
- Stack-up: L1 components/signals, **L2 solid GND**, L3 power (VSYS / +3V3 / +1V8 pours), L4 components/signals. No splits in L2 under I2S/audio.
- Antenna: copper keep-out on all layers + board cut under the antenna area; no traces, pours, or vias near the feed edge.
- TPS63802 + L1 + C90/C91 in one corner away from U23 DAC3100 / J23 jack and from I2S lines; switch node small; BQ24074 power path short.
- I2S (BCLK/LRCLK/DIN with R93–R95 at the MCU) routed over continuous GND, away from the switcher, MAX98357 outputs and the motor driver.
- MAX98357 SPK_P/SPK_N as a short pair to J20; the motor loop (J3/Q4/D2) small and away from audio.
- FFC J25/J26 on the top side; pin-1 marks in silkscreen; continuity check before first power.

## 4. FreeCAD changes needed (none made — awaiting approval)
1. main_d 32 → 35; new USB-C wall pocket (local 1.2 mm wall); opening ≈ 13 × 7 mm; usb_x 10 → −8.
2. wheel_y 14.5 → 12.5 and wheel slot to match; P_Encoder → 12.5 × 13.4 box with mounting surface at y 27; optional top_z 47.9 → 47.4.
3. New placeholders: ESP32 module + antenna keep-out, LED-bar PCB, buzzer on the top PCB, FFC loop path.
4. Work in a new copy v02 (v00 and v01 kept as they are) with a backup before editing.

# Living Room — OLED concept v01 (CONCEPT, not final)

Date: 2026-12-07 · Tags: [V] datasheet · [W] web/distributor · [C] calculated · [A] assumption · [P] proposal · [NP] not performed
New file: `03_Living_Room/CAD/LIVING_ROOM_OLED_v01.FCStd` (the existing E32R35T model `LIVING_ROOM_ENCLOSURE_v01.FCStd` is unchanged).

## Concept
- Faceted (octagonal) case 150 × 96 × 70 mm, wall 2.4 mm, front wall 3 mm, 14 mm corner facets — all parameters in `Params`.
- Two stacked **3.12" 256×64 OLED (SSD1322)** modules behind two windows 80.8 × 23.2 mm: top = large clock + date/Hijri, bottom = next prayer + countdown + daily times.
- Two Ø40 mm speakers firing through side grille slots (10 slots × 2.2 mm each side).
- Rotary encoder with Ø30 knob at the top, front-right; separate rear cover (fit 0.25 mm) with USB-C opening.
- Placeholders (approximate) for OLED panels/boards, speakers, control board, knob, feet — no overlaps with the shell [C].

## OLED module data (to verify)
- EastRising ER-OLEDM032-1: PCB 100.5 × 33.5 mm, max thickness 6.3 mm, active area 76.78 × 19.18 mm, viewing area 78.78 × 21.18 mm, 4-wire SPI, logic 2.8–3.3 V, **panel VCC 11.5–12.5 V (on-board boost on most modules)**, ≈55 mA VCC [W, buydisplay datasheet via search]. Mounting-hole positions and panel outline still to be read from the drawing [NP].
- Amber/yellow, white, green and blue versions exist [W]; burn-in risk for a static clock → firmware: pixel shift, dimming at night, screen-saver [P].

## Open points
- Control platform for this variant (ESP32-S3/C3 custom board vs. module) and the 12 V OLED supply [NP].
- Screw bosses for the rear cover and OLED mounting posts; speaker chambers; print orientation [NP].
- Screen content shown in the renders is illustrative (times are examples, not validated).

## Images
- `03_Living_Room/CAD/renders/LR_OLED_v01_photoreal_front34.png`
- `03_Living_Room/CAD/renders/LR_OLED_screen_top_256x64.png`, `03_Living_Room/CAD/renders/LR_OLED_screen_bottom_256x64.png`


---

# v02 — single 5.5" OLED (owner request 2026-12-07: "one bigger screen, not two")
File: `03_Living_Room/CAD/LIVING_ROOM_OLED_v02_5in5.FCStd` (v01 with two 3.12" screens kept as history).

- Display: **5.5" 256×64 OLED, SSD1322**, SPI — e.g. Winstar WEN025664D: module 147.0 × 59.0 mm, active area 135.65 × 33.89 mm, 3 V supply; or EastRising ER-OLEDM055-1: 160 × 50 mm module [W, distributor pages via search]. Panel outline, mounting holes and supply details to be read from the chosen datasheet [NP].
- Case widened to **172 × 96 × 70 mm** (parameter `lr_w`); one window 139.7 × 37.9 mm centred at z = 50 mm (`win_w`, `win_h`, `win_zc`); knob moved to x = −62 mm (front-right); speakers moved to the new side walls.
- Checks [C]: shell one solid (106.5 cm³), no overlap between placeholders and shell, knob hole at the new position.
- Same pixel count as 3.12" (256×64) but ≈0.53 mm pixels → readable across a room; one screen layout: clock + date/Hijri on the left, next prayer + countdown + daily times on the right.

Images:
- `03_Living_Room/CAD/renders/LR_OLED55_v02_photoreal_front34.png`
- `03_Living_Room/CAD/renders/LR_OLED55_screen_256x64.png`

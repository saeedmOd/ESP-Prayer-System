# Room Mini — enclosure layout v00 (Aura style) — notes

File: `04_Room_Mini/CAD/ROOM_MINI_ENCLOSURE_v00_layout.FCStd` (FreeCAD 26.3). Renders: `04_Room_Mini/CAD/renders/`.
Status: **layout study with APPROXIMATE placeholder parts. No openings are cut.** Not for printing yet.

## What is modelled
| Item | State |
|---|---|
| Shell (90 × 66 × 62 mm, wall 2.4, 8 mm octagon chamfers, 45° rear slope) | Parametric solid, cavity open at the front |
| Front bezel (3 mm) with top/bottom lip strips + 2 screw tabs (screws from below) | Parametric solid, **no windows cut** |
| Main-board bosses (4, floor), top-board bosses (2, hanging from top wall), battery shelf + retaining rib, foot recesses, bezel screw holes | Parametric assembly features |
| Display, speaker, Fajr LED strip, battery, main PCB + parts, USB-C, top PCB, thumb-wheel, STOP key | **Placeholders** (group "Placeholders") |
| Display window, speaker grille, Fajr diffuser, wheel slot, STOP hole, USB-C port | **Keep-out zones only** (group "KeepOuts", transparent red) |

## Layout
- Front zone (behind bezel): 1.3" OLED placeholder upper-left, 40 mm speaker right (front-firing), Fajr LED strip along the bottom.
- Top: thumb-wheel (Ø20 placeholder, protrudes 3.5 mm) left of centre + STOP key right; both on a small top board screwed under the top wall.
- Floor: main board (70 × 32) on 4 bosses; **USB-C at the board's rear edge → charging port in the back wall, low and centred-right**.
- Left side: battery (803040-class placeholder 8 × 30 × 40) standing on a shelf, held by a rib (+ foam/strap — TBD).

## Assembly order (proposed)
1. Main board onto the floor bosses (USB-C aligned with the rear port).
2. Battery into its bay, connector to main board.
3. Top board (wheel encoder + STOP switch) screwed under the top wall.
4. Display, speaker and LED strip mounted on the bezel (mount details after real parts are chosen); connect cables.
5. Slide the bezel lip into the shell; 2 screws from the bottom into the bezel tabs.

## Checks done
- No interference between shell, bezel and placeholders (wheel and STOP key pass through their keep-out zones by design).
- Each printed part is one solid; all features recompute.

## To fix before cutting openings
Exact parts (datasheets) for: display module (size, visible area, mounting holes), speaker (Ø, depth, mounting), battery (cell size, protection board), thumb-wheel encoder (wheel Ø, shaft height, push travel), STOP switch, USB-C receptacle position on the main board, Fajr LED + diffuser. Then: thermal check for charging inside the closed shell, and speaker acoustic volume.

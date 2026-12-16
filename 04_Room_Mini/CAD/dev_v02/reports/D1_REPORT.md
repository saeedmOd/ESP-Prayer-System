# Room Mini v02 — D1 (USB-C access) report

Date: 2026-12-14 · Status: **implemented in dev copy, NOT final** (needs review + physical test-fit) · Tool: FreeCADCmd 26.3.0 (headless)
Tags: [V] measured in FreeCAD geometry · [S] USB Type-C specification · [P] proposal · [A] assumption

## Files
| Item | Path (under `04_Room_Mini/CAD/dev_v02/`) |
|---|---|
| Dev copy (after D1, GUI data restored) | `ROOM_MINI_ENCLOSURE_v02_dev.FCStd` (SHA-256 19145EE4…) |
| Snapshot before D1 | `snapshots/v02_s00_pre_D1.FCStd` (DCE1C228… = v01) |
| Raw headless save after D1 | `snapshots/v02_s01_post_D1_headless_raw.FCStd` (98ACEB33…) |
| Step script / checks | `scripts/step_D1_usbc.py`, `scripts/rm_checks.py` |
| Raw results | `reports/D1_result.json`, `inspection/inspection_v02_after_D1*.json` |
| Previews (exported-geometry renders) | `previews/D1/D1_section_side_before_after.png`, `previews/D1/D1_section_top_before_after.png` |

## Changes
| Parameter / feature | Before | After |
|---|---|---|
| `main_d` | 32 mm | 35 mm (PCB y 24…59) |
| `usb_w` × `usb_h` (opening cutter) | 12 × 6.5 | 13 × 7 |
| `usb_face_offset` (new) | fixed +1.0 mm overhang in placeholder | 0 mm (flush, per v12 text) |
| `usb_zc` (new) | inline expression | `wall + main_boss_h + 3.2 mm` = 16.1 |
| `usb_wall_local`, `usb_pocket_margin` (new) | — | 1.2 mm, 2 mm |
| `usb_chamfer` (new) | — | 0.5 mm — **applied in the final machining stage** (opening not cut yet) |
| Shell: `UsbPocketSketch` + `UsbWallPocket` (new) | — | inside pocket 17 × 11 mm, depth 1.2 mm, fully parametric, fully constrained |

## Validation gates (all passed) [V]
No invalid objects · all 22 sketches fully constrained · Shell one closed solid · pocket removed 224.4 mm³ (expected 224.4) at the expected global position (x 1.5…18.5, y 59.6…60.8, z 10.6…21.6) · local wall 1.2 mm · PCB edge clear of walls (0.6 mm) · max-size overmold fits the opening · no new interferences (only the 3 baseline expected overlaps; P_MainParts∩P_UsbC grew 72 → 100.8 mm³ because both envelopes sit on the deeper PCB).

## Clearances before / after [V]
| Check | Before | After | Note |
|---|---|---|---|
| Main PCB back edge y | 56.0 | 59.0 | v12 target 59.0 |
| PCB edge → nearest wall/rib (bosses excluded) | 3.6 | 0.6 | at back wall; v12 target 0.6 |
| USB-C receptacle face y | 57.0 | 59.0 | usb_face_offset = 0 (flush) |
| Recess: receptacle face → outer surface | 5.0 | 3.0 | v12 claimed ≈1.4 — not reached |
| Back wall at opening | 2.4 | 1.2 | usb_wall_local |
| Back wall away from opening | 2.4 | 2.4 | unchanged |
| Max overmold ∩ shell (after cut), mm³ | 5.46 | 0.0 | must be 0 |
| Max overmold → opening clearance | 0.0 | 0.25 | per side in Z; 0.325 per side in X |
| Max overmold → main PCB edge | 1.0 | **0.0** | ⚠ reduced to 0 (see finding 1) |
| Rear boss centre y | 52.0 | 55.0 | follows main_d |
| Rear boss → inner back wall | 4.6 | 1.6 | |
| Main PCB → battery | 1.5 | 1.5 | unchanged |
| Encoder (12 mm placeholder) → shell | 1.136 | 1.136 | D4 pending |
| USB-C → battery | 8.1 | 10.0 | |
| Shell volume, mm³ | 51 583.8 | 51 359.4 | −224.4 (pocket) |

Reference [S]: USB Type-C maximum plug overmold 12.35 × 6.5 mm (USB-IF Type-C compliance document).

## Findings requiring a decision before D2
1. **⚠ Overmold-to-PCB clearance reduced from 1.0 mm to 0.** With the receptacle face flush with the board edge (v12 wording), the lower 1.65 mm of a mated overmold (z 12.85…14.5) sits exactly at the PCB edge plane. The v01 placeholder had the face 1.0 mm past the edge. Whether the real J1 overhangs depends on the part, and **J1's part number is still open** (`ROOM_MINI_BOM_v04.md`). [P] Set `usb_face_offset` = +1.0 mm (or the chosen J1's datasheet value): recess → 2.0 mm, overmold→PCB 1.0 mm, receptacle→pocket floor 0.8 mm. One parameter; not applied without your approval.
2. **The v12 "effective recess ≈ 1.4 mm" is not reached by D1 as written**: flush face gives 3.0 mm. Spec-size overmolds still seat fully (verified: 0 overlap). Oversized, non-compliant overmolds will not enter the 13 × 7 opening. 1.4 mm would need ≈ +1.6 mm overhang, which leaves only 0.2 mm to the 1.2 mm wall — not recommended.
3. **FDM tolerance:** 0.25 mm per side in Z is small; printed holes typically come out 0.1–0.2 mm undersize [A]. Keep 13 × 7 for the first test print and measure; enlarge `usb_h` to 7.4 if a spec cable doesn't seat.
4. **PCB back edge 0.6 mm from the inner wall** is as v12 intended but tight with PCB outline tolerance (±0.1–0.2 mm [A]) and print shrinkage — check at test fit.

## Tool-chain notes
- A headless save drops `GuiDocument.xml` (colours, transparency). It was restored from the pre-D1 snapshot (204 view-provider files); the geometry entries are byte-identical to the raw save. The two new objects get default appearance in the GUI. Not yet verified in the FreeCAD GUI.
- After a headless save, all sketches report "touched" on reload; recompute reproduces identical geometry (verified). The GUI may show "recompute needed" once.
- Initial gate failures were check-design errors (PCB rests on bosses by design; boss sub-shapes are in body-local coordinates), fixed before any save. The first save attempt was refused because this session held an open read handle on the file — no partial write (hash unchanged).

## Integrity
Original 54 files: SHA-256 unchanged. No files written outside `dev_v02`. Git: `v1-stabilize` @ `e36aa79`, clean, no new commits/tags.

# Room Mini v02 dev copy — baseline inspection (read-only)

Date: 2026-12-14 · Tool: FreeCADCmd 26.3.0 (headless; Vector FreeCAD bridge unavailable) · Tags: [V] verified in FreeCAD · [C] calculated · [P] proposed

File: `04_Room_Mini/CAD/dev_v02/ROOM_MINI_ENCLOSURE_v02_dev.FCStd` (SHA-256 DCE1C228…, unchanged after inspection — never saved).
Scripts: `scripts/inspect_v02_readonly.py`, `scripts/inspect_v02_bodies_readonly.py` · Raw data: `inspection/*.json`.

## Health [V]
- Opens without errors; recompute: 0 objects needed recompute, 0 invalid, 0 touched, 0 broken links.
- 21 sketches: all solve, all fully constrained.
- Bodies: Shell (1 solid, closed, 51 583.8 mm³, 90 × 62 × 66), Bezel (1 solid, 19 420.7 mm³, y −3…6), SpeakerChamber (1 solid, 8 497.7 mm³). No body-to-body interference.
- Params: 97 aliases; all placeholders, keep-outs and boss sketches are expression-driven.

## Geometry vs v12 report [V]
All v12 coordinates reproduced (main PCB, bosses, battery LP803450, USB-C, top PCB, wheel, encoder, STOP key, chamber, motor, LED bar). Measured: PCB↔battery 1.5 mm; USB-C face↔inner wall 2.6 mm (5 mm to outer face); encoder↔shell 1.14 mm (12 mm placeholder, real part 13.4 mm).

## Observations
1. **Openings are not cut.** Keep-outs (USB-C, wheel slot, STOP hole, vents, display window, grille, diffuser) are separate solids; Shell/Bezel are closed. Hence P_Wheel∩Shell 243 mm³ and P_StopKey∩Shell 190 mm³ are expected (parts protrude through the uncut roof).
2. P_MainParts∩P_UsbC 72 mm³ — both placeholders on the same PCB; envelope overlap, not a real clash.
3. P_Encoder Y is tied to the wheel (`wheel_y + wheel_t`) → D4 needs its own mounting-plane parameter.
4. Rear main bosses follow `main_y + main_d − mh_inset_y` → D1 (main_d 35) moves them from y 52 to y 55.
5. With D1 + D3, boss (35.5, 55) Ø6 spans x 32.5…38.5 and the C3 module at x 19…33 → **0.5 mm overlap** [C]; needs module shift or boss inset change.
6. Document internal name still reads v01 label until first save.

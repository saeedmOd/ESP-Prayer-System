# Room Mini — v13: top thumb-wheel encoder from "Power Ultra" (reference)

Date: 2026-12-14 · Tags: [V] datasheet · [W] web · [C] calculated · [A] assumption · [P] proposed
Nothing changed in the schematic, PCB or FreeCAD model yet.

## Source
- Project: oshwhub.com/eda_jfdyucwo/project_jhfyxnsb ("Power Ultra" mini bench supply, author COSMOS) [W]
- The top wheel ("编码器", top edge of the case) is **U5 = SIQ-02FVS3** ("拨码盘" on the schematic) [W, schematic description on dianyuan.com eestar article 13523].
- Their circuit: A, B each 10 kΩ pull-up to VCC; push switch 10 kΩ pull-up → KEY5; 3 × 100 nF to GND (debounce) [W].
- Reference photos: `datasheets/power_ultra_ref/` (pu_11.png = labelled panel).

## Part: SIQ-02FVS3 (HanElectricity 瀚源; XUNPU makes the same P/N) [V]
Datasheet: `datasheets/ENC_HanElectricity_SIQ-02FVS3.pdf`, drawing rendered in `datasheets/_rendered/SIQ-02FVS3_p1.png`.
- 10 mm-class low-profile incremental encoder, wheel lies **flat on the PCB** (axis ⟂ PCB), edge of the wheel overhangs the board edge.
- 15 pulses / 15 detents per turn (24° step), endless; push switch acts **sideways** (push the wheel toward the body), travel 0.5 ± 0.2 mm, force 2–6 N.
- Rated DC 5 V, 0.5 mA per lead (min 0.5 mA) → with 3.3 V and 10 kΩ pull-ups = 0.33 mA, slightly below the listed minimum [C]; 4.7 kΩ gives 0.70 mA [P].
- Recommended filter: 10 kΩ + 0.01 µF per phase [V]; Power Ultra uses 100 nF [W].
- Life 50 000 cycles; −20…+60 °C.

### Mechanical (from drawing) [V]
- Knurled wheel Ø14.5, thickness 2.0; total height above PCB 4.0.
- Body ≈ 10.6 × 10.3 (incl. tabs).
- Origin = midpoint between the two locating pegs:
  - Wheel centre: 4.5 ± 0.05 toward the board edge → wheel reaches 4.5 + 7.25 = 11.75 from origin.
  - Body rear edge: 2.75 ± 0.1 behind the peg line.

### Land pattern (PCB mounting detail) [V]
| Feature | Position (mm, X along the pad row, +Y toward wheel) | Size |
|---|---|---|
| 2 locating holes (NPTH) | (±3.0, 0) | Ø1.6 +0.05/0 (pegs Ø1.55) |
| 4 terminal pads, order A – S – C – B [V side view; confirm against LCSC footprint] | x = −4.0, −1.475, +1.475, +4.0; y = −3.1 | 1.3 × 1.4 |
| 2 frame tabs (mechanical) | (±5.4, +2.55) | 1.2 × 1.3 |
- Pins: A–C and B–C = encoder, S–C = push switch, C = common (GND). Only **4** electrical pins (PEC11R had 5).

## Impact on Room Mini (to decide) [C]
The wheel plane is parallel to its PCB. To have the wheel rim come out of the **roof** like Power Ultra, the PCB carrying it must be **vertical** (Power Ultra: front-panel PCB vertical, encoder at its top edge).
Current Room Mini top PCB is horizontal (z 47.9–49.5) with a PEC11R + Ø20 wheel.
- Option 1 [P]: small vertical daughter board (≈ 16 × 14 mm) at the top, standing on/soldered to the top PCB, wheel rim through a roof slot ≈ 3 × 15 mm, protrusion ≈ 2–3 mm.
- Option 2 [P]: keep the horizontal top PCB and put the wheel at its front/side edge → wheel turns about a vertical axis and comes out of a **side** wall, not the roof.
- Gain: −10 mm height (4 mm vs PEC11R 13.4 mm + knob), SMD reflow part, no M7 bushing/knob.
- Loss: much smaller wheel (Ø14.5 vs Ø20), lighter detents, lateral push instead of axial press.

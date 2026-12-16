# Rev B6 — review candidate report (V1 ESP-12F board, Dfplayer_Athan_V1_revB working copy)

Date: 2026-12-04 · Branch `v1-stabilize` · EasyEDA project `Dfplayer_Athan_V1_revB` (id 61df9e8e034f4b65bd3056f6e2353b89): Sheet_1 `cb058f48a0ce438184a6d0da95785d86`, **new Sheet_2 `cc2394f9f8cb4bc7af1df2ea44080daf`**.
Labels: **VERIFIED** = checked against manufacturer documentation (no physical evidence) · **CALCULATED** = desk calculation · **PROPOSED** = recommendation/decision pending · **NOT PERFORMED** = physical test not executed.
Status: schematic + BOM review candidate. **Not approved for PCB layout, routing, ordering or fabrication. No bench test performed. Schematic connectivity checks are not hardware validation.**

## 1. What changed (summary)
| Area | Rev B5a | Rev B6 |
|---|---|---|
| 3.3 V regulator | AMS1117-3.3 (`5V_TO_3.1V`) + C17 22 µF Ta | **U3 TPS82130SILR** buck (Sheet_2): C18 Cin, C19+C20 Cout, R26/R27 divider, C21 soft start |
| ESP-12F EN | R3 ∥ R19 pull-up, no capacitor | **U3 PG → EN** (open drain), pull-up R3 ∥ RN1-elem2 = 5 kΩ to +3.3 V, **R28 2.7 kΩ + C22 100 nF EN→GND** |
| 10 k pull-ups | R6, R12, R13, R14, R15, R17, R18, R19 (8 × 1206) | **RN1, RN2 = Yageo YC164-JR-0710KL** isolated 4 × 10 k (custom Yageo land) |
| BOM | R7, R8 no MPN; R12–R14 no MPN | R7, R8 = Uni-Royal 1206W4F1001T5E (C4410); R12–R14 now inside RN1/RN2 |
| Unchanged | C4, C10, C13 (values, nets), C16, duplicate pull-ups R2∥R6→RN1e1, R3∥R19→RN1e2, R14∥R17→RN2e3∥RN2e2 | — |

Placements: 54 → 55 (−10 removed, +11 added). Resistor consolidation alone: 8 → 2 (−6).

## 2. TPS82130 implementation (TI SLVSCY5F, Jan 2023, `datasheets/TI_TPS82130.pdf`)
Pin-out used (VERIFIED, Table 5-1): 1 EN, 2 VIN, 3 GND (EP = GND, footprint EP numbered 3), 4/5 VOUT, 6 FB, 7 PG, 8 SS/TR. U3 EN is tied to VIN (always on, internal UVLO 2.8–3.0 V rising). PG is **not** connected to U3 EN.

### 2.1 Output-voltage tolerance (CALCULATED)
\(V_{OUT} = V_{FB}(1 + R_{26}/R_{27})\), \(R_{26}\) = 316 kΩ 1 %, \(R_{27}\) = 100 kΩ 1 % (TI: R2 ≤ 100 kΩ).
- Nominal: 0.800 × 4.16 = **3.328 V**. Ratio range with 1 % resistors: 4.0974 … 4.2238.
- PWM (VFB 0.785–0.815 V): **3.216 … 3.442 V**.
- PSM, single 22 µF spec (VFB ≤ 0.823 V): 3.216 … 3.476 V. With 2 × 22 µF, 0–85 °C (VFB 0.788–0.815 V): 3.229 … 3.442 V.
- All within ESP-12F VCC 3.0–3.6 V (Ai-Thinker) and ESP8266EX 2.5–3.6 V; divider current 8.0 µA.
- Resistors: Uni-Royal 0603WAF3163T5E (C25814), 0603WAF1003T5E (C25803), 1/10 W, ±1 %, ±100 ppm/°C (`datasheets/UniRoyal_chip_resistor_0603WAF.pdf`). Temperature drift adds ≈ ±0.01 % ratio error for matched TCR (not included above; negligible).

### 2.2 Ceramic capacitors — selection and derating (VERIFIED data, CALCULATED result)
Part: **Samsung CL31A226KAHNNNE** 22 µF ±10 %, 25 V, X5R, 1206 (LCSC C12891, 49 995 pcs at query). Source: Samsung component library DC-bias/TCC data (`datasheets/Samsung_CL31A226KAHNNN_weblib.pdf/.html`, characteristic sheet `datasheets/Samsung_CL31A226KAHNNNE_octopart.pdf`). Generic retention assumptions are **not** used.

| Use | Bias | DC-bias change (Samsung) | Nominal after bias | Worst case (−10 % tol, TCC −2.1 % worst 0–70 °C) |
|---|---|---|---|---|
| C19/C20 Cout | 3.216 V | −19.6 % | 17.69 µF | 15.58 µF |
| C19/C20 Cout | 3.328 V | −20.8 % | 17.42 µF | 15.35 µF |
| C19/C20 Cout | 3.442 V | −22.1 % | 17.14 µF | 15.10 µF |
| C19/C20 Cout | 3.476 V (PSM max) | −22.4 % | 17.07 µF | 15.04 µF |
| C18 Cin | 5.25 V (5 V +5 %) | −40.2 % | 13.16 µF | **11.59 µF** |

- **Cout (C19 + C20) worst ≥ 30.1 µF ≥ TI minimum 22 µF** (§8.2.1.2.3). Including bulk on +3.3 V (C4, C13 100 µF Al, C16 100 nF): ≈ 244 µF nominal, ≤ 289 µF max → inside TI's “22 µF up to more than 400 µF” range.
- **Cin (C18) worst 11.6 µF ≥ TI 10 µF requirement.** 10 µF X7R alternative (CL31B106KAHNNNE) rejected: worst ≈ 6.1 µF at 5.25 V and only 10 pcs stock.
- X5R rated −55…+85 °C; TCC figure assumes ambient 0–70 °C (enclosure temperature not measured → OPEN).
- C21 soft start: Samsung CL10C332JB8NNNC 3.3 nF ±5 % C0G 50 V 0603 (C55395) — C0G, no DC-bias loss.
- Land patterns: `C1206_SAMSUNG_REFLOW` (Samsung 3216 reflow land: gap 1.8, pad 0.95 × 1.7) and `C0603_SAMSUNG_REFLOW` (1608: gap 0.52, pad 0.62 × 0.82) — server read-back PASS.

### 2.3 C4, C13, C17, C10
- **C17 removed** (former AMS1117 stability capacitor; TPS82130 ceramic requirements are met by C19/C20).
- **C4 discrepancy documented:** the approval text says “keep C4 as an input bulk capacitor”, but in the schematic C4 is on **+3.3 V** (was at the AMS1117 output). In B6 it remains on +3.3 V = **bulk on the buck output**; it is not an input capacitor and does **not** replace the ceramic Cin C18. Owner may decide whether a 5 V input bulk is wanted (the 5 V rail already has C2, C7 220 µF and C10 100 µF).
- **C13** kept (local ESP-12F reservoir). **C10 unchanged** (value and nets); DFPlayer ripple verification OPEN / NOT PERFORMED.

### 2.4 Soft start and inrush (CALCULATED)
TI Eq. 7: \(t_{SS} = C_{SS}\cdot 1.25\,V / I_{SS}\), \(I_{SS}\) = 2.1–2.8 µA → **1.40 … 2.06 ms (1.65 ms typ)**. Inrush into total +3.3 V capacitance: \(I = C\,V/t_{SS}\) ≈ 0.39 … 0.71 A plus load — below the 3 A rating/current limit. (Earlier B6-evaluation figure 1.47–1.96 ms ignored the ±5 % C21 tolerance.)

### 2.5 Light load, noise, thermal (CALCULATED / NOT PERFORMED)
PSM below ≈ 0.28 A; burst frequency ≈ 0.36 MHz @ 50 mA, ≈ 0.86 MHz @ 0.12 A — above audio band. Thermal: ≈ 5 °C rise at 0.35 A (θJA 58.2 °C/W, EVM copper). Ripple, PSM behaviour, load transient, EMI near ESP/DFPlayer/audio: **NOT PERFORMED**.

## 3. Power-up and PG → ESP EN sequencing
Sources: TI SLVSCY5F §6.1 (PG sink abs. max 10 mA), §6.3 (PG pull-up rail < 6 V), §6.5 (PG thresholds rising 92/95/99 %, falling 87/90/94 % of nominal; VOL ≤ 0.3 V at 2 mA), §7.4.4 (“PG … specified to sink up to 2 mA”; Table 7-1: PG low in UVLO for 0.7 V < VIN < VUVLO, high-Z for VIN < 0.7 V); Espressif ESP8266 HW Design Guidelines §1.4.2 (CHIP_EN must not float; activate after rails stable via RC; reboot when CHIP_EN < 0.6 V for ≥ 200 µs); ESP8266EX datasheet (VIL ≤ 0.25 VIO, VIH ≥ 0.75 VIO).

Circuit (Sheet_2): U3 PG → net **EN** (ESP-12F pin 3) directly; pull-up **R3 ∥ RN1 element 2 = 10 k ∥ 10 k = 5 kΩ to +3.3 V** (not 5 V — verified in netlist); **EN → R28 2.7 kΩ 1 % → C22 100 nF X7R → GND**; existing EN push-button (27) and header BUTTON2 pin 2 unchanged.

### 3.1 Design change vs the evaluation proposal (please review)
The first implementation used R28 = 330 Ω **in series with PG** and C22 directly on EN. Checking the PG sink current showed that when PG asserts with C22 charged, the discharge peak would be ≈ 6.8–9.9 mA: within the 10 mA absolute maximum but **above TI's specified 2 mA**. With the 5 kΩ pull-up that must be kept (duplicate pull-ups unchanged), R28 cannot be raised in that position without lifting the static EN-low level above 0.6 V. R28 was therefore moved **in series with C22** (value 2.7 kΩ). 100 nF still sits between EN and GND (through R28).

### 3.2 Checks (CALCULATED, worst case: pull-up 4.75–5.25 kΩ, R28 ±1 %, C22 100 nF −10 % tol and up to −15 % DC bias [ASSUMPTION – no Yageo curve], +3.3 V = 3.216–3.442 V)
| Check | Result | Criterion |
|---|---|---|
| PG static sink while held low | ≤ 0.72 mA | ≤ 2 mA (TI) ✔ |
| EN level while PG low | ≤ 0.11 V (R_on ≤ 150 Ω from VOL ≤ 0.3 V @ 2 mA) | < 0.6 V reset level and ≤ 0.25 VIO ✔ |
| PG peak when it asserts (C22 at ≤ 3.442 V via R28 + pull-up at ≤ 94 % rail) | ≤ 1.97 mA | ≤ 2 mA ✔ (margin small; R_on adds margin) |
| PG pull-up rail | +3.3 V | < 6 V ✔ |
| ESP held in reset until rail valid | PG high-Z only above 92–99 % of nominal (2.96–3.41 V) | rail inside 2.5–3.6 V ✔ |
| EN rise after PG release | step to 34–36 % of rail, then τ = 0.57–0.88 ms; reaches VIH (0.75 VIO) after **0.53–0.85 ms** (0.73 typ) | monotonic ✔ |
| C22 discharge through R28 when PG/button pulls EN low | τ ≈ 0.20–0.32 ms | — |
| Latch possibility | none by topology: PG depends only on VOUT; ESP EN does not feed back to U3 (U3 EN = VIN) | ✔ |

Sequence at power-up: +5 V rises → U3 starts at VIN 2.8–3.0 V (UVLO), PG held low (EN ≈ 0 V; for VIN < 0.7 V PG is high-Z but the pull-up rail is then ≈ 0 V) → VOUT ramps in ≈ 1.4–2.1 ms → PG releases at ≥ 92 % → EN crosses VIH ≈ 0.5–0.85 ms later → ESP boots with GPIO0/2/15 straps unchanged.

Trade-offs / residual risks (OPEN):
- At PG release EN steps to ≈ 34–36 % of the rail (above VIL max 25 %) before rising; it is monotonic and the rail is already valid (PG), so the RC adds delay but not a clean “low-start”. With a 10 kΩ pull-up (would require removing a duplicate pull-up — separate proposal) the step would fall to ≈ 21 % < VIL.
- Brown-out reset: PG falls below 87–94 % → EN low immediately. Espressif requires < 0.6 V for ≥ 200 µs for a reboot; a very short dip could give a shorter PG pulse (TI gives no PG deglitch spec) → **NOT PERFORMED** brown-out test.
- Reset-loop risk: a load step must pull VOUT down ≥ 193 mV (worst case) to trigger PG. ESP Wi-Fi calibration/TX current steps with ≥ 30 µF ceramic + 200 µF bulk are expected to stay well below this, but **load-transient measurement NOT PERFORMED**. A weak adapter dropping VIN to UVLO would also reset — test with the intended adapter.

## 4. RN1 / RN2 resistor arrays
### 4.1 Part (VERIFIED, `datasheets/Yageo_YC_TC_group.pdf` V.11)
Yageo **YC164-JR-0710KL**: 4 × 10 kΩ ±5 %, convex, **isolated** (Fig. 11: four independent elements, no common terminal), 3.20 ± 0.15 × 1.60 ± 0.15 mm, pitch 0.80 mm, 1/16 W per element at 70 °C, 50 V. LCSC C107374. Dissipation per element \(3.44^2/10\,k\Omega\) ≈ 1.2 mW (< 2 % of rating). Tolerance/TCR class equals the replaced QR1206J (±5 %).

### 4.2 Footprint `RES-ARRAY_YAGEO_YC164_ISO4` (uuid bdbfb6cf37c742dd8af0e8e8fb576b3b) — VERIFIED by server read-back
Yageo Mounting guide (`datasheets/Yageo_R_mount_guide.pdf`) Fig. 5 / Table 3 (YC/TC164): A (row gap) 0.80 ± 0.10, B (pad width) 0.45 ± 0.05, F (overall) 2.60 ± 0.20, P (pitch) 0.80 ± 0.05 → pads 0.45 × 0.90 at x = ±0.40/±1.20, rows y = ±0.85 (c-c 1.70), land 2.85 × 2.60. Mask/paste: EasyEDA default expansion (mask +0.05 mm per side, paste 1:1) — fabricator rules **OPEN** (no fabricator selected). LCSC land rejected: outer pads 0.65 mm wide (outside 0.45 ± 0.05).

### 4.3 Pin mapping (VERIFIED)
Yageo Fig. 11 numbering: pads 1–4 along one long side, 5–8 along the other, **element k = pin k ↔ pin k+4** (pads face-to-face). Footprint pads 1–4 bottom row L→R, 5–8 top row L→R (face-to-face pairs 1–5, 2–6, 3–7, 4–8). Schematic symbol: left pins 1–4 named 1A–4A, right pins 5–8 named 1B–4B. Note: the LCSC symbol pairs 1–8, 2–7 … (different numbering convention) and is **not** used.

| Replaced | Nets | Array element (pins) | Netlist result |
|---|---|---|---|
| R6 | RESET – +3.3V | RN1 e1 (1/5) | PASS |
| R19 | EN – +3.3V | RN1 e2 (2/6) | PASS |
| R13 | GPIO16 – +3.3V | RN1 e3 (3/7) | PASS |
| R12 | GPIO13 – +3.3V | RN1 e4 (4/8) | PASS |
| R15 | FLASH (GPIO0) – +3.3V | RN2 e1 (1/5) | PASS |
| R17 | GPIO2 – +3.3V | RN2 e2 (2/6) | PASS |
| R14 | GPIO2 – +3.3V | RN2 e3 (3/7) | PASS |
| R18 | GPIO15 – GND | RN2 e4 (4/8) | PASS |

Values unchanged (10 kΩ), duplicates kept: RESET = R2 ∥ RN1e1, EN = R3 ∥ RN1e2, GPIO2 = RN2e2 ∥ RN2e3 → 5 kΩ each, exactly as before.

### 4.4 PCB-area saving — recalculated (CALCULATED)
Method: courtyard = max(land, max-tolerance body) + uniform excess on every side, area = W × H, no shared courtyards.
- 1206 resistor: existing `R1206` land 4.40 × 1.90 mm (pads 1.2 × 1.9 at ±1.6 mm); body max 3.25 × 1.70 (Uni-Royal 1206: 3.10 ± 0.15 × 1.55 +0.15).
- YC164: land 2.85 × 2.60; body max 3.35 × 1.75.

| Courtyard excess per side | 1206 each | YC164 each | 8 × 1206 | 2 × YC164 | **Saving** |
|---|---|---|---|---|---|
| 0 (land/body envelope) | 8.36 mm² | 8.71 mm² | 66.9 | 17.4 | 49.5 mm² |
| **0.25 mm (IPC-7351 nominal density)** | 11.76 | 11.94 | 94.1 | 23.9 | **70.2 mm²** |
| 0.5 mm (hand-assembly spacing) | 15.66 | 15.66 | 125.3 | 31.3 | 94.0 mm² |

The earlier “≈ 58 mm²” estimate (9.9 / 10.4 mm² per part) is superseded: placement area saving is **≈ 50–94 mm², 70 mm² at the stated 0.25 mm courtyard**. Routing area is not included (arrays need fan-out, see below) — real saving is only known after layout.

### 4.5 Placement / routing feasibility (PROPOSED desk check — layout NOT PERFORMED)
- RN1 nets RESET (ESP pin 1), EN (3), GPIO16 (4), GPIO13 (7) and +3.3 V (VCC pin 8) are all on the ESP-12F left pin column (2.0 mm pitch) → RN1 beside that column, signal row toward the module, +3.3 V row tied together outside the pad row.
- RN2 nets GPIO15 (10), GPIO2 (11), GPIO0/FLASH (12) and GND (9) are on the right column; RN2 pin 8 (GND) next to ESP GND pin 9; +3.3 V for pins 5–7 needs a short trace/via from the 3.3 V rail.
- Pad gap inside a row is 0.35 mm → no trace between pads; fan out away from the array (0.2 mm tracks). GPIO2 elements 2/3 are adjacent and can be strapped. RN2 has +3.3 V (pin 7) next to GND (pin 8) at 0.35 mm — acceptable at 3.3 V, needs paste/stencil check against solder bridging.
- Not a reason to move the arrays far from the pins: GPIO0/2/15 strap and EN/RESET resistors should stay short to the module.

## 5. BOM completion
| Ref | Value / package | MPN | Status |
|---|---|---|---|
| R7 (Q1 base, GPIO15 → buzzer) | 1 kΩ 1 % 1206 1/4 W | Uni-Royal 1206W4F1001T5E (LCSC C4410) | VERIFIED (part-number decode, dimensions, ratings vs `datasheets/UniRoyal_chip_resistor_0603WAF.pdf`; LCSC catalogue) |
| R8 (POWER1 LED, 5 V) | 1 kΩ 1 % 1206 1/4 W | Uni-Royal 1206W4F1001T5E (C4410) | VERIFIED; power \((5-2)^2/1\,k\Omega\) ≈ 9 mW |
| R12, R13, R14 | — | now RN1 e4, RN1 e3, RN2 e3 (YC164-JR-0710KL) | VERIFIED |
R7/R8 tolerance tightened 5 %→1 % class (was unspecified), nominal unchanged. Existing `R1206` land (pads ±1.0…±2.2 mm, 1.9 mm wide) fits the Uni-Royal 1206 terminals (A = 0.45 ± 0.20) — CALCULATED; Uni-Royal publishes no land pattern in this datasheet.
Availability notes (LCSC at query): C22/C16 Yageo CC0603KRX7R9BB104 stock 0 → OPEN; all other new parts in stock.

## 6. Footprints used in B6 (all custom, personal EasyEDA library, server read-back PASS)
| Footprint | Source drawing | Key dims | Open points |
|---|---|---|---|
| USIP-8_TI_SIL0008D_TPS82130 | TI SLVSCY5F p.21–23 (SIL0008D) | pitch 0.65, columns 2.1 mm c-c, mask openings 0.5 × 0.4, EP 1.1 × 1.9 = pad 3 (GND) | EP paste split 2 × 1.04 × 0.85; thermal vias Ø0.2; 0.15 mm pad-to-EP copper gap vs fab — OPEN |
| RES-ARRAY_YAGEO_YC164_ISO4 | Yageo mounting guide Fig. 5 / Table 3 | see §4.2 | mask/paste vs fab — OPEN |
| C1206_SAMSUNG_REFLOW | Samsung MLCC land (3216) | gap 1.8, pad 0.95 × 1.7 | — |
| C0603_SAMSUNG_REFLOW | Samsung MLCC land (1608) | gap 0.52, pad 0.62 × 0.82 | — |
| R0603_UNIROYAL | Uni-Royal 0603 | gap 0.9, pad 0.65 × 0.8 | — |
Server copies: `12_revB6/footprint_*_server_copy.json`. U3 pin electrical types are “undefined” in the hand-drawn symbol (EasyEDA API did not accept pin-type edits) — cosmetic, OPEN.

## 7. ERC / connectivity results (schematic only)
- EasyEDA project netlist export (both sheets merged, net labels global): `revB6_project.net`.
- Rule-based connectivity check: **30 / 30 PASS** (`connectivity_checks_revB6.json`) — every retained pin keeps its revB5a net; removed parts absent; RN elements reproduce the removed resistors exactly; U3 pins, divider, SS, Cin/Cout, PG→EN, EN RC, pull-ups to +3.3 V only, C4/C13/C10 unchanged, no new single-pin nets (pre-existing: ESP8266MOD, GPI10, I2C).
- Netlist diffs: `netlist_diff_revB5a_to_revB6.txt`, `netlist_diff_original_to_revB6.txt`.
- Sheet check (`sch_check_summary_revB6.json`): Sheet_2 — 0 unconnected pins, 0 problems apart from title-frame overlap notices. Sheet_1 — pre-existing cosmetic items only (text overlaps, dangling stub wires, 12 pins reported by the helper as wire-unconnected that are connected by net flags in EasyEDA's own netlist; same nets as B5a).
- Originals: original schematic `a2c6d633…` and PCB `d849f4c4…` canonical SHA-256 identical to the pre-change snapshot (`originals_check_after_revB6.json`). The original PCB tab shows EasyEDA's “modified” marker although its content equals the snapshot — **do not save that tab**.

## 8. Remaining physical validation (all NOT PERFORMED)
1. TPS82130 VOUT at no load / 50 mA / 350 mA / peak, VIN 4.75–5.25 V (expect 3.22–3.44 V).
2. Output ripple and PSM ripple at ESP idle and Wi-Fi TX; ESP supply ripple < 80 mV (11n) / 120 mV (11b) per Espressif.
3. Load transient (ESP TX bursts): VOUT dip must stay < ≈ 190 mV to avoid PG reset; check no reset loop at boot with the intended adapter.
4. Power-up scope capture: +5 V, +3.3 V, PG, EN — EN must stay < 0.6 V until PG releases; monotonic rise; boot straps (GPIO0/2/15) read correctly.
5. Brown-out / slow-ramp / hot-plug tests: clean reboot (EN < 0.6 V ≥ 200 µs) and no hang.
6. Thermal at maximum load and enclosure ambient (U3, C18–C20 X5R ≤ 85 °C).
7. EMI/audio: buck noise into DFPlayer/amp/speaker path and ESP RF.
8. C10 DFPlayer 5 V ripple (unchanged OPEN item).
9. Solder/assembly: U3 EP voiding, YC164 bridging, 1206/0603 custom lands with the chosen fabricator's stencil.
10. NodeMCU field-unit items remain separate (backup still waiting for owner's physical COM7 identification).

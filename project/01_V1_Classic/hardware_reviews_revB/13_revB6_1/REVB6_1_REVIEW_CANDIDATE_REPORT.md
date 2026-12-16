# Rev B6.1 — corrected review candidate (EN reset network rework)

Date: 2026-12-04 · Branch `v1-stabilize` (Rev B6 commit `c3d6d27` kept as history) · EasyEDA working copy `Dfplayer_Athan_V1_revB`: Sheet_1 `cb058f48a0ce438184a6d0da95785d86`, Sheet_2 `cc2394f9f8cb4bc7af1df2ea44080daf`.
Labels: **VERIFIED** = manufacturer documentation only · **CALCULATED** = desk calculation · **PROPOSED** = needs owner decision · **NOT PERFORMED** = physical test not executed.
Not approved for PCB layout, routing, ordering or fabrication. Schematic/connectivity checks are not hardware validation.

![Sheet 2](Schematic_revB6_1_page2.png)

## 1. Why Rev B6 EN network was rejected
In Rev B6, PG drove EN directly and C22 sat behind R28 (2.7 kΩ). At PG release EN stepped to ≈ 34–36 % of the rail (≈ 1.16 V), i.e. above the ESP8266 guaranteed-LOW level (VIL ≤ 0.25·VIO) before the RC rise — an undefined-logic interval. Owner rejected it (correctly).

## 2. Requirements and reference data (VERIFIED)
| Source | Data used |
|---|---|
| ESP8266EX datasheet (Espressif, `datasheets/Espressif_ESP8266EX_datasheet.pdf`) | VIL ≤ 0.25·VIO, VIH ≥ 0.75·VIO, VDD 2.5–3.6 V |
| ESP8266 HW Design Guidelines §1.4.2 | CHIP_EN must not float; activate after rails are stable (RC delay); chip reboots when CHIP_EN < 0.6 V for ≥ 200 µs |
| TI TPS82130 SLVSCY5F | PG open drain, “specified to sink up to 2 mA”, abs. max 10 mA; VOL ≤ 0.3 V @ 2 mA; PG rising 92/95/99 %, falling 87/90/94 % of VOUT; PG low for 0.7 V < VIN < UVLO, high-Z for VIN < 0.7 V; pull-up rail < 6 V |
| TI TPS3840 SNVSB03E (May 2026, `datasheets/TI_TPS3840.pdf`) | VDD 1.5–10 V; VIT− accuracy ±1.5 %, hysteresis 75–125 mV (≤3.0 V options); MR: VMR_L ≤ 0.6 V, VMR_H ≥ 0.7·VDD, internal 100 kΩ pull-up to VDD, min pulse tMR_PW 300 ns, MR→RESET 700 ns; open-drain VOL ≤ 0.2 V @ 2 mA (1.5 V < VDD < 5 V); VPOR 0.95 V; RESET pin current ≤ ±5 mA recommended, ±70 mA abs. max; tSTRT 100–350 µs; tD = −ln(0.36…0.26)·RCT(350–650 kΩ)·CCT + 50 µs; VDD slew ≤ 100 mV/µs; ≥ 0.1 µF at VDD recommended |
| onsemi NTJD4001N (evaluation only, `datasheets/onsemi_NTJD4001N.pdf`) | VGS(th) 0.8–1.5 V, RDS(on) ≤ 2.5 Ω @ 2.5 V, IGSS ≤ 1 µA @ ±10 V, SC-88 style 26 |

## 3. Options evaluated
| Option | Result | Reason |
|---|---|---|
| A1 – Rev B6 (PG on EN, R28 2.7 k in series with C22) | Rejected | release step 34–36 % VIO (> VIL) |
| A2 – PG via series R to EN, C22 directly on EN | Rejected | with the fixed 5 kΩ pull-up, EN low < 0.6 V needs R ≲ 0.5 kΩ, then C22 discharge into PG ≥ 6.7 mA (> 2 mA) |
| A3 – A1 + Schottky across R28 (fast charge path) | Rejected | start level ≤ VF (OK) but PG sink still ≈ 1.0 mA (50 % of 2 mA) and short PG pulses only partly discharge C22 (τ ≈ 1 ms) → EN can return through the undefined region without a full reset |
| B1 – dual NMOS inverter (PG → Q_a → Q_b on EN), C22 330 nF on EN | Rejected | PG sink ≈ 35 µA ✔, EN low ≈ 0.04 V ✔, but timing only from EN RC: 1.5–2.1 ms slow edge and partial C22 dips for PG pulses ≈ 5–50 µs (no hysteresis) |
| B2 – NMOS inverter + gate RC delay + EN→gate feedback (hysteresis) | Not selected | can work on paper, but depends on MOSFET Vth (0.6–1.6 V over temperature), gate leakage only specified at 10 V, 6+ passives — weak verifiability |
| C – 10 kΩ pull-up variant | Not possible without removing a duplicate pull-up (not allowed); a dedicated PG pull-up separate from EN is part of D | — |
| **D – PG → TPS3840DL30 MR, open-drain RESET → EN (selected)** | **Selected** | digital comparator output (no intermediate EN levels), specified thresholds, hysteresis, min. MR pulse 300 ns, programmable tD, PG sink ≈ 34 µA, independent rail monitor |

## 4. Implemented circuit (Sheet_2, CALCULATED values)
- **U4 TI TPS3840DL30DBVR** (LCSC C2862542, 2201 pcs at query): VDD = +3.3 V rail, **MR = U3 PG** (MR's internal 100 kΩ pull-up is the PG pull-up), **RESET (open drain) = EN** (ESP-12F pin 3), CT = **C23 1 nF C0G** (Samsung CL10C102JB8NNNC, C163508), **C24 100 nF** VDD bypass (Samsung CL10B104KB8NNNC, C1591).
- EN pull-up unchanged: R3 ∥ RN1 element 2 = 5 kΩ to +3.3 V (duplicates kept).
- **EN filter: EN → R28 1.0 kΩ 1 % (0603WAF1001T5E, C21190) → C22 10 nF X7R (CL10B103KB8NNNC, C1589) → GND.**
- U3 PG is connected only to U4 MR (not to U3 EN, not to EN).
- Footprint: LCSC `SOT-23-5_L3.0-W1.7-P0.95-LS2.8-BR` read back from the EasyEDA server: pads 1.10 × 0.60 mm, pitch 0.95 mm, rows 2.60 mm c-c, pins 4/5 opposite 3/1 — identical to TI DBV0005A example land (rotated 180°) → **VERIFIED**. Pin map 1 RESET, 2 VDD, 3 GND, 4 MR, 5 CT (TI Table 5-1).

### 4.1 Worst-case currents (CALCULATED; pull-up 4.75–5.25 kΩ, rail 3.216–3.442 V, R ±1 %)
| Quantity | Worst case | Limit | Margin |
|---|---|---|---|
| PG sink (PG low, MR pull-up 100 kΩ typ.) | **34 µA** (69 µA if RMR were only 50 kΩ — TI gives typ. only) | 2 mA specified | ≥ 29× (1.7 % of limit) |
| PG transient | none (PG drives only the MR input) | — | — |
| U4 RESET static sink (EN held low) | 0.72 mA | 5 mA recommended | 6.9× |
| U4 RESET peak at assertion (C22 via R28 + pull-up) | 4.20 mA | 5 mA recommended / 70 mA abs. max | 16 % / 17× |
| C22 discharge time constant during reset | 7.6–12.2 µs | ≪ tD min 340 µs | — |

### 4.2 EN levels (CALCULATED)
- **Reset asserted:** EN = U4 VOL ≤ 0.20 V (at ≤ 2 mA; actual ≤ 0.73 mA) → below 0.6 V (Espressif) and below 0.25·VIO = 0.80 V. Margin ≥ 0.40 V. *(TI specifies VOL for the under-voltage reset state; the MR-initiated reset uses the same output — not separately tabulated → bench check.)*
- **Release step:** EN jumps only by the R28/(Rpu + R28) divider: ≤ 22.7 % of VIO worst case (≤ 0.77 V), still below VIL (≥ 75 mV margin with the conservative assumption that C22 sits at 0.2 V; ≈ 19 % of VIO / ≈ 180 mV margin with U4 output modelled as ≤ 100 Ω).
- **Rise:** τ = (Rpu + R28)·C22 = 44–69 µs; EN reaches VIH (0.75·VIO) **50–83 µs** after release; time spent between VIL and VIH **48–76 µs**, monotonic (Rev B6: ≈ 0.5–0.9 ms starting above VIL; Espressif 10 k/100 nF reference ≈ 1.1 ms).
- No intermediate DC level is possible: U4 output is either ≤ 0.2 V or high-Z (digital comparator with hysteresis).

### 4.3 Timing (CALCULATED from TI equations)
- tD (C23 1 nF ±5 % C0G, RCT 350–650 kΩ): **0.34 – 0.97 ms** (0.67 ms typ.) ≥ 0.2 ms required (1.7× margin at minimum).
- Power-up: release = max(PG release, VDD > VIT+ plus tSTRT) + tD. Model corners: release at 1.73 / 2.48 / 3.40 ms after VIN reaches UVLO, EN at VIH 1.79 / 2.55 / 3.49 ms (fast / typ / slow) — `EN_timing_revB6_1.png`.
- U4 threshold vs rail: VIT− 2.955–3.045 V, VIT+ ≤ 3.170 V < rail min 3.216 V (46 mV, worst-case stack-up); a rail dip of ≥ 172 mV (worst case) is needed to trigger the U4 under-voltage reset (≈ 330 mV typical).

![EN timing](EN_timing_revB6_1.png)

### 4.4 Behaviour by scenario
| Scenario | Behaviour |
|---|---|
| Power-up | VIN 0→0.7 V: rail 0 V → EN 0 V. VIN 0.7 V→UVLO: PG low, rail 0 V. Rail 0→0.95 V: U4 output undefined (VPOR) but EN ≤ rail ≤ 0.95 V — ESP unpowered (< 2.5 V). Rail 0.95–1.5 V: output controlled low. Rail ≥ 1.5 V: EN ≤ 0.2 V guaranteed. Release only after PG high **and** VDD > VIT+, plus tD → EN rises cleanly. |
| PG asserts (VOUT < 87–94 %) | MR low ≥ 300 ns → RESET low within 0.7 µs; EN ≤ 0.2 V; C22 discharged via R28 in ≈ 10 µs. |
| PG releases | MR high (internal pull-up, < 10 µs at 100 kΩ·pin capacitance) → tD (≥ 0.34 ms) → RESET high-Z → EN rises ≤ 85 µs to VIH. |
| Brown-out (rail < VIT− for > 10 µs at 5 % overdrive, or any PG low ≥ 300 ns) | full reset, released only tD after recovery; example in plot: 40 µs dip → EN < 0.6 V for 0.38 ms. |
| Power removal | PG and/or VIT− assert while rail ≥ 2.8 V; reset held down to VDD ≈ 1.5 V (spec), 0.95 V (VPOR). When VIN < 0.7 V PG becomes high-Z, but the U4 VDD comparator keeps reset asserted (closes the Rev B6 gap). |
| Repeated cycling | same sequence each time; TI note: if a fault clears before CT is fully discharged, the next tD is shorter (CT discharge time not specified) → NOT PERFORMED test. |
| Oscillation / latch / loop | U4 hysteresis 75–125 mV, no feedback from EN to U3 or U4 → no latch/oscillation by topology. Reset loop only if ESP start-up current dips the rail ≥ 171 mV (worst case) — load-transient test NOT PERFORMED. |
| EN button (27) / BUTTON2 header | unchanged: shorts EN to GND (manual reset, no tD stretch); C22 discharges through R28. |

## 5. TPS82130 output capacitance — complete set (VERIFIED data / CALCULATED totals)
| Ref | Manufacturer part | Nominal | Worst-case effective | Rating | Purpose |
|---|---|---|---|---|---|
| C19 | Samsung CL31A226KAHNNNE (C12891) | 22 µF | 15.03 µF (−10 % tol, −22.45 % DC bias @ 3.476 V, −2.1 % TCC 0–70 °C) | 25 V X5R 1206 | required ceramic Cout |
| C20 | Samsung CL31A226KAHNNNE (C12891) | 22 µF | 15.03 µF | 25 V X5R 1206 | required ceramic Cout |
| C4 | Nichicon UWT1C101MCL1GB (C340722) | 100 µF | 80 µF initial (−20 %); ≥ 60 µF end of life (±25 % endurance spec) | 16 V Al, φ6.3 | additional 3.3 V bulk |
| C13 | Nichicon UWT1C101MCL1GB (C340722) | 100 µF | 80 µF initial; ≥ 60 µF end of life | 16 V Al, φ6.3 | ESP-12F reservoir |
| C16 | Samsung CL10B104KB8NNNC (C1591) | 100 nF | 86.2 nF (−10 %, DC bias ≈ +1 %, TCC −4.2 %) | 50 V X7R 0603 | ESP VCC HF decoupling |
| C24 | Samsung CL10B104KB8NNNC (C1591) | 100 nF | 86.2 nF | 50 V X7R 0603 | U4 VDD bypass |
| **Total** | | **244.2 µF** | **190.2 µF** initial (150.2 µF end of life); ceramic only **30.07 µF ≥ 22 µF TI minimum** | | |
Maximum (for inrush): 289.2 µF (+10 % ceramics, +20 % electrolytics) → inside TI's “22 µF to more than 400 µF”. Capacitance inside plugged modules (ESP-12F, OLED, PCA9306 side) is not known and not included.

Start-up (inrush) current, \(I = C·V/t_{SS}\) with t_SS = 1.40–2.06 ms: **0.30 A (min) / 0.47 A (typ) / 0.71 A (max)**, plus the +3.3 V load during ramp (ESP held in reset; assumed ≤ 40 mA — not measured). Below the 3 A rating. C18 (Cin) stays CL31A226KAHNNNE, worst 11.6 µF at 5.25 V ≥ 10 µF. C4 does **not** replace C18 or C19/C20. C10, C13 unchanged.

## 6. Fabricator-rule review (assumed fabricator: JLCPCB — not yet formally selected by owner)
Source: jlcpcb.com/capabilities/pcb-capabilities, retrieved 2026-12-04 (`jlcpcb_capabilities.html`): SMD pad-to-pad (different nets) 0.15 mm; pad-to-track 0.10 mm; solder-mask bridge 0.10 mm (green, 1 oz); mask expansion 1:1 (LDI); via hole/diameter min 0.15/0.25 mm (preferred min hole 0.20 mm; 0.2–0.25 mm holes with < 0.45 mm diameter cost extra); via diameter ≥ hole + 0.10 (0.15 preferred); via-in-pad epoxy-filled/capped available; stencil 0.10/0.12/0.15 mm standard (search summary; not re-checked on the stencil page).

| Item (U3 SIL0008D footprint as built) | Value | JLC rule | Result |
|---|---|---|---|
| Signal pad metal / mask opening | 0.6 × 0.5 / 0.5 × 0.4 mm (TI solder-mask-defined) | min SMD pad 0.25 mm | ✔ |
| Pad-to-pad copper gap (0.65 pitch) | 0.15 mm | 0.15 mm (different nets) | ✔ **at limit** |
| Pad-to-EP copper gap | 0.15 mm | 0.15 mm | ✔ **at limit** |
| Mask web pad–pad / pad–EP | 0.25 mm | 0.10 mm | ✔ |
| EP paste | footprint: one 1.1 × 1.9 mm aperture (100 %) | TI: 2 × 1.04 × 0.85 mm (85 %, 0.125 mm stencil) | ✘ → **action: split EP paste to TI pattern at stencil/footprint stage; use 0.12 mm stencil (nearest standard)** |
| Thermal vias in EP | not in footprint | TI: Ø0.2 mm vias in EP | → **action: 2–3 vias, 0.20 mm hole / 0.35 mm pad (JLC extra-cost option) or 0.30/0.45 mm; tent/plug from bottom or use filled-capped via-in-pad to avoid solder wicking** |
| Other new footprints | YC164 gaps 0.35 mm, SOT-23-5 0.35 mm, 0603/1206 ≥ 0.5 mm | 0.15 mm | ✔ |
Conclusion: compliant with JLC standard rules (two gaps exactly at the 0.15 mm limit — confirm with JLC DFM at order). EP paste split and thermal vias remain **OPEN (action defined)** until layout/stencil generation. No fabricator approval implied.

## 7. U3 / U4 symbol electrical types
The hand-drawn U3 and U4 symbols have pin electrical type “undefined”: EasyEDA's `updateShape` for pin `configure.electric` returned no error but did not change the value. Cosmetic for netlist/BOM; EasyEDA ERC pin-type checks cannot use it. **OPEN (documented).**

## 8. BOM completion and MPN verification (`BOM_revB6_1.csv`)
Every LCSC code was read back from the LCSC/EasyEDA catalogue (MPN, manufacturer, package). Changes in B6.1:
- Corrected: R2/R3 MPN → QR1206J10K0P05Z (EVER OHMS); R11 manufacturer → RESI; ICSP1 MPN → 2.54-2*3P; SPIKER1 MPN → XH-2AW (BOOMELE).
- Added: C8 Samsung CL21B104KBCNNNC (C1711; footprint check OPEN); Q1 onsemi BC547BZL1G (datasheet: pins 1 C / 2 B / 3 E = symbol and footprint; bent-lead ammo 2.54 mm = footprint pitch; LCSC code OPEN).
- C16 and C22: stock-0 Yageo part replaced by Samsung (C1591 / C1589, high stock) → **C16/C22 OPEN item closed** (data and availability verified at query time).
- Still **OPEN / TBC**: C2, C7 (220 µF, criteria listed), BUZ1 (placeholder LCSC entry), BUTTON2 and OLED_I2C headers, U1 DFPlayer module, LCD1 module, R11 availability, F1 supplier, Q1 supplier code.

## 9. Connectivity / ERC (schematic only)
- EasyEDA project netlist (both sheets): `revB6_1_project.net`. **30 / 30 rule checks PASS** (`connectivity_checks_revB6_1.json`), including: all unchanged pins keep their connections vs Rev B6 and vs Rev B5a; RN1/RN2 reproduce the eight removed resistors; PG only to U4 MR; U4 RESET on EN; EN members exactly ESP-12F.3, R3, RN1.2, U4.1, R28, button 27, BUTTON2.2; pull-ups only to +3.3 V; C4/C13/C16/C10 unchanged; no new single-pin nets.
- Net-name note: EasyEDA renamed two auto-named nets (Q1_1 → BUZ1_1, Q1_2 → R7_1) after the Q1 MPN edit; members identical.
- Diffs: `netlist_diff_revB6_to_revB6_1.txt`, `netlist_diff_revB5a_to_revB6_1.txt`, `netlist_diff_original_to_revB6_1.txt`.
- Sheet check: Sheet_2 0 unconnected, 0 problems (apart from frame notices); Sheet_1 unchanged pre-existing cosmetic items (`sch_check_summary_revB6_1.json`).
- Originals: original schematic and PCB SHA-256 identical to the pre-change snapshot (`originals_check_after_revB6_1.json`); `main` / `v1.11.5` = `bff807e`.

## 10. Remaining physical validation (all NOT PERFORMED)
1. Scope: +5 V, +3.3 V, U3 PG, U4 RESET/EN at power-up (fast and slow adapter ramps): EN ≤ 0.2 V until release, single monotonic edge, release 0.4–1.3 ms after the rail is valid.
2. Brown-out: controlled dips (duration 1 µs…10 ms, depth to 2.8 V) — full reset ≥ 200 µs below 0.6 V each time, no partial resets, ESP boots normally.
3. Power removal / fast re-application (< 10 ms off) and 100× power cycling — boot every time (CT discharge caveat).
4. Load transient (ESP Wi-Fi calibration/TX): VOUT dip < 171 mV worst case (no reset loop).
5. VOUT, ripple, PSM behaviour, thermal, EMI near ESP/DFPlayer/audio (unchanged items).
6. EN noise immunity with external BUTTON2 wiring; decide whether R28/C22 filter stays populated.
7. C10 DFPlayer ripple (unchanged OPEN).
8. Assembly: U3 EP voiding with split stencil, YC164 bridging, SOT-23-5 U4.

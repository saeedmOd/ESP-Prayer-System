# Rev B6.1a — reset-circuit engineering addendum (TPS3840DL30)

Date: 2026-12-04 · Branch `v1-stabilize` · history kept: Rev B6 `c3d6d27`, Rev B6.1 `31e1bc1`.
Labels: **VERIFIED** = stated in manufacturer documentation · **CALCULATED** = desk calculation (assumptions named) · **PROPOSED** = needs owner decision · **NOT PERFORMED** = physical test not done.
Source: TI SNVSB03E (TPS3840, rev. May 2026) — §6.3 Recommended Operating Conditions, §6.5 Electrical Characteristics, §6.6 Timing Requirements, §7.3.2–7.3.3; TPS3840-Q1 SNVSBA1B gives the same values. TPS82130 SLVSCY5F. Espressif ESP8266 HW Design Guidelines §1.4.2.

**One schematic change in this addendum (B6.1a):** R28 and C22 (EN → 1 kΩ → 10 nF → GND) removed. EN is now driven only by U4 RESET and pulled up by R3 ∥ RN1 element 2. Everything else in Rev B6.1 is unchanged (TPS82130 circuit, U4/C23/C24, RN1/RN2, duplicate pull-ups, capacitor selections). Note: this supersedes the earlier Rev B6 instruction “100 nF from EN to GND”, which belonged to the rejected RC-delay design — please confirm.

![Sheet 2 Rev B6.1a](Schematic_revB6_1a_page2.png)

## 1. RESET output-low verification
What TI guarantees (VERIFIED, §6.5, TPS3840DL): **VOL ≤ 200 mV at IOUT(sink) = 2 mA, for 1.5 V < VDD < 5 V and VDD < VIT−** (the under-voltage reset state). VPOR ≤ 950 mV with VOL ≤ 0.2 V at only 5.6 µA. Open-drain leakage ≤ 90 nA. Separately, §6.3 Recommended Operating Conditions allows RESET pin current 0–±5 mA (abs. max ±70 mA). The 5 mA rating is an operating limit, **not** a VOL guarantee — VOL is only guaranteed at the 2 mA test point.
TI gives **no VOL limit for an MR-initiated reset (VDD > VIT+)**, nor for the VIT−…VIT+ hysteresis band.

RESET load (CALCULATED):
| Contribution | Rev B6.1 | Rev B6.1a |
|---|---|---|
| EN pull-up R3 ∥ RN1e2: 10 kΩ ±5 % each, ±200 ppm/°C over 0–70 °C → ≥ 4.707 kΩ; rail ≤ 3.476 V (PSM max) | ≤ 0.74 mA | ≤ 0.74 mA |
| C22 discharge through R28 (C22 at ≤ 3.442 V, R28 ≥ 990 Ω) | +3.48 mA peak (≈ 10 µs) → **4.2 mA total** | none |
| ESP-12F EN pin: no internal pull-up/capacitor in the Ai-Thinker module schematic; ESP8266 CHIP_EN input current not specified | small (assumed ≤ 1 µA) | same |
| Node capacitance (pin, trace; BUTTON2 cable if connected) | — | charge only, ≤ 0.35 nC for 100 pF |
| **Worst-case static sink** | | **≤ 0.74 mA = 37 % of the 2 mA test current** |

Result:
- Rev B6.1 (4.2 mA peak) was **not** covered by any TI VOL specification → fixed by removing R28/C22 (B6.1a).
- **Under-voltage reset state (1.5 V < VDD < VIT−): EN ≤ 0.2 V is datasheet-guaranteed** (load ≤ 0.74 mA < 2 mA). Margin to Espressif's 0.6 V: ≥ 0.4 V; to VIL = 0.25·VIO (≥ 0.80 V): ≥ 0.6 V. **VERIFIED + CALCULATED.**
- **MR-initiated reset (VDD > VIT+) and hysteresis band: not datasheet-guaranteed.** Supporting evidence only (not a guarantee): the same family's TPS3840PH is specified VOL ≤ 200 mV at 2 mA and 5 mA with VDD > VIT+, and the pull-down gate drive comes from VDD, which is higher in the MR state than in the tested state. → **OPEN:** written TI confirmation (E2E/FAE) and a bench measurement of VOL at 0.74 mA in the MR state over temperature.
- EN release (no capacitor): τ ≈ 5.25 kΩ × 30 pF → VIH reached in ≈ 0.22 µs; no release step, no slow RC edge. **CALCULATED** (node capacitance assumed 30 pF).
- Fallbacks if TI cannot confirm: (a) discrete NMOS buffer (two stages, e.g. onsemi NTJD4001N, RDS(on) ≤ 2.5 Ω at VGS 2.5 V guaranteed) so that EN-low is guaranteed by the MOSFET specification and U4 sinks ≤ 35 µA; (b) **separate proposal, not implemented:** remove one duplicate EN pull-up (10 kΩ, 0.37 mA). Neither is needed if TI confirms.

## 2. MR pulse-width clarification (correction)
The Rev B6.1 statement “any PG pulse ≥ 300 ns triggers a complete reset” is **withdrawn**.
- VERIFIED (§6.6): tMR_PW = 300 ns, tMR_RES (MR low → RESET) = 700 ns, tGI_VIT− = 10 µs and tD(CT open) = 50 µs are all **typical values only — no minimum or maximum**. §7.3.3 text says a pulse “longer than tMR_RES” asserts reset (i.e. 700 ns typical) — TI's own text is not consistent with the 300 ns table entry. The Q1 data sheet only says MR has “built-in glitch immunity” (not quantified).
- Guaranteed MR parameters are levels only: VMR_L ≤ 0.6 V, VMR_H ≥ 0.7·VDD (VERIFIED). Our levels: PG low ≤ 5 mV at the ≈ 35 µA MR pull-up current (PG VOL ≤ 0.3 V at 2 mA ⇒ ≤ 150 Ω), PG released ≥ VDD − 40 mV (PG leakage ≤ 400 nA × 100 kΩ typ.). **CALCULATED** — level margins are large.
- RMR = 100 kΩ is typical only; PG sink stays ≤ 0.35 mA even if RMR were 10 kΩ.
- **Conservative design target (PROPOSED): treat only MR-low pulses ≥ 10 µs as guaranteed to reset** (≈ 14× the typical tMR_RES, 33× the typical tMR_PW). No TI guarantee exists for any width; TI confirmation is requested (OPEN).
- Can real PG pulses be shorter than 10 µs? PG falls only when VOUT drops below 87–94 % of nominal, i.e. ≥ 193 mV below the worst-case 3.2165 V. With ≥ 190 µF effective output capacitance and an estimated maximum +3.3 V load of 0.6 A (ASSUMPTION), even with zero regulator current that takes ≥ 61 µs, and the events that cause it (input loss, UVLO, thermal shutdown, short) last far longer. **CALCULATED.** TI specifies no PG deglitch for the TPS82130 (OPEN).
- The remaining short-pulse risk is a **spurious** PG/MR low from coupled noise (PG/MR is a 100 kΩ node next to a switching module), not a missed reset. Layout rule: short PG→MR trace, away from the TPS82130 switch area, ground-guarded; no filter capacitor on MR (it would load PG and RMR has no min spec). Independent path: the U4 VDD comparator asserts within tP_HL ≤ 30 µs (**maximum specified**, VDD stepped to VIT− −10 %).

## 3. CT (C23 = 1 nF C0G ±5 %, Samsung CL10C102JB8NNNC) and start-up timing
TI eq. 6/7 (VERIFIED form): tD,min = −ln(0.36)·RCT,min·CCT,min + tD(no cap,min); tD,max = −ln(0.26)·RCT,max·CCT,max + tD(no cap,max); RCT = 350/500/650 kΩ (min/typ/max specified). tD(no cap) is given only as 50 µs typical → assumed 0 (min) and 100 µs (max, 2× typ) — **ASSUMPTION**. C0G: DC-bias and temperature change ≈ 0 (Samsung data).

| Quantity | Min | Typ | Max | Basis |
|---|---|---|---|---|
| tSTRT (start-up delay, CT open) | 0.100 ms | 0.220 ms | 0.350 ms | VERIFIED (min/max specified) |
| tD with C23 (programmable delay) | 0.340 ms | 0.669 ms | 1.019 ms | CALCULATED (max includes assumed tD(no cap)) |
| Power-up reset after VDD > VIT+ (tSTRT + tD) | 0.440 ms | 0.889 ms | 1.369 ms | CALCULATED |
| Release after MR (PG) deassertion (tMR_tD = tD) | 0.340 ms | 0.669 ms | 1.019 ms | CALCULATED |
| EN release after VIN reaches UVLO (soft start 1.40/1.65/2.06 ms, 55 µs start delay typ.) | 1.73 ms | 2.48 ms | 3.46 ms | CALCULATED |
| EN held low while ESP VDD ≥ 2.5 V | 0.66 ms | 1.19 ms | 1.80 ms | CALCULATED |
| EN held low after the rail has finished its ramp | 0.27 ms | 0.78 ms | 1.34 ms | CALCULATED |
ESP8266 requirement (Espressif §1.4.2): CHIP_EN < 0.6 V for ≥ 200 µs to reboot, enabled after the rails are stable. Minimum reset after any fault clears = tD,min = 0.340 ms ≥ 0.2 ms (1.7×), and EN is released only ≥ 0.27 ms after the rail is in regulation. **CALCULATED — meets the requirement with the stated assumptions.** Caveat (VERIFIED, §7.3.2): if a fault clears before CT has discharged, the next tD is shorter; CT discharge time is not specified → very short faults are not covered (OPEN / NOT PERFORMED).

## 4. Supervisor threshold and hysteresis margin (TPS3840DL30 kept)
VERIFIED: VIT− = 3.0 V ±1.5 % over −40…125 °C → **2.955–3.045 V**; VHYS = 75–125 mV → VIT+ = **3.030–3.170 V**; glitch immunity 10 µs typ. at 5 % overdrive (typical only).
CALCULATED, rail: VOUT 3.2165–3.4424 V (PWM, 1 % divider, VFB 785–815 mV) and ≤ 3.476 V (PSM); resistor TCR effect ≈ ±0.01 %.
| Margin | Worst case | Typical | Meaning |
|---|---|---|---|
| Rail min − VIT+ max | **46 mV** | 228 mV | only needed for the supervisor to **release** at start-up; DC stack-up, met |
| Rail min − VIT− max | **172 mV** | 328 mV | dip needed to cause an **unwanted reset** in operation |
| Rail min − PG falling max (94 %) | ≈ 193 mV | ≈ 333 mV | dip needed to trip PG/MR |
Disturbances (CALCULATED / TI typical data, not guaranteed):
- PWM ripple: ΔIL = 0.56 A (1 µH internal, 2 MHz) → ≈ 1.2 mV on 30 µF ceramic plus ESR ≈ < 5 mV. PSM: TI Fig. 8-20 shows ≈ 15–20 mV p-p with one 22 µF (ours has 2 × 22 µF + 200 µF bulk). PSM also raises VOUT (VFB ≤ 0.823 V), which increases the margin.
- Wi-Fi TX/calibration steps (≤ ~0.5 A, ASSUMPTION): TI Fig. 8-21 shows ≈ 25–30 mV for a 0 → 3 A step at 1 A/µs (TI example, 22 µF) → expected ≪ 50 mV here.
- DFPlayer: supplied from +5 V, not +3.3 V; it only affects the buck input. Regulation holds while VIN ≥ ≈ 3.54 V (VOUT max + 0.6 A × 0.16 Ω dropout) → ≥ 1.2 V headroom from a 4.75 V adapter minimum.
- Temperature: included in TI's ±1.5 % VIT− and VFB limits.
Conclusion: expected disturbances (≤ ~50 mV) are well below the 171 mV worst-case margin (> 3×). An unwanted reset needs a real supply fault or a 5 V adapter sagging below ≈ 3.5 V. **No threshold change needed**; also no better-stocked alternative (LCSC at query: DL29 0 pcs, DL27 1 pc). Load-transient and ripple measurements remain **NOT PERFORMED**.

## 5. Power-up and power-removal behaviour (CALCULATED from TI/ESP data)
Validity regions of the U4 output (VERIFIED): **VDD < 0.95 V (VPOR): output undefined — no reset guarantee.** 0.95 V ≤ VDD < 1.5 V: “controlled state”, VOL only specified at 5.6 µA (our pull-up needs 0.19–0.30 mA) — **not guaranteed ≤ 0.2 V**. 1.5 V ≤ VDD < VIT−: VOL ≤ 0.2 V guaranteed. VDD ≥ VIT− with reset still asserted (hysteresis band or MR low): VOL not tabulated (OPEN, §1). Physical bound in every region: EN ≤ VDD, because all EN pull-ups go to the same +3.3 V rail; ESP needs VDD ≥ 2.5 V to operate.
| Case | Sequence |
|---|---|
| 5 V connected | VIN < 0.7 V: rail 0. 0.7 V–UVLO (2.8–3.0 V): PG low, buck off. Buck soft-starts; rail < 0.95 V: EN ≤ rail (undefined output); 0.95–1.5 V: EN ≤ rail; ≥ 1.5 V: EN ≤ 0.2 V guaranteed until VIT−. Release = max(VIT+ crossing + tSTRT, PG release) + tD → 1.73–3.46 ms after UVLO. Rail slew ≈ 2.4 mV/µs ≪ TI's 100 mV/µs condition. |
| 5 V disconnected | Buck holds 3.3 V until VIN ≈ 3.5 V, then follows VIN (dropout 0.16 Ω). PG trips at 87–94 % (MR path, typ. sub-µs) and/or VDD < VIT− (≤ 30 µs specified). EN ≤ 0.2 V guaranteed down to VDD = 1.5 V; below that only EN ≤ VDD (no guarantee claimed); ESP is already below 2.5 V. |
| Slow collapse | Same as above; slow slopes are within TI's test conditions. |
| Fast collapse | With ≥ 190 µF and ≤ 0.6 A load the fastest collapse is ≈ 3.2 mV/µs (≪ 100 mV/µs). A hard short is faster: ESP may lose power before EN is pulled low; on recovery the full power-up sequence applies. |
| Rapid cycling | Rail stays above VIT− and PG threshold → no reset, ESP keeps running (correct). Rail dips below VIT− but stays ≥ 1.5 V → reset, released tD after recovery, but tD can be shorter if CT has not discharged (TI caution; not specified) → OPEN / NOT PERFORMED. Rail falls below 1.5 V / VPOR → full restart with tSTRT + tD. TPS82130 discharges SS/TR in UVLO → fresh soft start (TI §7.4.2). |
| PG high-Z at shutdown (VIN < 0.7 V) | MR is then pulled to VDD, but the rail is already low: with the buck off, VOUT can stay above VIN only by its own charge and falls with the load; the U4 VDD comparator keeps reset asserted while VIT− > VDD ≥ 0.95 V. PG high-Z therefore cannot release reset. Below VPOR the output is undefined (EN ≤ VDD). |

## 6. Connectivity (schematic only)
`revB6_1a_project.net`: **19 / 19 checks PASS** (`connectivity_checks_revB6_1a.json`). Diff to B6.1: EN −R28.1, GND −C22.2, net R28_2 removed; no other change. EN = {ESP-12F.3, R3.2, RN1.2, U4.1, button 27, BUTTON2.2}. Sheet_2: 0 unconnected, 0 problems. Originals unchanged (`originals_check_after_revB6_1a.json`).

## 7. Physical validation still required (NOT PERFORMED)
1. VOL of U4 RESET in MR-initiated reset at 0.74 mA, VDD 3.2–3.48 V, over temperature.
2. Scope: +5 V, +3.3 V, PG/MR, EN at power-up (fast and slow ramps), unplug, slow/fast collapse, 100× rapid cycling (incl. off-times 1–20 ms).
3. Injected PG/MR pulses (100 ns – 100 µs) to find the real detection threshold; check for spurious MR glitches during Wi-Fi TX and buck switching.
4. Load transient (Wi-Fi calibration/TX) and PSM ripple: dip ≤ 50 mV target, < 171 mV limit.
5. EN noise immunity with the external BUTTON2 wiring (no EN capacitor in B6.1a).

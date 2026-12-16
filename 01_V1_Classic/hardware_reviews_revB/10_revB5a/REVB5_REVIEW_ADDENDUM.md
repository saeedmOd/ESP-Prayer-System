# Rev B5 review addendum (rev B5a) — regulator comparison, C4/C10/C13 replacement, C17 land

**Classification: datasheet desk review and calculation only. NOT physical validation. No regulator change made to the schematic. No PCB routing/fabrication approved. All bench tests: NOT PERFORMED.**

## 1. C4 / C10 / C13 — active replacement for Nichicon UWX1C101MCL1GB (EOL)
| | **Nichicon UWT1C101MCL1GB** (BOM rev B5a) | Panasonic EEE-FK1C101P (alternate) | Nichicon UWX1C101MCL1GB (removed) |
|---|---|---|---|
| Lifecycle | "Mass Production" on Nichicon part page (`datasheets/nichicon_UWT1C101MCL1GB_page.html`) | Active per distributor listings (web search; Panasonic site not reachable from this PC) | EOL/obsolete (owner's finding) |
| C / V / tol. | 100 µF / 16 V / ±20 % | 100 µF / 16 V / ±20 % | 100 µF / 16 V |
| Size | φ6.3 × 5.4 mm; A 2.4, B 6.6, C 6.6, E 2.2 mm | φ6.3 × 5.8 mm (size code D) | φ6.3 × 5.4 |
| Temperature | −55 … +105 °C | −55 … +105 °C | −40 … +85 °C |
| Endurance | 1000 h at 105 °C | 2000 h at 105 °C | 2000 h at 85 °C |
| tan δ (120 Hz) | 0.20 | 0.16 | 0.16 |
| Ripple current | 60 mA rms (105 °C, 120 Hz) | 240 mA rms (105 °C, 100 kHz) | 86 mA rms (85 °C, 120 Hz) |
| Impedance @100 kHz | not specified | 0.36 Ω (20 °C) | not specified |
| Land pattern | Nichicon CAT.8100N φ6.3 standard chip: X 1.6, Y 3.5, a 1.9 mm → existing verified footprint `CAP-SMD_D6.3_NICHICON_CHIP_STD` | Panasonic land document (AL_landP_e.pdf) could not be downloaded → **not verified** | — |
| LCSC | C340722 (605 in stock at query time) | C128532 (830 in stock at query time) | C111600 |
| Sources | `datasheets/Nichicon_UWT.pdf` (CAT.8100 UWT), `datasheets/Nichicon_SMD_reflow_land.pdf` | `datasheets/Panasonic_FK_EEE_octopart.pdf` (Panasonic FK, Apr 2005, distributor-hosted), `datasheets/Panasonic_FK_series.pdf` (EEV-FK, Digi-Key copy) | `datasheets/Nichicon_UWX.pdf` |

**BOM decision (rev B5a): Nichicon UWT1C101MCL1GB** — the only candidate whose exact MPN, dimensions, active status **and** land pattern are all confirmed from manufacturer documents. Footprint unchanged; netlist unchanged.
Risks / follow-ups:
- Endurance 1000 h at 105 °C. Rule-of-thumb estimate (life doubles per 10 °C below rated, NOT a manufacturer guarantee): ≈ 64 000 h (≈ 7 years) at 45 °C, ≈ 23 000 h (≈ 2.6 years) at 60 °C continuous. The enclosure temperature is unknown (NOT MEASURED).
- Ripple rating is low (60 mA @120 Hz). C10 sits on the DFPlayer 5 V supply; its audio-frequency ripple current is unknown (NOT MEASURED).
- If either becomes a concern, Panasonic EEE-FK1C101P (2000 h, 240 mA, specified impedance) is the preferred upgrade once the Panasonic land-pattern document is obtained and checked (OPEN).
- If the AMS1117 is replaced by a buck regulator (§2), the role of C4/C13 changes (see §2 risks).

## 2. 3.3 V regulator — buck replacement study (no schematic change)
Load estimates (not measured): typical average 0.12 A; sustained Wi-Fi activity 0.25 A; worst continuous 0.35 A; peak capability ≥ 0.5 A per Espressif ESP8266 hardware design guidelines (power supply ≥ 500 mA). ESP8266EX datasheet: Tx 802.11b 170 mA typ.
Input: 5 V adapter rail (4.75–5.25 V nominal; D1 clamps 6.4–7.0 V onset, 9.2 V at 65 A).

| Criterion | **TI TPS82130SILR** (module) | TI TPS62162DSGR | TI TPS6282533DMQR | AMS1117-3.3 (present) |
|---|---|---|---|---|
| Input range (abs max) | 3–17 V (20 V) | 3–17 V (20 V) | 2.4–5.5 V (**6 V**) | ≤ 12 V (SK), 15 V (AMS) |
| Output | adjustable 0.9–6 V (needs divider) | **fixed 3.3 V** | **fixed 3.3 V** | fixed 3.3 V |
| Current rating | 3 A | 1 A (I_LIM ≥ 1.45 A) | 2 A | 1 A (0.9 A limit min) |
| Topology / f_sw | DCS-Control, 2 MHz, PSM at light load | DCS-Control, 2.25 MHz, PSM | DCS-Control, 2.2 MHz, PSM (A-version forced PWM) | linear |
| I_Q | 20 µA | 17 µA | 4 µA | 5–11 mA |
| Package | µSiL-8 3.0 × 2.8 × 1.5 mm, **inductor integrated** | WSON-8 2 × 2 mm + exposed pad | VSON-HR-6 1.5 × 1.5 mm | SOT-223 |
| External parts | C_in 10 µF, C_out 22 µF, FB divider (2 R), SS cap, PG pull-up (opt.) | C_in 10 µF, L 2.2 µH, C_out 22 µF (TI standard LC) | C_in 4.7 µF, L 0.47 µH, C_out 2 × 10–22 µF | C_in, C_out 22 µF Ta |
| η at 0.35 A (5 → 3.3 V, read from TI curves, ±2 %) | ≈ 93 % | ≈ 92 % | ≈ 95.5 % | ≈ 64 % |
| θJA (JEDEC) | 58.2 °C/W | 61.8 °C/W | 129.5 °C/W (71.4 on EVM) | 95 °C/W (SK) |
| PWM ripple estimate (22 µF ceramic) | ≈ 3 mV (ΔI_L ≈ 0.56 A) | ≈ 1.3 mV (ΔI_L ≈ 0.23 A) | ≈ 6 mV (ΔI_L ≈ 1.1 A) | — |
| 100 % mode / dropout at 4.63 V input | large margin | large margin (R_DS(on) HS ≤ 0.6 Ω) | large margin (26 mΩ) | **marginal** (1.33 V vs 1.3–1.35 V) |
| EMI | best of the three: shielded integrated inductor, smallest hot loop | external inductor — choose shielded part, tight loop | external inductor, highest ΔI_L | none (linear) |
| Hand assembly | µSiL pads, feasible with stencil | WSON with exposed pad | 1.5 mm VSON, difficult | easy |
| LCSC (query time) | C473914, 2996 in stock, ≈ US$1.94 | C40256, **7 in stock**, ≈ US$3.81 | C3189971, stock not reported | C165482 |
| Sources | `datasheets/TI_TPS82130.pdf` (SLVSCY5F, Jan 2023) | `datasheets/TI_TPS62162.pdf` (SLVSAM2E, May 2017) | `datasheets/TI_TPS62825.pdf` (SLVSEF9I, Mar 2024) | AMS DS1117, SK C165482 |

Losses and junction-temperature rise (η read from TI efficiency curves at V_IN = 5 V, V_OUT = 3.3 V; ΔT_J = P_loss·θJA JEDEC; desk estimate):

| Regulator | IOUT (A) | η | P_loss (W) | I_in from 5 V (A) | ΔT_J = P·θJA (°C) |
|---|---|---|---|---|---|
| TI TPS62162 (DSG WSON-8) | 0.12 | 88 % | 0.054 | 0.090 | 3.3 |
| TI TPS62162 (DSG WSON-8) | 0.25 | 91 % | 0.082 | 0.181 | 5.0 |
| TI TPS62162 (DSG WSON-8) | 0.35 | 92 % | 0.100 | 0.251 | 6.2 |
| TI TPS62162 (DSG WSON-8) | 0.50 | 91 % | 0.163 | 0.363 | 10.1 |
| TI TPS82130 (µSiL-8 module) | 0.12 | 91 % | 0.039 | 0.087 | 2.3 |
| TI TPS82130 (µSiL-8 module) | 0.25 | 92 % | 0.072 | 0.179 | 4.2 |
| TI TPS82130 (µSiL-8 module) | 0.35 | 93 % | 0.087 | 0.248 | 5.1 |
| TI TPS82130 (µSiL-8 module) | 0.50 | 94 % | 0.115 | 0.353 | 6.7 |
| TI TPS6282533 (VSON-HR-6) | 0.12 | 95 % | 0.021 | 0.083 | 2.7 |
| TI TPS6282533 (VSON-HR-6) | 0.25 | 96 % | 0.039 | 0.173 | 5.0 |
| TI TPS6282533 (VSON-HR-6) | 0.35 | 96 % | 0.054 | 0.242 | 7.0 |
| TI TPS6282533 (VSON-HR-6) | 0.50 | 96 % | 0.069 | 0.344 | 8.9 |
| AMS1117-3.3 (SOT-223) | 0.12 | 60 % | 0.259 | 0.131 | 24.6 |
| AMS1117-3.3 (SOT-223) | 0.25 | 63 % | 0.480 | 0.261 | 45.6 |
| AMS1117-3.3 (SOT-223) | 0.35 | 64 % | 0.650 | 0.361 | 61.8 |
| AMS1117-3.3 (SOT-223) | 0.50 | 65 % | 0.905 | 0.511 | 86.0 |

Transient response: all three TI parts use DCS-Control (fast load-step response stated by TI); the actual 3.3 V deviation for an ESP8266 Tx burst depends on C_out and layout and is **NOT PERFORMED** (no bench data). Output ripple values above are first-order PWM estimates; in power-save mode (light load) ripple is larger and burst frequency varies.

**Recommendation: TI TPS82130SILR**
- Survives the 9–12 V adapter fault case itself (17 V operating / 20 V abs max) — the TPS6282533 (6 V abs max) would be destroyed below the TVS clamp level.
- Integrated shielded inductor → fewer parts and the smallest switching loop near the ESP-12F antenna and audio path.
- Removes ~0.55 W of dissipation at the worst-case load (0.65 W → ≈ 0.09 W) and the dropout risk.
- Good current availability; 3 A rating leaves margin for later loads.
- Second choice: TPS62162DSGR (fixed 3.3 V, fewer passives on the feedback side) — but LCSC stock was only 7 pcs at query time and an external shielded 2.2 µH inductor is needed.

Risks / work before adopting (not done, needs approval):
1. Custom µSiL-8 footprint from TI's recommended land pattern (SIL0008C) and read-back verification.
2. FB divider for 3.3 V per TI equation and resistor tolerance budget; soft-start capacitor; PG usage.
3. Output capacitor network: TI recommends ceramic C_out; the existing C17 (Ta, ESR ≤ 2.3 Ω) and C4/C13 electrolytics would sit on the regulator output — check against TI's allowed output-capacitance range and loop stability, or re-assign them.
4. Power-save-mode burst ripple at light load could couple into the DFPlayer audio ground — layout separation and a bench listening/noise check (NOT PERFORMED).
5. Layout: keep the switching node away from the ESP-12F antenna keep-out; solid ground under the module.

## 3. C17 — AVX TAJB226K016RNJ land pattern
Confirmed against the manufacturer source: Kyocera AVX *Tantalum and Niobium Technical Summary and Application Guidelines*, p.15, reflow pad dimensions, J-lead case B: PSL 4.00, PL 1.40, PS 1.20, PW 2.80 mm (`datasheets/AVX_TechSumAppGuide.pdf`). The custom footprint `CASE-B_3528-21_AVX_REFLOW` read back as PL 1.400, PW 2.800, PS 1.200, PSL 4.000 mm, pad 1 = anode — **VERIFIED BY DATASHEET**.
This does **not** validate regulator stability: the AMS1117 datasheet statement is qualitative, and the stability of the actual capacitor network remains unverified (load-step test NOT PERFORMED). If the regulator is replaced, C17's role must be re-evaluated (§2 risk 3).

## 4. Netlist / connectivity
Rev B5 → B5a: MPN change only on C4/C10/C13; Protel netlist (packages, values, nets) identical (`netlist_diff_revB5_to_revB5a.txt`). Original schematic and PCB unchanged (`originals_check_after_revB5a.json`).

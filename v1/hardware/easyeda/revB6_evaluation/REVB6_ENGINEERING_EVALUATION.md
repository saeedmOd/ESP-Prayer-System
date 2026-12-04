# Rev B6 evaluation report — TPS82130, capacitors, resistor arrays (NO design changes)

Working copy: EasyEDA **Dfplayer_Athan_V1_revB**, sheet `cb058f48a0ce438184a6d0da95785d86` (rev B5a, unchanged in this step). Branch `v1-stabilize`.
Labels used: **VERIFIED** = checked against manufacturer documentation (no physical evidence) · **CALCULATED** = desk calculation from datasheet values/stated assumptions · **PROPOSED** = recommendation, not implemented · **NOT PERFORMED** = physical test/measurement not executed.
No schematic, BOM, PCB or existing-footprint change was made. One new personal-library footprint was prepared (TPS82130, approved scope).

---------------------------------------------------------------------------------------------------
## 1. TPS82130SILR — detailed design evaluation (source: TI SLVSCY5F, rev. Jan 2023, `datasheets/TI_TPS82130.pdf`)

### 1.1 Datasheet facts (VERIFIED)
| Item | Value | Section |
|---|---|---|
| VIN operating / abs max | 3–17 V / 20 V | 6.3, 6.1 |
| UVLO | rising 2.8–3.0 V, falling 2.6–2.8 V | 6.5 |
| VFB | 0.785–0.815 V (PWM); 0.785–0.823 V (PSM, COUT = 22 µF); 0.788–0.815 V (PSM, 2 × 22 µF, 0–85 °C) | 6.5 |
| Switching | DCS-Control, 2.0 MHz PWM, automatic PSM at light load; integrated 1 µH inductor | 6.5, 7.2, 7.3.1 |
| R_DS(on) HS / LS | 90–170 mΩ / 40–70 mΩ (VIN ≥ 6 V) | 6.5 |
| Current limit | 3.6–4.9 A (HS, VIN = 6 V) | 6.5 |
| IQ | 20 µA typ, 35 µA max | 6.5 |
| EN | VIH ≤ 0.9 V, VIL ≥ 0.45 V; internal 400 kΩ pull-down when disabled | 6.5, 7.4.1 |
| SS/TR | 2.1–2.8 µA source; C_SS = t_SS·I_SS / 1.25 V; floating = fastest start | 6.5, 8.2.1.2.4 |
| PG | open drain, high at > 95 % VOUT, low < 90 %; pull-up to < 6 V; leave open if unused | 7.4.4 |
| VOUT setting | VOUT = 0.8 V·(1 + R1/R2), R2 ≤ 100 kΩ | 8.2.1.2.2 |
| C_IN | low-ESR ceramic, ≥ 10 µF required (TI example: 10 µF 25 V X7R 1206, TDK C3216X7R1E106M160AE) | 8.2.1.2.3, Table 8-2 |
| C_OUT | low-ESR ceramic, 22 µF up to more than 400 µF; DC-bias derating must be considered; larger soft-start for larger C_OUT (TI example: 22 µF 10 V X7S 0805, TDK C2012X7S1A226M125AC) | 8.2.1.2.3 |
| Exposed pad | must be connected to GND and soldered | Table 5-1, Note 4 p.21 |
| θJA | 58.2 °C/W (JEDEC 51-5), 46.1 °C/W (TI EVM) | 6.4 |
| Package | SIL0008D µSiL, 2.7–2.9 × 2.9–3.1 × 1.53 max mm, pitch 0.65, pin 1 index top-left | p.21 |
| Pin-out | 1 EN, 2 VIN, 3 GND, 4/5 VOUT, 6 FB, 7 PG, 8 SS/TR, EP = GND | Table 5-1 |

### 1.2 Application circuit (PROPOSED values; CALCULATED checks)
| Ref (new) | Function | Proposed part | Basis |
|---|---|---|---|
| U_REG | TPS82130SILR (LCSC C473914) | — | owner-approved candidate |
| C_IN | VIN–GND at pins 2/3 | 10 µF 25 V X7R 1206 (TI-listed TDK C3216X7R1E106M160AE or equivalent) | TI ≥ 10 µF ceramic |
| C_OUT1, C_OUT2 | VOUT–GND at pins 4/5 | 2 × 22 µF 10 V (or 16 V) X7S/X7R 0805/1206 ceramic | TI ≥ 22 µF; 2 pcs to cover DC-bias loss and to use the tighter PSM VFB spec (2 × 22 µF) |
| R_FB1 / R_FB2 | divider | **316 kΩ / 100 kΩ, 1 %** | VOUT = 0.8·(1 + 3.16) = **3.328 V** (CALCULATED) |
| C_SS | SS/TR–GND | **3.3 nF C0G** (TI example value) | t_SS = 1.47–1.96 ms (1.65 typ) (CALCULATED) |
| EN | tie to VIN (or see §1.4) | — | EN ≤ VIN + 0.3 V |
| PG | to ESP-12F CHIP_EN (open drain, wired with existing EN pull-up) | — | sequencing, see §1.4 |

VOUT tolerance (CALCULATED, 1 % resistors, VFB limits): PWM 3.216–3.442 V; PSM worst 3.476 V (single 22 µF) → within ESP-12F VCC range 3.0–3.6 V and PCA9306 VREF1 ≤ VREF2 − 0.6 V. Divider current 7.9 µA.

### 1.3 Output capacitance and DC-bias derating
- Manufacturer DC-bias curves for the proposed MLCCs could **not** be retrieved (TDK product site returned HTTP 403; Murata data only via SimSurfing). → **OPEN**: obtain the manufacturer curve for the exact MLCC before freezing the BOM.
- CALCULATED with a stated **assumption** (not manufacturer data): 22 µF 0805 X7S/X7R at 3.3 V retains 50–80 % → 2 × 22 µF ≈ 22–35 µF effective ceramic, i.e. ≥ TI's 22 µF lower bound even at the pessimistic end. C_IN 10 µF at 5 V assumed ≥ 60 % → ≥ 6 µF ceramic, supported by the existing 5 V bulk (C2, C7 220 µF, C10, C8 100 nF).
- Existing capacitors on +3.3V if they remain: C17 22 µF Ta (ESR ≤ 2.3 Ω @100 kHz), C4 and C13 100 µF Al (UWT, no 100 kHz ESR data), C16 100 nF. Total nominal ≈ 44 + 22 + 200 + 0.1 ≈ 266 µF → inside TI's stated 22 … > 400 µF range (VERIFIED against the range statement only). TI asks for a longer soft start with large C_OUT: inrush at 266 µF and t_SS 1.47–1.96 ms ≈ 0.45–0.60 A plus load (CALCULATED), well below the 3.6 A current limit.
- Evaluation of keeping them as bulk (PROPOSED):
  - **C13** (100 µF at ESP-12F VCC): keep — local reservoir for Wi-Fi Tx bursts; Espressif recommends a 10 µF filter capacitor at the supply branch when ripple degrades Tx.
  - **C4**: optional; redundant next to the buck output ceramics. Keeping it is allowed by TI's range.
  - **C17** (Ta): its only purpose was the AMS1117 stability clause; with the buck it is not required. Keeping it is allowed, but it adds a component with a short-circuit failure mode on the 3.3 V rail; recommend removal in the regulator revision (decision for owner).
  - Loop behaviour with the mixed ceramic/Ta/Al network: TI gives no explicit stability statement beyond the C_OUT range → load-transient test **NOT PERFORMED**.

### 1.4 Power-up sequence (CALCULATED / PROPOSED)
- 5 V adapter ramps → TPS82130 starts above UVLO (2.8–3.0 V), soft-starts 3.3 V in ≈ 1.5–2 ms after a 55 µs delay. Below ≈ 3.3 V input it runs in 100 % mode (VOUT ≈ VIN − I·R_DP) — the ESP-12F can see a slowly rising rail during a slow adapter ramp.
- Espressif *ESP8266 Hardware Design Guidelines* §1.4.2.1: activate CHIP_EN only after the 3.3 V rail is stable, with an RC delay (reference: 10 kΩ / 100 nF). The current schematic has **no capacitor on EN** (R3 ∥ R19 only) — pre-existing finding.
- PROPOSED: connect TPS82130 **PG** to the ESP-12F **EN** net (PG is open-drain, low until VOUT > 95 %), keep the EN pull-up, and add 100 nF EN–GND per Espressif. Optional EN divider on the TPS82130 to start only above ≈ 4 V needs care because of the internal 400 kΩ pull-down when disabled — not proposed now.

### 1.5 Light-load behaviour, ripple and noise (CALCULATED; bench NOT PERFORMED)
- PSM boundary: t_ON = 500 ns·VOUT/VIN = 330 ns; ΔI_L = t_ON·(VIN − VOUT)/1 µH = 0.56 A → PSM below ≈ 0.28 A. The expected average loads (0.12–0.25 A) are **in PSM**; Wi-Fi Tx bursts move it toward PWM.
- First-order PSM burst frequency ≈ 0.36 MHz at 50 mA, ≈ 0.86 MHz at 0.12 A — far above the audio band at the ESP8266's minimum running current. Deep-sleep loads are not used by the firmware.
- PWM output ripple with 22 µF effective ≈ 3 mV (CALCULATED); PSM ripple is larger and not quantified for these conditions (TI Fig. 8-20 is at 12 V → 1.8 V, not applicable). Espressif limit: < 80 mV (11n MCS7) / < 120 mV (11b) during Tx → measurement **NOT PERFORMED**.
- Interference paths: (a) buck input current pulses on the +5 V rail that also feeds the DFPlayer and its amplifier; (b) magnetic/electric field near the ESP-12F antenna and crystal (module-internal); (c) shared ground return with the AUX/speaker outputs. Mitigation (PROPOSED for layout): C_IN directly at pins 2/3; buck at the opposite end of the board from the ESP-12F antenna and from CN1/AUX1/SPIKER1; solid GND plane under the module; no traces under the antenna keep-out.

### 1.6 Thermal (CALCULATED from TI efficiency curve at VIN = 5 V, VOUT = 3.3 V)
| IOUT | η (TI Fig. 8-8, read ±2 %) | P_loss | ΔT = P·58.2 °C/W |
|---|---|---|---|
| 0.12 A | ≈ 91 % | ≈ 0.04 W | ≈ 2 °C |
| 0.35 A | ≈ 93 % | ≈ 0.09 W | ≈ 5 °C |
| 0.50 A | ≈ 93.5 % | ≈ 0.12 W | ≈ 7 °C |
Copper requirement: exposed pad soldered to a GND pour with vias to the bottom/inner ground (TI 8.4.1: Ø0.2 mm vias in the land-pattern example); wide VIN/VOUT/GND copper. Thermal measurement **NOT PERFORMED**.

### 1.7 Custom footprint `USIP-8_TI_SIL0008D_TPS82130` (uuid `5f0f60ea8aa04145b7ae6901ab7dc39b`) — VERIFIED against TI drawing 4221520/A
Source: SLVSCY5F p.21 *Package Outline*, p.22 *Example Board Layout* (solder-mask-defined), p.23 *Example Stencil Design*. Read back from the EasyEDA server and checked by script:
| Check | TI | Read back | Result |
|---|---|---|---|
| Signal mask openings | 8× 0.50 × 0.40 | 0.50 × 0.40 (copper 0.60 × 0.50, mask −0.05) | PASS |
| Metal under mask | 0.05 min all sides (SMD) | 0.05 | PASS |
| Pitch | 6× 0.65 | 0.650 | PASS |
| Column spacing | (2.1) | 2.100 | PASS |
| Pin order (top view) | pin 1 top-left, 1–4 down, 5–8 up | same | PASS |
| Exposed pad | (1.1) × (1.9) centred | 1.10 × 1.90 opening, numbered **3 = GND** | PASS |
| Pin-1 mark | pin 1 index | silk dot left of pad 1, assembly chamfer | PASS |
Differences / OPEN: (a) TI stencil splits the EP paste into 2 apertures 1.04 × 0.85 (85 % coverage, 0.125 mm stencil); the footprint has one aperture (paste −0.05) → stencil edit at fabrication = OPEN; (b) thermal vias (Ø0.2) are not in the footprint — place at layout; (c) copper gap signal-pad-to-EP 0.15 mm — check against the fabricator's minimum; (d) LCSC library land `USIP-8_L3.0-W2.8-P0.65-TL-EP` uses 2.25 mm column spacing and a separate EP pin 9 → **not** used.

### 1.8 Input over-voltage clarification (owner's statement adopted)
The TPS82130's 17 V input rating does **not** protect the system: it sits downstream of the +5 V rail, which also feeds the DFPlayer, LCD and other 5 V loads. The 5 V-ONLY input restriction remains; no change to F1/D1 is proposed here.

---------------------------------------------------------------------------------------------------
## 2. Capacitor selection and remaining verification
| Item | Status |
|---|---|
| C4/C10/C13 = Nichicon UWT1C101MCL1GB — provisional engineering approval (owner) | VERIFIED (datasheet, status page "Mass Production", Nichicon land) |
| Lifetime figures in earlier reports are rule-of-thumb estimates, **not** manufacturer-guaranteed service life | CALCULATED (estimate only) |
| C10 ripple current on the DFPlayer 5 V rail | NOT PERFORMED |
| Panasonic EEE-FK1C101P alternate: Panasonic FK dimension table (size D): φ6.3 × 5.8, A/B 6.6, terminal length I 2.6, width W 0.65, spacing P 1.8 → terminal span ±0.90 … ±3.50 mm; existing footprint pads span ±0.95 … ±4.45 mm → terminals land on the pads (inner terminal edge 0.05 mm inside the pad gap); height 5.8 vs 5.4 mm | CALCULATED geometric fit; **Panasonic recommended land pattern NOT retrieved (site unreachable) → OPEN** |
| C17 AVX land (case B reflow PSL 4.00 / PL 1.40 / PS 1.20 / PW 2.80) | VERIFIED |
| Buck C_IN / C_OUT MLCC DC-bias curves | OPEN |

---------------------------------------------------------------------------------------------------
## 3. Resistor-array consolidation analysis (rev B5a netlist)

### 3.1 Resistor inventory
| Ref | Value / tol. | Pkg | Function | Net A | Net B |
|---|---|---|---|---|---|
| R1 | 1 kΩ 1 % | 1206 | DFPlayer TX → ESP RX series | GPIO12 | U1_TX |
| R16 | 1 kΩ 1 % | 1206 | ESP TX → DFPlayer RX series | GPIO14 | U1_RX |
| R2 | 10 kΩ (5 %) | 1206 | RESET pull-up (Reset block) | RESET | +3.3V |
| R6 | 10 kΩ 5 % | 1206 | RESET pull-up (ESP block) — **parallel with R2** | RESET | +3.3V |
| R3 | 10 kΩ 5 % | 1206 | EN pull-up — **parallel with R19** | EN | +3.3V |
| R19 | 10 kΩ 5 % | 1206 | EN pull-up | EN | +3.3V |
| R15 | 10 kΩ 5 % | 1206 | GPIO0 (FLASH/STOP key) pull-up, boot strap | FLASH (GPIO0) | +3.3V |
| R17 | 10 kΩ 5 % | 1206 | GPIO2 pull-up, boot strap | GPIO2 | +3.3V |
| R14 | 10 kΩ (no MPN) | 1206 | encoder SW pull-up on GPIO2 — **parallel with R17** | GPIO2 | +3.3V |
| R18 | 10 kΩ 5 % | 1206 | GPIO15 pull-down, boot strap | GPIO15 | GND |
| R12 | 10 kΩ (no MPN) | 1206 | encoder A pull-up | GPIO13 | +3.3V |
| R13 | 10 kΩ (no MPN) | 1206 | encoder B pull-up | GPIO16 | +3.3V |
| R7 | 1 kΩ (no MPN) | 1206 | buzzer transistor base | GPIO15 | Q1 base |
| R5 | 100 Ω 1 % | 1206 | "3.1V" LED current limit (3.3 V rail) | GND | LED |
| R8 | 1 kΩ (no MPN) | 1206 | POWER LED current limit (5 V rail) | GND | LED |
| R9 | 22 kΩ 1 % | 1206 | A0 divider low side | GND | ADC |
| R11 | 100 kΩ 1 % | 1206 | A0 divider high side | ADC_EX | ADC |
| R21 | 200 kΩ 1 % | 0603 | PCA9306 VREF2/EN bias | +5V | PCA_VREF2 |
| R22 / R23 | 4.7 kΩ 1 % | 0603 | I2C 3.3 V-side pull-ups | GPIO4 / GPIO5 | +3.3V |
| R24 / R25 | 10 kΩ 1 % | 0603 | I2C 5 V-side pull-ups | SDA_5V / SCL_5V | +5V |
Total: 22 resistors. Pre-existing findings: three parallel pull-up pairs (RESET R2∥R6, EN R3∥R19, GPIO2 R14∥R17 → 5 kΩ each); R7, R8, R12, R13, R14 have no MPN in the BOM.

### 3.2 Candidate array (VERIFIED against Yageo documents)
**Yageo YC164-JR-0710KL** (LCSC C107374; 74 000 in stock at query) — 4 × 10 kΩ ±5 %, **isolated** convex array (Yageo Fig. 11: four independent elements), 3.20 × 1.60 × 0.65 mm, pitch 0.80 mm, 1/16 W per element at 70 °C, 50 V working, −55…+155 °C (`datasheets/Yageo_YC_TC_group.pdf`, V.11 Sep 2025). 1 % version YC164-FR-0710KL (C110924, 5250 in stock).
Yageo recommended land (`datasheets/Yageo_R_mount_guide.pdf`, Fig. 5/Table 3, YC/TC164): gap between rows A 0.80 ± 0.10, pad width B 0.45 ± 0.05, overall F 2.60 ± 0.20, pitch P 0.80 ± 0.05 → pad length 0.90, rows 1.70 c-c.
LCSC library land `RES-ARRAY-SMD_0603-8P-L3.2-W1.6-BL`: gap 0.80 ✔, overall 2.40 (at the −0.20 limit), inner pads 0.50 wide (at +0.05 limit), **outer pads 0.65 wide (outside 0.45 ± 0.05)** → **not accepted as-is; a custom Yageo-dimension footprint is PROPOSED** (not created — footprint changes not authorised in this step).
Pin mapping caution: Yageo numbers the elements 1–5, 2–6, 3–7, 4–8; the LCSC symbol/footprint pair numbers them 1–8, 2–7, 3–6, 4–5 (counter-clockwise). The LCSC pair is internally consistent (each element spans pads directly opposite each other), but any custom footprint must keep the **same numbering as the symbol** used.
Rejected: **YC162** (2 × 0603) — removed from the Yageo datasheet in V.10 (Dec 2024); **YC122** (2 × 0402, 1.0 × 1.0 mm) — 1 % 4.7 kΩ not found at LCSC, 1 % 10 kΩ/1 kΩ stock not reported, and 0402-size pads are harder to hand-assemble.

### 3.3 Recommended conversions (PROPOSED — no change made)
| Array | Elements (each independent) | Placement | Why acceptable |
|---|---|---|---|
| **RN1** YC164-JR-0710KL | R6 (RESET↑), R19 (EN↑), R13 (GPIO16↑), R12 (GPIO13↑) | ESP-12F left edge (pins 1, 3, 4, 7) | same value, same 3.3 V domain, same tolerance class (5 %), µW-level dissipation (≤ 1.1 mW per element vs 62.5 mW rating) |
| **RN2** YC164-JR-0710KL | R15 (GPIO0↑), R17 (GPIO2↑), R14 (GPIO2↑, keeps the existing 5 kΩ), R18 (GPIO15↓ to GND) | ESP-12F right edge (pins 10–12) | isolated elements allow a pull-down and pull-ups in one package; strap pins are adjacent |
Electrical behaviour unchanged (same values, same nets, same tolerance class). A single cracked package would affect several strap pins at once — mitigated by Yageo construction (independent elements) but a common-mode risk to note.

### 3.4 Optional conversions (PROPOSED, lower value)
| Option | Detail | Trade-off |
|---|---|---|
| O1: remove duplicate pull-ups R2, R3 (and R14 from RN2 → spare element) | RESET and EN become 10 kΩ (Espressif reference value) | **changes electrical values** (5 kΩ → 10 kΩ); needs owner approval; with §1.4 EN RC (100 nF) |
| O2: R1/R16 → YC122-JR-071KL (2 × 1 kΩ 5 %, LCSC C326947) | series resistors at the DFPlayer RX/TX pins | 1 % → 5 % (negligible for a 1 kΩ series resistor, but a value change), 0402 pads, needs custom footprint |
| O3: R24/R25 → YC122-FR-0710KL (C854686) | 5 V-domain I2C pull-ups only | stock not reported; tiny saving; never mixed with the 3.3 V side |

### 3.5 Resistors that remain individual
R22/R23 (3.3 V-side I2C) and R24/R25 (5 V-side I2C) as separate groups — never one shared network across PCA9306 domains; R9/R11 (A0 divider, different values, 1 % ratio accuracy, ADC_EX node at the connector); R5 and R8 (different values and rails, LED current); R7 (buzzer base, sits on the GPIO15 strap path); R21 (200 kΩ VREF2 bias); R2/R3 unless O1 is approved.

### 3.6 Savings estimate (CALCULATED, land-pattern envelope incl. 0.25 mm margin)
1206 resistor ≈ 9.9 mm²; YC164 ≈ 10.4 mm². Recommended RN1 + RN2: 8 × 1206 → 2 × YC164 = **−6 placements, ≈ −58 mm²** (22 → 16 resistor placements). With O1: −8 placements total. Cost difference negligible (≈ US$0.003–0.004 per array at LCSC). Tolerance/TCR: YC164 J ±5 %, ±200 ppm/°C — same class as the present QR1206J parts.
Assembly: YC164 convex terminations are fine for reflow and hand soldering with a fine tip; 0.35 mm pad gap (Yageo land) increases bridging risk compared with discrete 1206 — inspect after soldering.

---------------------------------------------------------------------------------------------------
## 4. Datasheet references used in this step
TI SLVSCY5F (TPS82130, Jan 2023) — `datasheets/TI_TPS82130.pdf`; Espressif *ESP8266 Hardware Design Guidelines* (2024.10) — `datasheets/Espressif_ESP8266_HW_design_guidelines.pdf`; Yageo *YC/TC series* V.11 (Sep 2025) — `datasheets/Yageo_YC_TC_group.pdf`; Yageo *Chip Resistor Surface Mount — Mounting* V.10 — `datasheets/Yageo_R_mount_guide.pdf`; Nichicon UWT (CAT.8100) — `datasheets/Nichicon_UWT.pdf`; Nichicon recommended land (CAT.8100N) — `datasheets/Nichicon_SMD_reflow_land.pdf`; Panasonic FK (EEV-FK series sheet, Digi-Key copy; EEE-FK Apr 2005, distributor copy) — `datasheets/Panasonic_FK_series.pdf`, `datasheets/Panasonic_FK_EEE_octopart.pdf`; Kyocera AVX TechSum — `datasheets/AVX_TechSumAppGuide.pdf`.

## 5. Footprint status summary
| Footprint | Status |
|---|---|
| USIP-8_TI_SIL0008D_TPS82130 (new, not bound to any part) | VERIFIED vs TI 4221520/A; stencil split, vias, fab clearances OPEN |
| VSSOP-8_TI_DCU0008A (U2) | VERIFIED |
| CASE-B_3528-21_AVX_REFLOW (C17) | VERIFIED |
| CAP-SMD_D6.3_NICHICON_CHIP_STD (C4/C10/C13 UWT) | VERIFIED |
| F1812_BOURNS_MF-MSMF_STYLE2 (F1) | VERIFIED (geometry); fab mask/paste OPEN |
| YC164 array land (proposed) | LCSC land NOT accepted; custom per Yageo PROPOSED |
| Panasonic FK land | OPEN (manufacturer document not retrieved) |

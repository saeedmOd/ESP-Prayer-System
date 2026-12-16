# Rev B6.1a — reset-circuit review package (addendum rev. 2)

Date: 2026-12-04 · Branch `v1-stabilize` · history: Rev B6 `c3d6d27`, Rev B6.1 `31e1bc1`, Rev B6.1a `6157687`.
Status: **conditional approval only** — reset circuit NOT finally approved; no PCB layout, fabrication, ordering or deployment.
This pass: no circuit change (Sheet_2 note text only; netlist verified identical to `6157687`).
Classes: **G** = datasheet-guaranteed limit · **T** = datasheet typical (no limit) · **C** = calculation · **A** = engineering assumption · **NP** = test NOT PERFORMED.

## 0. Decisions recorded
- R28 and C22 remain removed. **No 100 nF EN–GND capacitor** — this supersedes the Rev B6 instruction (owner decision 2026-12-04).
- EN noise immunity with the real external BUTTON2 wiring: **OPEN / NP**.
- NMOS buffer: separate alternative only (`ALT_EN_NMOS_BUFFER_evaluation.md`), not implemented.

## 1. Classification table — reset path
| Parameter | Value | Class | Source / note |
|---|---|---|---|
| TPS3840 VIT− (DL30) | 2.955–3.045 V (±1.5 %, −40…125 °C) | G | SNVSB03E §6.5 |
| VHYS | 75–125 mV → VIT+ 3.030–3.170 V | G | §6.5 |
| VDD operating range | 1.5–10 V | G | §6.3 |
| VPOR (DL) | ≤ 950 mV, defined only as VOL ≤ 0.2 V at 5.6 µA | G | §6.5; output **undefined** below VPOR |
| RESET VOL (DL) | ≤ 200 mV at 2 mA, 1.5 V < VDD < 5 V, **VDD < VIT−** | G | §6.5 — under-voltage reset only |
| RESET VOL during MR reset / VIT−…VIT+ band | not specified | — | **OPEN**, TI confirmation requested |
| RESET pin current | 0–±5 mA recommended; ±70 mA abs. max | G (rating) | §6.3/§6.1 — not a VOL guarantee |
| Open-drain leakage | ≤ 90 nA | G | §6.5 |
| VMR_L / VMR_H | ≤ 0.6 V / ≥ 0.7·VDD | G | §6.5 |
| RMR (MR pull-up) | 100 kΩ | T | no min/max |
| RCT | 350 / 500 / 650 kΩ | G | §6.5 |
| tSTRT (CT open) | 100 / 220 / 350 µs | G | §6.6 |
| tP_HL (VDD below VIT−) | 15 µs typ, **30 µs max** | G (max) | overdrive to VIT− −10 % |
| tMR_PW | 300 ns | T | no guaranteed pulse width |
| tMR_RES | 700 ns | T | §7.3.3 text uses tMR_RES as detection width |
| tGI_VIT− | 10 µs at 5 % overdrive | T | |
| tD (CT open) | 50 µs | T | no min/max |
| CT discharge time after a fault | not specified | — | TI §7.3.2 caution: shorter tD after short faults |
| VDD slew for VPOR/timing specs | ≤ 100 mV/µs | G (condition) | |
| TPS82130 PG thresholds | rising 92–99 %, falling 87–94 % of VOUT | G | SLVSCY5F §6.5 |
| TPS82130 PG VOL / leakage | ≤ 0.3 V at 2 mA / ≤ 400 nA | G | |
| TPS82130 PG deglitch / min pulse | not specified | — | **OPEN** |
| TPS82130 PG state | low for 0.7 V < VIN < UVLO; high-Z for VIN < 0.7 V | G | Table 7-1 |
| TPS82130 start delay after EN | 55 µs | T | §7.4.2 |
| TPS82130 I_SS | 2.1 / 2.5 / 2.8 µA | G | |
| ESP8266 VIL / VIH | ≤ 0.25·VIO / ≥ 0.75·VIO | G | Espressif datasheet |
| ESP8266 reboot via CHIP_EN | < 0.6 V for ≥ 200 µs | G (design guideline) | HW Design Guidelines §1.4.2 |
| ESP8266 operating VDD | 2.5–3.6 V | G | |
| RESET static load | ≤ 0.74 mA | C | 5 kΩ −5 %, TCR 200 ppm × 45 K, 3.476 V |
| EN low during **under-voltage** reset (1.5 V < VDD < VIT−) | ≤ 0.2 V | G + C | load 0.74 mA ≤ 2 mA test point |
| EN low during **MR** reset | **no guaranteed value** | — | the 0.74 mA load does not by itself guarantee any VOL |
| Max. +3.3 V load (for pulse/slew estimates) | 0.6 A | A | not measured |
| Wi-Fi dip on +3.3 V | ≤ 50 mV | A (scaled from TI typical Fig. 8-21) | NP |
| All physical behaviour | — | NP | |

## 2. TPS3840 RESET output
- **G:** VOL ≤ 200 mV at 2 mA only for the under-voltage reset state (VDD < VIT−).
- **C:** static RESET load ≤ 0.74 mA (37 % of the 2 mA test current); no capacitive transient beyond pin/trace charge (≤ 0.35 nC at 100 pF).
- **Not claimed:** any RESET low voltage during MR-initiated reset or in the VIT−…VIT+ band. The lower load does **not** create a guarantee.
- **Action:** written confirmation to be requested from TI (draft `TI_QUERY_TPS3840_MR_VOL.md`, to be posted by the owner — I cannot post to TI). If TI cannot confirm → review `ALT_EN_NMOS_BUFFER_evaluation.md` (separate design alternative, not implemented).

## 3. MR pulse response
- 300 ns (tMR_PW), 700 ns (tMR_RES), 10 µs (tGI) are **typical only (T)**. No MR pulse width is guaranteed to be detected.
- **10 µs is a design and test target only.**
- **C:** PG can only fall when VOUT drops ≥ 193 mV below its worst-case 3.2165 V; with ≥ 190 µF and ≤ 0.6 A (A) that takes ≥ 61 µs. This describes the physics of the source; it is not a detection guarantee.
- TPS82130 PG glitch/deglitch behaviour: **OPEN** until a datasheet guarantee or measurement exists.
- Spurious MR lows from coupled noise: layout rule (short PG→MR trace, away from the TPS82130 switching area, ground guard); test **NP**.

## 4. C23 timing — equations and tolerances
TI equations (SNVSB03E §7.3.2):
\[ t_D = -\ln(0.29)\,R_{CT}\,C_{CT} + t_{D,nocap} \quad (\text{typical}) \]
\[ t_{D,min} = -\ln(0.36)\,R_{CT,min}\,C_{CT,min} + t_{D,nocap,min}, \qquad t_{D,max} = -\ln(0.26)\,R_{CT,max}\,C_{CT,max} + t_{D,nocap,max} \]
Inputs: R_CT 350/500/650 kΩ (G); C23 = 1 nF C0G ±5 % (G; Samsung CL10C102JB8NNNC data: TCC and DC bias ≈ 0) → 0.95/1.00/1.05 nF; t_D,nocap = 50 µs (T) → **assumed 0 µs (min) and 100 µs (max) (A)**.

| Term | Min | Typ | Max | Class |
|---|---|---|---|---|
| R_CT·C_CT term | 0.340 ms | 0.619 ms | 0.919 ms | C (from G inputs) |
| t_D (incl. t_D,nocap) | 0.340 ms | 0.669 ms | 1.019 ms | C + A |
| t_STRT | 0.100 ms | 0.220 ms | 0.350 ms | G |
| t_STRT + t_D (power-up, from VDD > VIT+) | 0.440 ms | 0.889 ms | 1.369 ms | C + A |
| Release after MR goes high (t_MR_tD = t_D) | 0.340 ms | 0.669 ms | 1.019 ms | C + A, **only if CT fully discharged** |

Total EN release time from VIN reaching the TPS82130 UVLO:
\[ t_{rel} = \max\big(t_0 + \tfrac{V_{IT+}}{V_{OUT}}\,t_{SS} + t_{STRT},\; t_0 + k_{PG}\,t_{SS}\big) + t_D, \qquad t_{SS} = \frac{C_{21}\cdot 1.25\,V}{I_{SS}} \]
t0 = 55 µs (T; also used for min/max, A); t_SS = 1.40 / 1.65 / 2.06 ms (C from G I_SS and C21 ±5 %); k_PG = 0.92/0.95/0.99 (G); linear ramp (A).
Result: **t_rel = 1.73 / 2.48 / 3.46 ms (C + A)**; EN low while ESP VDD ≥ 2.5 V: 0.66 / 1.19 / 1.80 ms; EN low after the ramp ends: 0.27 / 0.78 / 1.34 ms.

**Minimum reset duration — what can and cannot be claimed**
- 0.34 ms is the calculated t_D **after a fault long enough to discharge C23 completely**. It is **not** a guaranteed minimum reset duration: (a) t_D,nocap,min is not specified; (b) the C23 discharge time is not specified; (c) MR/PG detection width is not guaranteed.
- Short or repeated fault (C): if C23 still holds a fraction x₀ when the fault clears, \( t_D' = R_{CT}C_{CT}\ln\!\big(\tfrac{1-x_0}{0.36}\big) \) (minimum case):

| Residual x₀ | 0 | 0.1 | 0.2 | 0.3 | 0.4 | 0.5 | 0.6 | ≥ 0.64 |
|---|---|---|---|---|---|---|---|---|
| t_D′ min (µs) | 339.7 | 304.7 | 265.5 | 221.1 | 169.8 | 109.2 | 35.0 | 0.0 |

t_D′ stays ≥ 200 µs only while x₀ ≤ 0.34. The discharge time depends on the TPS3840's internal CT discharge resistance, **which TI does not specify**. Illustration only (A): reaching x₀ = 0.1 from 0.74 takes 0.21 µs (100 Ω), 2.1 µs (1 kΩ), 21.02 µs (10 kΩ).
- Consequence: a fault that is detected but lasts less than the unknown discharge time can give a reset **shorter than the Espressif 200 µs** (incomplete-reset risk). **OPEN / NP** — test with injected PG/MR and VDD pulses of 1–100 µs, repeated at 0.1–5 ms spacing, measuring EN low time. A larger C23 does not remove the risk (discharge time scales with C as well).

## 5. U4 VDD minimum voltage and threshold margin (DL30 provisionally retained)
U4 VDD is the +3.3 V rail; U4 draws < 1 µA, so its own trace drop is negligible. ESP current (≤ 0.5 A, A) through shared copper may lower the local voltage by ≈ 10 mV at 20 mΩ (A, layout dependent).
| Condition | Minimum VDD | Compared with | Margin | Class |
|---|---|---|---|---|
| Start-up, settled DC worst case | 3.2165 V | VIT+ max 3.170 V | **46.5 mV — narrow** | C |
| Start-up incl. PSM ripple ≈ 10 mV (half of TI typical 15–20 mV p-p with one 22 µF) | ≈ 3.207 V | VIT+ max | ≈ 37 mV — **narrow** | C + A |
| Operation, DC worst case | 3.2165 V | VIT− max 3.045 V | 171.5 mV | C |
| Wi-Fi TX/calibration step (≤ 50 mV, A) + ripple 10 mV | ≈ 3.157 V | VIT− max | ≈ 112 mV | C + A |
| DFPlayer (supplied from +5 V) | unaffected while VIN ≥ ≈ 3.54 V | buck dropout | ≥ 1.2 V headroom from a 4.75 V adapter | C + A |
| Combined worst stack + 10 mV layout drop | ≈ 3.147 V | VIT− max | ≈ 102 mV | C + A |
| Actual values | — | — | — | **NP (measurement required)** |
The 46 mV start-up margin is **narrow**: at the low DC corner the release could be delayed if ripple troughs sit near VIT+. It cannot cause an unwanted reset after release (that needs VIT−). Retained provisionally; measure at the low corner.

## 6. EN below VPOR and below the specified range — no guarantee claimed
| Rail (U4 VDD = ESP VDD) | U4 output | EN | Claim |
|---|---|---|---|
| < 0.95 V (below VPOR) | **undefined** (TI) | ≤ rail (pull-ups R3/RN1 go to the same rail) | physical bound only — **not RESET-low** |
| 0.95–1.5 V (below recommended VDD) | “controlled”, but VOL only ≤ 0.2 V at 5.6 µA; pull-up needs 0.19–0.30 mA | ≤ rail | **not guaranteed low** |
| 1.5 V – VIT− (UV reset) | asserted | ≤ 0.2 V | **guaranteed (G + C)** |
| VIT− – VIT+ rising, or MR low | asserted | not specified | **OPEN** |
| ESP | — | — | ESP is only specified from 2.5 V, so it is unspecified in the first two rows as well |

## 7. External paths that could drive EN or the rail without U4 supply (C, from the B6.1a netlist)
| Path | Finding |
|---|---|
| EN pull-ups R3, RN1 element 2 | to +3.3 V — same rail as U4 VDD; cannot raise EN when U4 is unpowered |
| Button 27 | EN to GND only |
| **BUTTON2 pin 2 (EN), pin 1 (RESET)** | external wiring. Only passive switches to BUTTON2 pin 5 (GND) are acceptable; an active or pulled-up external circuit could drive EN while the board is off. Noted on the schematic; real wiring not verified (**OPEN**). |
| ESP-12F | no internal EN component (Ai-Thinker module schematic) |
| **ICSP1 pin 2 = +3.3 V, pin 4 = +5 V** | a programming adapter can power the +3.3 V rail (U4, pull-ups, ESP) with the 5 V input absent and can back-feed into the TPS82130 output. U4 then supervises the adapter-supplied rail normally, so EN is not driven independently — but back-powering of the buck output / +5 V side is a **power-path risk: OPEN** (procedure or protection to be defined separately). |
| ICSP1 TX/RX | UART lines from an adapter can phantom-power the ESP through its I/O protection when the board is off (**OPEN**). |

## 8. Unresolved technical risks (for approval)
1. MR-reset RESET VOL unspecified — TI confirmation pending; fallback NMOS buffer (separate review).
2. No guaranteed MR detection width — all MR timings typical; 10 µs is a test target only.
3. Short/repeated faults may give a reset shorter than 200 µs (CT discharge unspecified).
4. TPS82130 PG deglitch unspecified.
5. Start-up release margin 46 mV (DC worst case), ≈ 37 mV with ripple.
6. EN without capacitor — noise immunity with real BUTTON2 wiring unknown.
7. Below 1.5 V / below VPOR — EN only bounded by the rail, not guaranteed low.
8. ICSP +3.3 V / +5 V back-powering and UART phantom powering — not analysed.
9. t_D,nocap min/max and t0 (55 µs) are typical-only — the timing table contains stated assumptions.
10. All physical tests NOT PERFORMED.

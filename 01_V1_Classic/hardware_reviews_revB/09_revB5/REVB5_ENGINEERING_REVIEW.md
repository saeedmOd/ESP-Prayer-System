# Rev B5 — Engineering review (schematic / datasheet level)

**Classification: schematic review + datasheet desk calculation. NOT physical validation. No PCB routing or fabrication approved. All bench tests: NOT PERFORMED.**

## 1. PCA9306DCUR (U2) — wiring vs TI SCPS113O
| TI requirement | Source | Rev B5 netlist | Status |
|---|---|---|---|
| Pinout DCU: 1 GND, 2 VREF1, 3 SCL1, 4 SDA1, 5 SDA2, 6 SCL2, 7 VREF2, 8 EN | Table 5-1 | U2-1 GND, U2-2 +3.3V, U2-3 GPIO5, U2-4 GPIO4, U2-5 SDA_5V, U2-6 SCL_5V, U2-7/8 PCA_VREF2 | VERIFIED BY DATASHEET |
| VREF1 = low-side supply; 1.2 V ≤ VREF1 ≤ VREF2 − 0.6 V | §6.3 note 1, §9.2.1 | +3.3V | VERIFIED BY DATASHEET |
| VREF2 tied to EN, pulled to VDPU through ~200 kΩ | §9.2.2.1, Fig. 9-1 | R21 200 kΩ 1 % from +5V to PCA_VREF2 (U2-7, U2-8) | VERIFIED BY DATASHEET |
| 100 pF filter capacitor on VREF2 recommended | §9.2.2.1 | C14 100 pF C0G to GND | VERIFIED BY DATASHEET |
| VREF2 between VREF1 + 0.6 V (3.9 V) and 5.5 V | §6.3 | +5V rail (adapter 4.75–5.25 V) | VERIFIED BY DATASHEET (rail measurement NOT PERFORMED) |
| Pull-ups on both sides | §9.1.1, Fig. 9-1 | R22/R23 4.7 kΩ → +3.3V (SDA1/SCL1); R24/R25 10 kΩ → +5V (SDA2/SCL2) | VERIFIED BY DATASHEET |
| I/O voltage ≤ 5.5 V; abs. max 7 V | §6.1, §6.3 | ≤ 5.25 V | VERIFIED BY DATASHEET |
| Land pattern | DCU0008A example layout | custom `VSSOP-8_TI_DCU0008A` | VERIFIED BY DATASHEET (fab mask/paste check OPEN) |

**Low-level sink current** (a device pulling a line low with the pass switch on sinks both sides' pull-ups):

I_sink = 3.3 V / R_low + 5.0 V / (R24 ∥ R_backpack)

| LCD backpack pull-up (per line) | I_sink | vs 3 mA standard-mode |
|---|---|---|
| none fitted | 1.20 mA | within |
| 10 kΩ | 1.70 mA | within |
| 4.7 kΩ | 2.27 mA | within |
| 2.2 kΩ | 3.47 mA | **exceeds** |

**Actual LCD backpack pull-ups: NOT PERFORMED (not measured).** The value must be measured on the module that will be fitted (resistance SDA→VCC and SCL→VCC, module unpowered) and the sink current recalculated with this formula. If the backpack value is low (≈ 2.2 kΩ or less), remove R24/R25 or the backpack resistors.

## 2. AMS1117-3.3 (SK, LCSC C165482) — output capacitors and stability
Exact parts (rev B5):
| Ref | Net | Part | Package (manufacturer data) |
|---|---|---|---|
| C17 | +3.3V at AMS1117 output | Kyocera AVX **TAJB226K016RNJ**, 22 µF 16 V solid tantalum, ESR ≤ 2.3 Ω @100 kHz, DCL ≤ 3.5 µA | case B 3528-21: 3.50 × 2.80 × 1.90 mm (AVX TAJ) |
| C4 | +3.3V | Nichicon **UWX1C101MCL1GB**, 100 µF 16 V Al-electrolytic, tan δ ≤ 0.16 → ESR(120 Hz) ≤ 2.12 Ω | φ6.3 × 5.4 mm, platform 6.6 × 6.6 mm (Nichicon UWX) |
| C13 | +3.3V (ESP-12F VCC) | same as C4 | same |
| C10 | +5V (DFPlayer) | same as C4 | same |
| C16 | +3.3V at ESP-12F pin 8 | Yageo CC0603KRX7R9BB104 100 nF X7R 50 V | 0603 |

Datasheet requirement (AMS DS1117 and SK C165482, *Stability*): "The addition of 22 µF solid tantalum on the output will ensure stability for all operating conditions … larger values of output capacitor can be used." **No ESR window is specified.** C17 is the exact capacitor type named by the datasheet → requirement met at the stated level (VERIFIED BY DATASHEET).

Remaining stability uncertainty (OPEN):
- The datasheet statement is qualitative; the effect of the parallel electrolytics (C4, C13, ~200 µF total, ESR ≲ 2 Ω @120 Hz, no 100 kHz data from Nichicon for UWX) and C16 ceramic on the loop is not characterised by the manufacturer.
- SK (C165482) is a second-source AMS1117; its datasheet copies the AMS text, but its internal compensation is not independently documented.
- Load-step test on the built board (e.g. 10 → 300 mA step, observe ringing/overshoot on +3.3V): **NOT PERFORMED**.

## 3. AMS1117 thermal estimate (desk calculation, NOT a measurement)
PD = (VIN − VOUT)·IOUT + VIN·IGND, IGND = 11 mA max (AMS DS1117); TJ = TA + PD·θJA; TJ max 125 °C.
θJA: 95 °C/W (SK datasheet, SOT-223) and AMS DS1117 Table 1 (1/16" FR-4, 1 oz): 80 °C/W (100 mm² top / 2500 mm² back), 65 °C/W (225 mm² / 2500 mm²), 55 °C/W (≥ 1000 mm² / 2500 mm²).
IOUT scenarios are **estimates** (ESP8266 Wi-Fi bursts, OLED, LED, pull-ups); the real current is NOT MEASURED.

| VIN | IOUT | θJA | TA (°C) | PD (W) | TJ (°C) | margin to 125 °C |
|---|---|---|---|---|---|---|
| 5.00 V nominal | typical average (estimate) 0.12 A | 95 C/W (SK datasheet SOT-223, minimal copper) | 50 | 0.259 | 74.6 | +50.4 |
| 5.00 V nominal | typical average (estimate) 0.12 A | 80 C/W (AMS Table 1: 100 mm2 top / 2500 mm2 back) | 50 | 0.259 | 70.7 | +54.3 |
| 5.00 V nominal | typical average (estimate) 0.12 A | 65 C/W (AMS Table 1: 225 mm2 top / 2500 mm2 back) | 50 | 0.259 | 66.8 | +58.2 |
| 5.00 V nominal | typical average (estimate) 0.12 A | 55 C/W (AMS Table 1: >=1000 mm2 top / 2500 mm2 back) | 50 | 0.259 | 64.2 | +60.8 |
| 5.00 V nominal | sustained Wi-Fi activity (estimate) 0.25 A | 95 C/W (SK datasheet SOT-223, minimal copper) | 50 | 0.480 | 95.6 | +29.4 |
| 5.00 V nominal | sustained Wi-Fi activity (estimate) 0.25 A | 80 C/W (AMS Table 1: 100 mm2 top / 2500 mm2 back) | 50 | 0.480 | 88.4 | +36.6 |
| 5.00 V nominal | sustained Wi-Fi activity (estimate) 0.25 A | 65 C/W (AMS Table 1: 225 mm2 top / 2500 mm2 back) | 50 | 0.480 | 81.2 | +43.8 |
| 5.00 V nominal | sustained Wi-Fi activity (estimate) 0.25 A | 55 C/W (AMS Table 1: >=1000 mm2 top / 2500 mm2 back) | 50 | 0.480 | 76.4 | +48.6 |
| 5.00 V nominal | worst-case design (estimate) 0.35 A | 95 C/W (SK datasheet SOT-223, minimal copper) | 40 | 0.650 | 101.8 | +23.2 |
| 5.00 V nominal | worst-case design (estimate) 0.35 A | 95 C/W (SK datasheet SOT-223, minimal copper) | 50 | 0.650 | 111.8 | +13.2 |
| 5.00 V nominal | worst-case design (estimate) 0.35 A | 80 C/W (AMS Table 1: 100 mm2 top / 2500 mm2 back) | 40 | 0.650 | 92.0 | +33.0 |
| 5.00 V nominal | worst-case design (estimate) 0.35 A | 80 C/W (AMS Table 1: 100 mm2 top / 2500 mm2 back) | 50 | 0.650 | 102.0 | +23.0 |
| 5.00 V nominal | worst-case design (estimate) 0.35 A | 65 C/W (AMS Table 1: 225 mm2 top / 2500 mm2 back) | 40 | 0.650 | 82.2 | +42.8 |
| 5.00 V nominal | worst-case design (estimate) 0.35 A | 65 C/W (AMS Table 1: 225 mm2 top / 2500 mm2 back) | 50 | 0.650 | 92.2 | +32.8 |
| 5.00 V nominal | worst-case design (estimate) 0.35 A | 55 C/W (AMS Table 1: >=1000 mm2 top / 2500 mm2 back) | 40 | 0.650 | 75.8 | +49.2 |
| 5.00 V nominal | worst-case design (estimate) 0.35 A | 55 C/W (AMS Table 1: >=1000 mm2 top / 2500 mm2 back) | 50 | 0.650 | 85.8 | +39.2 |
| 5.25 V (+5 %) | typical average (estimate) 0.12 A | 95 C/W (SK datasheet SOT-223, minimal copper) | 50 | 0.292 | 77.7 | +47.3 |
| 5.25 V (+5 %) | typical average (estimate) 0.12 A | 80 C/W (AMS Table 1: 100 mm2 top / 2500 mm2 back) | 50 | 0.292 | 73.3 | +51.7 |
| 5.25 V (+5 %) | typical average (estimate) 0.12 A | 65 C/W (AMS Table 1: 225 mm2 top / 2500 mm2 back) | 50 | 0.292 | 69.0 | +56.0 |
| 5.25 V (+5 %) | typical average (estimate) 0.12 A | 55 C/W (AMS Table 1: >=1000 mm2 top / 2500 mm2 back) | 50 | 0.292 | 66.0 | +59.0 |
| 5.25 V (+5 %) | sustained Wi-Fi activity (estimate) 0.25 A | 95 C/W (SK datasheet SOT-223, minimal copper) | 50 | 0.545 | 101.8 | +23.2 |
| 5.25 V (+5 %) | sustained Wi-Fi activity (estimate) 0.25 A | 80 C/W (AMS Table 1: 100 mm2 top / 2500 mm2 back) | 50 | 0.545 | 93.6 | +31.4 |
| 5.25 V (+5 %) | sustained Wi-Fi activity (estimate) 0.25 A | 65 C/W (AMS Table 1: 225 mm2 top / 2500 mm2 back) | 50 | 0.545 | 85.4 | +39.6 |
| 5.25 V (+5 %) | sustained Wi-Fi activity (estimate) 0.25 A | 55 C/W (AMS Table 1: >=1000 mm2 top / 2500 mm2 back) | 50 | 0.545 | 80.0 | +45.0 |
| 5.25 V (+5 %) | worst-case design (estimate) 0.35 A | 95 C/W (SK datasheet SOT-223, minimal copper) | 40 | 0.740 | 110.3 | +14.7 |
| 5.25 V (+5 %) | worst-case design (estimate) 0.35 A | 95 C/W (SK datasheet SOT-223, minimal copper) | 50 | 0.740 | 120.3 | +4.7 |
| 5.25 V (+5 %) | worst-case design (estimate) 0.35 A | 80 C/W (AMS Table 1: 100 mm2 top / 2500 mm2 back) | 40 | 0.740 | 99.2 | +25.8 |
| 5.25 V (+5 %) | worst-case design (estimate) 0.35 A | 80 C/W (AMS Table 1: 100 mm2 top / 2500 mm2 back) | 50 | 0.740 | 109.2 | +15.8 |
| 5.25 V (+5 %) | worst-case design (estimate) 0.35 A | 65 C/W (AMS Table 1: 225 mm2 top / 2500 mm2 back) | 40 | 0.740 | 88.1 | +36.9 |
| 5.25 V (+5 %) | worst-case design (estimate) 0.35 A | 65 C/W (AMS Table 1: 225 mm2 top / 2500 mm2 back) | 50 | 0.740 | 98.1 | +26.9 |
| 5.25 V (+5 %) | worst-case design (estimate) 0.35 A | 55 C/W (AMS Table 1: >=1000 mm2 top / 2500 mm2 back) | 40 | 0.740 | 80.7 | +44.3 |
| 5.25 V (+5 %) | worst-case design (estimate) 0.35 A | 55 C/W (AMS Table 1: >=1000 mm2 top / 2500 mm2 back) | 50 | 0.740 | 90.7 | +34.3 |

Conclusions: at the typical estimate the margin is large; for the 0.35 A worst-case estimate at 50 °C ambient with minimal copper, TJ reaches ≈ 112–120 °C (only 5–13 °C margin). **Layout requirement for the next stage: AMS1117 tab on ≥ 225 mm² top copper connected to +3.3V with a ground/back-side copper area** (brings worst case to ≈ 92–98 °C). Thermal measurement: NOT PERFORMED.

Dropout: SK datasheet lists 1.25 / 1.35 / 1.45 V at 100 / 500 / 800 mA (column min/typ/max not legible in the LCSC copy — treated as maximum); AMS DS1117: 1.3 V max at 0.8 A. With a 4.75 V adapter and 1 A board input current, series drops (F1 ≤ 0.070 Ω, jack ≤ 0.050 Ω) leave ≈ 4.63 V at the AMS1117 input → 1.33 V headroom, **marginal against 1.3–1.35 V dropout**. A 5.0 V adapter gives 1.58 V. Risk: +3.3V can sag during audio peaks with a low adapter. Decision OPEN: require ≥ 5.0 V adapter, or replace AMS1117 by a lower-dropout regulator in a later revision.

## 4. F1 footprint — fabricator rules
No PCB fabricator selected → solder-mask and paste review against fabricator rules is **OPEN (manufacturing check)**. No process limits assumed (details in FOOTPRINT_VERIFICATION_revB5.md §5).

## 5. 5 V input protection (unchanged, explicit)
The present 5 V input circuit (F1 MF-MSMF200/16X + D1 SMBJ5.0A) is **not guaranteed to protect against a 9–12 V adapter or reverse polarity**. External certified isolated 5 V centre-positive adapter only.

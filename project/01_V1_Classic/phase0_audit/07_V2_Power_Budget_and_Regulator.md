# 07 — V2 Power Budget and Regulator Selection

All numbers are **desk estimates [CALC]** from datasheet values; they must be confirmed by measurement in Phase 2.

## 1. Architecture
```
USB-C VBUS (external certified 5 V adapter) ─▶ TVS ─▶ eFuse (OVP + I_LIM) ─▶ 5V_SYS ─┬─▶ MAX98357A VDD (bulk 220–470 µF + 10 µF + 0.1 µF)
                                                                                   ├─▶ 5 V display option (if used)
                                                                                   └─▶ AP63203 buck ─▶ 3V3 ─▶ ESP32-S3, SD, RTC, PCF8574, I²C, LEDs
CR2032 ─▶ DS3231 VBAT (no charging)
```
Audio (5 V) and digital (3.3 V) loads separated: amplifier current does not flow through the buck; star connection of grounds at the input capacitor; amplifier bulk capacitor at the amp.

## 2. 3.3 V rail
| Load | Peak (mA) | Basis |
|---|---|---|
| ESP32-S3 Wi-Fi TX (802.11b, 21 dBm) | 340 | [DS ESP32-S3 datasheet] |
| microSD read | 100 | [spec typical, verify] |
| Display logic (budget) | 40 | [UNVERIFIED, display-dependent] |
| PCF8574 + 3 LEDs sunk at 2 mA | 7 | [CALC] |
| DS3231 active | < 1 | [DS] |
| I²C pull-ups (2 × 4.7 kΩ) | 1.4 | $2\cdot\frac{3.3}{4700}$ [CALC] |
| **Total peak** | **≈ 490** | ≥ Espressif minimum 500 mA requirement → design rail for 2 A |

## 3. 5 V rail
- Buck input current at 490 mA/3.3 V, assumed 88 % efficiency: $\frac{3.3\cdot 0.49}{0.88\cdot 5}\approx 0.37\,A$ [CALC].
- MAX98357A at 3.2 W into 4 Ω, assumed 85 % efficiency (datasheet gives 92 % at 8 Ω/1 W): $\frac{3.2}{0.85\cdot 5}\approx 0.75\,A$ average at full sine power [CALC]. With 8 Ω at 1.8 W: ≈ 0.40 A. Short transients up to the 2.8 A internal current limit are possible [DS].
- Optional 5 V LCD backlight: ≈ 30 mA [UNVERIFIED].
- **Worst-case continuous ≈ 0.37 + 0.75 + 0.03 ≈ 1.15 A (4 Ω)**, ≈ 0.8 A (8 Ω).
- **Adapter requirement: 5 V ≥ 2 A (recommend 5 V / 3 A USB-C).** USB default power (500/900 mA) is not sufficient for full volume.
- Firmware reads CC voltage (with a 10 % Rd: Default ≈ 0.28–0.61 V, 1.5 A ≈ 0.75–1.16 V, 3 A ≈ 1.37–2.04 V [research/usbc.md; confirm thresholds against the USB Type-C specification tables]) and caps volume when the source only advertises Default/1.5 A.

## 4. Regulator comparison
| Option | Vin range | Iout | Dissipation at 0.5 A out | Verdict |
|---|---|---|---|---|
| AMS1117-3.3 (V1) | — | 1 A | $(5-3.3)\cdot 0.5 = 0.85\,W$ + 5 mA Iq [CALC] | Rejected: heat, dropout up to 1.3 V |
| AP2112K-3.3 | 2.5–6 V | 0.6 A | 0.85 W in SOT-23-5 | Rejected: no margin over 490 mA, thermal |
| TLV75733P LDO | 1.45–5.5 V | 1 A | 0.85 W | Rejected: thermal in small packages |
| TLV62569 buck | 2.5–5.5 V | 2 A | ≈ 0.2 W at ~90 % [CALC] | Good, but Vin max 5.5 V close to USB max → needs OVP |
| **AP63203WU buck** | **3.8–32 V** | **2 A** | ≈ 0.2 W [CALC] | **Selected**: fixed 3.3 V, large OV margin, 3.9 µH + 2×22 µF |

## 5. Decoupling (to be finalised with datasheets in Phase 4)
- ESP32-S3 module: 10 µF + 0.1 µF at 3V3 pin, EN RC 10 kΩ/1 µF [DS Espressif checklist].
- MAX98357A: 0.1 µF + 10 µF at VDD [DS] + bulk 220–470 µF on 5V_SYS near the amp [CALC, verify by droop test].
- DS3231: 0.1–1 µF at VCC [DS].
- AP63203: input 10 µF + 0.1 µF, output 2 × 22 µF [DS].

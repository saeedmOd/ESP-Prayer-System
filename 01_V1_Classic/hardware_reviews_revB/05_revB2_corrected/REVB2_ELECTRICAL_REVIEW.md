# V1 Rev B2 — Electrical Review (schematic level)

**Classification of everything in this document: SCHEMATIC REVIEW + DESK CALCULATION.** No PCB work, no physical test.
Working copy: EasyEDA project `Dfplayer_Athan_V1_revB`, sheet `cb058f48a0ce438184a6d0da95785d86` (rev B2 saved in the same working copy).
Original `Dfplayer_Athan_AC` schematic and `PCB_Dfplayer_Athan copy` PCB: unchanged (see §10).

## 1. 5 V input protection (item 1)
Circuit: `DC12 pin 1 (VIN_5V_RAW) -> F1 -> +5V`, `D1 (K) on +5V, (A) on GND`. Nothing is connected ahead of F1.
- **F1 Bourns MF-MSMF200/16X** (1812 PTC): Ihold 2.00 A / Itrip 3.50 A at 23 °C, derated Ihold 1.68 A at 50 °C and 1.48 A at 60 °C; Vmax 16 V; R ≤ 0.070 Ω, so about 0.11 V drop at 1.5 A. [DS]
  The 16 V rating means a tripped PTC can hold off a full 12 V adapter even if D1 is open. [DS]
- **D1 Littelfuse SMBJ5.0A**: VR 5.0 V, VBR 6.40–7.00 V, VC 9.2 V at 65.3 A, IR ≤ 800 µA at 5.0 V, PPPM 600 W. [DS] It does not conduct at a 4.75–5.25 V supply; it clamps ESD/hot-plug transients.
- **Wrong adapter (e.g. 12 V):** D1 avalanches at ≥ 6.4 V and the current rises until F1 trips (> 3.5 A at 23 °C). [CALC]
  **Limitation:** an adapter that cannot deliver > 3.5 A may not trip F1. D1 then dissipates about 7 V × I_adapter, above its 5 W steady-state rating (infinite heat sink), so D1 is sacrificial and +5V may sit at about 7–9 V until it fails short. The PTC + TVS combination limits damage; it does not guarantee survival of the 5 V loads. [CALC, UNVERIFIED]
- **Reverse polarity:** D1 conducts forward (about −1 V on +5V) until F1 trips. Same caveat. [CALC, UNVERIFIED]
- **Marking:** schematic notes "5V ONLY (centre +)". **Silkscreen "5V ONLY ⊕ centre" next to DC12 is a PCB requirement** (not yet applicable — PCB not updated).
- **Load estimate for fuse sizing** (not measured): ESP-12F supply requirement ≥ 500 mA peak [DS Ai-Thinker], DFPlayer driving a speaker (several hundred mA peaks, [UNVERIFIED]), LCD backlight, buzzer, LEDs. Estimated peak about 1.3–1.5 A, average much lower. 1.68 A hold at 50 °C gives limited margin → **measure input current during Athan playback at maximum volume** (validation item).
- Note: DFPlayer manual lists VCC 3.2–5.0 V; a 5.25 V adapter is above that. Specify a regulated 5.0–5.1 V adapter.

## 2. A0 divider (item 2)
R11 = 100 kΩ 1 % (top, existing AECR1206F100KK9), R9 = **22 kΩ 1 %** (bottom, was 47 kΩ). ADC range 0–1.0 V [DS Ai-Thinker Table 2.2].
Design input: `ADC_EX` on ICSP pin 5, which sits next to +5V on the same header, so the worst case is taken as **5.25 V** (5 V + 5 %).

| Case | Result |
|---|---|
| nominal, 5.00 V in | 0.902 V |
| nominal, 3.30 V in | 0.595 V |
| **worst case**: 5.25 V in, R9 +1 %, R11 −1 % | **0.962 V ≤ 1.0 V** |
| max input keeping worst case ≤ 1.0 V | 5.46 V |
| old 47 kΩ, worst case at 3.3 V / 5.25 V | 1.070 V / 1.701 V (out of range) |

Source impedance seen by TOUT about 18 kΩ. Espressif doesn't specify a source-impedance requirement; a 100 nF capacitor at TOUT can be added if readings are noisy (not added). [UNVERIFIED]
Inputs above about 5.45 V are not protected.

## 3. I²C above 3.6 V (item 3)
ESP8266 inputs: VIH max 3.6 V [DS]. The LCD backpack must run at 5 V (HD44780 contrast), and its pull-ups (if fitted) go to 5 V.
Solution: **TI PCA9306 (U2)**, per TI SCPS113O Fig. 9-1:
- VREF1 = +3.3V; VREF2 and EN tied together, 200 kΩ (R21) to +5V, 100 pF (C14) to GND.
- Low side SCL1/SDA1 = GPIO5/GPIO4 with R23/R22 4.7 kΩ to +3.3V.
- High side SCL2/SDA2 = SCL_5V/SDA_5V with R25/R24 10 kΩ to +5V, plus the LCD backpack.

| Check | Value |
|---|---|
| VREF2 − VREF1 ≥ 0.6 V | 5.0 − 3.3 = 1.7 V ✔ [DS] |
| pull-up rails on GPIO4/GPIO5 | only +3.3V (rule-checked) ✔ |
| sink current when the ESP pulls low (incl. an assumed 4.7 kΩ backpack pull-up) | 2.34 mA ≤ 3 mA (I²C standard mode) and ≤ 6 mA PCA9306 IPASS ✔ [CALC] |
| rise time, 4.7 kΩ, 100 pF assumed | about 0.40 µs ≤ 1 µs (100 kHz) ✔ [CALC] |

Firmware is unaffected: the same GPIO4/GPIO5 bus and the same LCD address.

## 4. ESP-12F VCC decoupling (item 4)
C16 100 nF X7R ≥ 16 V (0603) between +3.3V and GND, alongside the C13 100 µF bulk capacitor. **PCB requirement:** C16 within about 3 mm of pad 8 (VCC) with a short return to pad 9 (GND). [DS Ai-Thinker application circuit: 10 µF + 100 nF]

## 5. AMS1117 footprint and copper (item 5)
- Package checked against the AMS DS1117 datasheet: SOT-223, **1 GND/ADJ, 2 VOUT, 3 VIN, TAB = VOUT**. [DS]
- Footprint `SOT-223_L6.5-W3.5-P2.30-LS7.0-BR` (from the PCB snapshot): pads 1–3 are 1.09 × 2.16 mm at 2.29–2.31 mm pitch, tab pad 4 is 3.51 × 2.16 mm, and the pad-row spacing is 6.20 mm. That is consistent with SOT-223 (2.3 mm pitch, LS 7.0 mm), so **the footprint itself is correct**. [SCHEMATIC REVIEW]
- **Defect fixed:** TAB (pad 4) had no net. It is now on +3.3V, so the PCB will give the tab output copper for heat spreading.
- Dissipation (assumed 150 mA average, 500 mA Wi-Fi peaks): 0.29 W average (about 26 °C rise at 90 °C/W), 0.98 W peak. → PCB needs a generous +3.3V copper area on the tab; measure temperature. [CALC, UNVERIFIED]
- Output capacitor: the datasheet characterises a 22 µF tantalum part. C4 is a 100 µF aluminium electrolytic (RVT0J101M0605) whose ESR has **not** been checked against the regulator's stability requirement. [UNVERIFIED — open]

## 6. DFPlayer UART resistors R16 and R1 (item 6) — justification for 10 kΩ → 1 kΩ
Levels: ESP VOL ≤ 0.1·VDD = 0.33 V and IMAX 12 mA [DS]; ESP VIL ≤ 0.25·VDD = 0.825 V [DS]; DFPlayer VIL ≤ 0.3·VDD = 0.99 V [YX5200 manual via DFRobot, verify].
A series resistor Rs fighting a pull-up Rpu still passes a valid LOW only if

$$R_{pu} \ge R_s \cdot \frac{V_{DD} - V_{IL}}{V_{IL} - V_{OL}}$$

| Path | Pull-up present? | Rs = 10 kΩ needs Rpu ≥ | Rs = 1 kΩ needs Rpu ≥ |
|---|---|---|---|
| ESP GPIO14 → R16 → DFPlayer RX | not documented by DFRobot (unknown) | 35 kΩ | 3.5 kΩ |
| DFPlayer TX → R1 → ESP GPIO12 | **yes**: EspSoftwareSerial sets the RX pin `INPUT_PULLUP` (verified in library source); Espressif does not specify its value | 50 kΩ | 5.0 kΩ |

With 10 kΩ, correct LOW detection depends on unspecified internal pull-ups being ≥ 35–50 kΩ; with 1 kΩ the requirement drops tenfold.
1 kΩ also matches the DFRobot recommendation [DS manual] and the repository wiring docs.
Current is still limited: 3.3 V / 1 kΩ = 3.3 mA < 12 mA IMAX. Timing: 1 kΩ × about 20 pF ≈ 20 ns ≪ 104 µs bit time at 9600 Bd.
**R1 was also changed** (same analysis; it has the stronger argument because the pull-up is known to be enabled). Both changes are reversible in the working copy and need bench confirmation.

## 7. OLED SCL / TX conflict (item 7)
Before: OLED header SCL on TXD0 (GPIO1). The firmware writes its debug log on Serial at 115200 Bd, so every log line clocked the OLED. The OLED's SDA was shared with the LCD bus, so these spurious clocks could corrupt LCD transactions. TX is also the programming/ICSP line.
After: OLED SCL → GPIO5 and OLED VCC → +3.3V, so the OLED's own pull-ups go to 3.3 V. TXD0 now connects only to ICSP pin 1. OLED (0x3C typ.) and LCD backpack (0x27/0x3F) addresses don't collide. Note: the firmware has no OLED driver today.

## 8. Net naming and duplicate LED (item 8)
- `GPIO3` → **EN** (ESP pad 3, R3, R19, button "27", BUTTON2 pin 2) and `GPIO1` → **RESET** (ESP pad 1); no GPIO-named control nets remain.
- Duplicate 5 V indicator: the "1V" LED with R4 = 100 Ω ran at about 29 mA typical and up to 35 mA (5.25 V, Vf 1.8 V, R −1 %), against the LED's If max of 30 mA [DS]. **Removed "1V" + R4**; kept POWER1 + R8 1 kΩ: 2.3–3.5 mA. The 3.3 V LED (R5 100 Ω) stays at ≤ 15 mA. [CALC]

## 9. Verification performed (schematic level)
- Rule-based ERC on EasyEDA's netlist: **34/34 PASS** (`ERC_report_revB2.txt`). Covered:
  - protection topology, divider, I²C domains, OLED, C16, AMS1117 tab, UART, net names, LED;
  - all six boot straps (Ai-Thinker Table 2.3);
  - no rail merges, no new single-pin nets, all pins of new parts connected.
- Structural check: 55 findings (rev B: 59); none new.
- Netlist diffs: `netlist_diff_revB_to_revB2.txt`, `netlist_diff_original_to_revB2.txt`.

## 10. Originals unchanged
See the confirmation section of the hand-off (netlist and source comparison of `Dfplayer_Athan_AC/Sheet_1` and `PCB_Dfplayer_Athan copy`).

## 11. Open items before PCB layout approval
1. Bind every hand-drawn symbol (F1, D1, U2, R21–R25, C14, C16) to verified library parts and footprints; fix the MPN/LCSC fields of R9, R16 and R1 (BOM delta).
2. Confirm the DC005 jack grade and current rating; specify the adapter (5.0–5.1 V regulated, certified, isolated, ≥ 2 A).
3. Check C4's ESR against the AMS1117 stability requirement (or add the datasheet's 22 µF tantalum).
4. Decide whether wrong-adapter protection must be guaranteed. If so, an over-voltage load switch is needed (a design change, not approved).
5. Bench-measure: input current at full volume, AMS1117 temperature, UART at 1 kΩ, I²C levels with the actual LCD backpack and OLED.

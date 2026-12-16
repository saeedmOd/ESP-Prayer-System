# P1-11 Room Mini audio: TLV320DAC3100 evaluation and alternatives

Status: **Evaluation only — not a component selection; no circuit or PCB.**
Tags: [V-DS] read directly in the manufacturer PDF in `datasheets/` · [DS] manufacturer document via search summary (re-read before selection) · [S] distributor/secondary · [C] calculated · [A] assumption · [OPEN].

## 1. Room Mini audio requirements (from the owner's brief)
Internal speaker; 3.5 mm headphone output (grounded TRS, **not** from a BTL output); automatic speaker mute on headphone insertion; independent speaker and headphone volume; protection and filtering; ESP32-C3 (one I²S, about 13 usable GPIO with USB kept).

## 2. TLV320DAC3100 (TI, SLAS671C, Jan 2017) [V-DS: `datasheets/tlv320dac3100_SLAS671.pdf`]
| Item | Datasheet value |
|---|---|
| Package | 32-VQFN, 5 × 5 mm (RHB) |
| Supplies | AVDD 2.7–3.6 V; **DVDD 1.65–1.95 V** (separate 1.8 V rail needed); IOVDD 1.1–3.6 V; SPKVDD 2.7–5.5 V (SPKVDD ≥ AVDD); HPVDD (3.3 V in spec conditions) |
| Digital audio | I²S, LJ, RJ, DSP, TDM; PLL input from MCLK, **BCLK or GPIO1** (MCLK not required) |
| Control | I²C, fixed 7-bit address `0011000` (0x18); RESET pin |
| Speaker | mono Class-D BTL: **1 W / 1.5 W / 2.5 W into 4 Ω at SPKVDD 3.6 / 4.3 / 5.5 V, THD 10 %, class-D gain 18 dB**; 1.6 W into 8 Ω (feature list) |
| Headphone | stereo class-A/B, **60 mW into 16 Ω, 20 mW into 32 Ω at THD+N −60 dB**; SNR 95 dB typ (80 dB min) A-weighted; full scale 0.707 Vrms |
| Detection | headphone detection (headset detect via MICDET/GPIO1 function, register-reported / interrupt) |
| Volume | digital volume +24 dB…mute; **separate analog attenuation 0…−78 dB in 0.5 dB steps for HPL, HPR and speaker; separate driver gains** (HP 0–9 dB, Class-D 6–24 dB) → independent speaker and headphone volume in hardware |
| Extras | de-pop / soft start; 25 processing blocks (EQ, DRC); beep generator; full power-down control |

**Speaker power on USB 5 V [C]:** the 2.5 W figure is at 5.5 V. At SPKVDD = 5.0 V, \(P \approx 2.5 \times (5.0/5.5)^2 \approx 2.07\) W; at 4.75 V (USB lower limit) \(\approx 1.86\) W, both at 10 % THD. This scaling is an approximation; measure in P3. **The D9 target of 3 W / 4 Ω (set for V2) is not reached.** For Room Mini about 1–2 W is assumed adequate [A — owner to confirm].

## 3. Alternatives
| Option | Speaker | Headphone | Jack detect | Independent volume | Extra rails | Price (qty 1 / 100) [S] | Status |
|---|---|---|---|---|---|---|---|
| **A. TLV320DAC3100** | 2.07 W/4 Ω @5 V [C] | 60 mW/16 Ω [V-DS] | yes | yes (analog per output) | 1.8 V DVDD LDO | DigiKey $2.34 / $1.41 (TI direct out of stock at query time) | active [S] |
| B. NAU88C22 (Nuvoton) | 1 W/8 Ω [DS] | 40 mW/16 Ω [DS] | via codec GPIO [DS] | yes (codec) [DS] | [OPEN] | LCSC $1.19 / $0.61; DigiKey $2.41 / $1.45 | active [S]; MCLK requirement [OPEN] |
| C. WM8960 (Cirrus) | 1 W/8 Ω per ch [DS] | 40 mW/16 Ω [DS] | yes [DS] | yes | [OPEN] | DigiKey lists **obsolete** [S] | **reject** (lifecycle) |
| D. MAX98357A + PCM5102A + HP amp (e.g. TPA6132A2) | 3.2 W/4 Ω @5 V, 10 % THD [DS] | via HP amp | discrete switch → GPIO | **no** shared hardware volume (MAX98357A gain pins only); software volume applies to both paths unless the HP amp has its own control | none extra | MAX98357A LCSC $1.26 [S]; others [OPEN] | 3 ICs, more area |
| E. ES8311 + Class-D amp + HP amp | external amp | external | external | partial | [OPEN] | [OPEN] | more parts; ES8311 mono [DS] |

## 4. GPIO / bus impact on ESP32-C3 (Room Mini) [C]
| Option | I²S pins | I²C | Extra GPIO | Total new pins |
|---|---|---|---|---|
| A | 3 (BCLK, WCLK, DIN; no MCLK) | shared (0x18) | RESET 1 (could share with a board-reset RC [A]); headset-detect interrupt 0–1 (or polled over I²C) | **4–5** |
| B | 3 (+1 if MCLK needed [OPEN]) | shared | 0–1 | 3–5 |
| D | 3 shared by both chips | none | SD_MODE 1, XSMT 1, HP-amp enable 0–1, jack switch 1 | 6–7 |
Option A frees the "amp shutdown" pin of the earlier budget (mute by register) and keeps Room Mini within the 13-pin budget **when combined with the I²C expander** for card-detect/LED/button (01 §2, audit §D.3).

## 5. Power [C/A]
- Speaker path at about 2 W output, Class-D efficiency assumed 85 %: \(\frac{2.07}{0.85 \times 5} \approx 0.49\) A from 5 V.
- Headphone path: ≤ 60 mW per channel; negligible for the supply budget.
- Quiescent / idle currents: not extracted yet [OPEN — read the datasheet power table and TI app note SLAA468].
- Extra 1.8 V LDO for DVDD: small (tens of mA [A]).

## 6. Fit against Room Mini requirements
| Requirement | A (TLV320DAC3100) |
|---|---|
| Internal speaker | yes, ≈ 1.9–2.1 W/4 Ω at 4.75–5 V [C] |
| 3.5 mm headphone, grounded | yes — class-A/B HP driver (common-mode / AC-coupling arrangement per datasheet application section [OPEN: choose cap-less vs AC-coupled]) |
| Auto speaker mute on insertion | yes — detection + firmware routing (or register-level) |
| Independent volumes | yes — separate analog attenuators |
| Protection / filtering | per datasheet layout guidance + ESD on the jack, ferrites on the speaker [OPEN — designed in schematic phase] |
| GPIO budget on C3 | fits with an I²C expander |
| Assembly | VQFN-32 with thermal pad → reflow assembly (e.g. PCBA service); not hand-solder friendly |

**Preliminary ranking:** A > B > D > E; C rejected. Before selection: P3 bench test with the Adafruit TLV320DAC3100 breakout (#6309) — output power at 5 V into the chosen speaker, HP noise/pop, detection behaviour, current consumption — plus NAU88C22 datasheet verification (MCLK, rails) as a second source.

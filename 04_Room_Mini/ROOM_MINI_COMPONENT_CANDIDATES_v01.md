# Room Mini — component candidates for fit check v01

Date: 2026-12-07 · Status: **comparison list — nothing chosen, purchased or modelled as final.**
Reference layout: `04_Room_Mini/CAD/ROOM_MINI_ENCLOSURE_v00_layout.FCStd` (unchanged). Working copy for fit checks: `04_Room_Mini/CAD/ROOM_MINI_ENCLOSURE_v01_fit_check.FCStd` (identical geometry, only its label renamed).

Tags: **[V]** read from the manufacturer PDF stored in `04_Room_Mini/datasheets/` · **[W]** from the product page or a search summary only (re-check before use) · **[!]** conflict with the v00 layout.

---

## 1. OLED 1.3" 128 × 64 (priority 1)

| Candidate | Driver / interface | Size (mm) | Visible / active area | Mounting | Price / where | Datasheet | Fit vs v00 placeholder (36 × 34) |
|---|---|---|---|---|---|---|---|
| **Generic ZJY051 module** | SH1106, I2C 4-pin, 3.3–5 V [V] | 35.4 × 33.5 [V] | panel family 34.5 × 23.0 × 1.4, active 29.42 × 14.7 (same 1.3" glass class, see Waveshare sheet) [V] | holes: not stated → measure | low cost, AliExpress/local | `OLED_ZJY051_1.3in_4pin.pdf` (spec sheet, no full mechanical drawing) | ✅ fits |
| **Adafruit #938** (STEMMA QT) | SSD1306, I2C/SPI | 35.6 × 33.0 × 6.2 [W] | 29.42 × 14.70 [W] | 4 × Ø2.5 at 30.5 × 28 [W] | ≈ $19.95, Adafruit | product page + EagleCAD files | ✅ fits; best documented |
| **Waveshare 1.3inch OLED (B)** | SH1106, I2C/SPI, 8-pin | 40.5 × 37.5 [W] | panel 34.5 × 23.0 × 1.4, active 29.42 × 14.7 [V] | per Waveshare drawing [W] | ≈ $7, Waveshare | `OLED_Waveshare_1.3in_SH1106.pdf` (panel spec) | [!] module larger than placeholder; touches the speaker zone |
| LaskaKit LA141084W | SH1106, I2C (Qwiic) | 34 × 36 [W] | not stated | not stated | ≈ $7.5, LaskaKit | none found | ✅ fits, poor documentation |

**Suggestion for the fit check:** Adafruit #938 for the first prototype (published hole pattern and CAD), with the generic SH1106 module as the low-cost option once a sample has been measured. Note: OLED burn-in on an always-on clock → pixel shift + night dimming in firmware.

## 2. Rotary encoder for the top thumb-wheel (priority 2)

| Candidate | Type | Detents / pulses | Push switch | Life | Mounting | Price | Datasheet |
|---|---|---|---|---|---|---|---|
| **Bourns PEC11R** (e.g. family of PEC11R-4220K-S0024) | 12 mm mechanical incremental | 0 / 18 / 24 detents [V] | yes (travel 0.5 ± 0.3 mm) [V] | rotation 30,000 cycles min, switch 20,000 cycles min [V] | THT; ordering table lists vertical/side-facing 7 mm and 10 mm and horizontal terminal options [V] — **exact code for "shaft parallel to the top board" must be read from the drawing** | ≈ $1.5–3 [W] Mouser/DigiKey/LCSC | `ENC_Bourns_PEC11R.pdf` |
| **Alps Alpine EC12E** | 12 mm, insulated shaft | 12 or 24 [V] | with / without (e.g. EC12E24104A6 = without) [V] | 30,000 cycles [V] | THT, shaft 15–25 mm or hollow [V] | ≈ $1–1.6 [W] | `ENC_Alps_EC12E_EC12D.pdf` |
| Alps Alpine EC11E | 11 mm | per code | check code (e.g. EC11E15244G1 with switch) [W] | 15,000 cycles [W] | THT | ≈ $1–2 [W] | `ENC_Alps_EC11E.pdf` |
| Mouse scroll-wheel encoder (TTC/Kailh 11–12 mm) + separate tact switch | roller encoder | ≈ 24 | via separate switch under the wheel | not documented | THT | very low | weak / no manufacturer datasheet |

**Suggestion:** Bourns PEC11R in the side-facing version (shaft parallel to the top board) with a printed knurled wheel Ø ≈ 20 mm on the 6 mm shaft. In v00 the wheel centre sits ≈ 10.9 mm above the top board, which is close to the "10 mm" side-facing option. This must be confirmed on the Bourns drawing before any slot is cut. Life of 30k rotations / 20k presses is adequate for daily use, but switch wear should be watched.

## 3. Speaker ≈ 40 mm (priority 3)

| Candidate | Shape | Z / power | Fs / SPL | Size | Datasheet | Fit vs v00 (Ø40 × 20 deep placeholder) |
|---|---|---|---|---|---|---|
| **Visaton K 40 – 8 Ω (Art. 2840)** | round Ø40, Mylar, metal basket, IP65 front [V] | 8 Ω, 1 W rated / 2 W max [V] | Fs 520 Hz, 83 dB (1 W/1 m), 350–6000 Hz [V]; cutout Ø36.5 [V] | very flat (≈ 4.5 mm [W]) | `SPK_Visaton_K40_8ohm.pdf` | ✅ fits, frees a lot of depth |
| Same Sky CMS-40558N-L152 | round Ø40 | 8 Ω, 0.5 W rated / 1 W max [W] | Fs 500 Hz, 90 dB [W] | height 5.5 [W] | PDF download blocked (SSL) — product page | ✅ fits; quieter power rating |
| **PUI Audio AS04004PO-2-R** | **oval 40 × 28.5** [V] | **4 Ω, 3 W rated / 4 W max** [V] | Fs 420 Hz ± 20 % [V], ≈ 78 dB @ 1 W/1 m [V] | height 11.7 [W] | `SPK_PUI_AS04004PO-2-R.pdf` | ✅ fits (needs oval grille); loudest option |
| Same Sky CMS-402811-28SP | rectangular 40 × 28 | 8 Ω, 2 W / 3 W [W] | Fs 450 Hz, 84 dB [W] | height 11.5 [W] | PDF download blocked (SSL) | ✅ fits |

**Suggestion:** for a round 40 mm grille, use the Visaton K 40 (8 Ω; firmware limits power to about 1 W). If you want more volume for a loud Athan, the PUI AS04004PO-2-R oval (4 Ω, 3 W) suits the MAX98357A better, but the grille becomes oval. A small closed rear chamber improves bass; Fs ≈ 420–520 Hz means voice will be clear and bass weak.

## 4. Battery 1S LiPo with protection (priority 4)

| Candidate | Capacity | Max size (mm) | Protection | Temperatures | Datasheet | Fit vs v00 bay (8 × 30 × 40) |
|---|---|---|---|---|---|---|
| EEMB **LP803450** | 1400 mAh (min 1300) [V] | 51 × 34.5 × 8.3 [V] | PCM included (spec §6) [V] | charge 0–45 °C, discharge −20–60 °C [V] | `BAT_EEMB_LP803450_spec.pdf` | [!] **does not fit** (51 mm long vs 40 mm bay) |
| **LP603040** class (EEMB / LiPol Battery) | 650–750 mAh [W] | 40 × 30 × 6 [W] | PCM typical [W] | 0–45 / −20–60 °C [W] | maker datasheets, e.g. lipobattery.us LP603040 730 mAh [W] | ✅ fits with margin |
| LP803040 class | ≈ 1000 mAh [W, not verified] | 40 × 30 × 8 [W] | check | check | not yet found from a manufacturer | ✅ fits exactly — confirm max dimensions incl. PCM |

**Suggestion:** an LP603040 or LP803040 class cell from a maker that publishes a PCM spec, UN38.3 and IEC 62133 (e.g. EEMB). Fitting the 1400 mAh LP803450 would need about 12 mm more depth or a different orientation. Always state the maximum dimensions including the PCM and wires, and add an NTC sensor on the cell (charger IC with a temperature input).

## 5. STOP / MUTE key (priority 5)

| Candidate | Size | Force | Travel | Life | Note | Datasheet |
|---|---|---|---|---|---|---|
| **Omron B3F-4050** | 12 × 12, projected plunger 7.3 mm [V] | 1.27 N (130 gf) [V] | PT 0.3 +0.2/−0.1 mm [V] | ≈ 1,000,000 (B3F series) [W] | fits B32 key tops [V]; lighter press | `SW_Omron_B3F.pdf` |
| Omron B3F-4055 | 12 × 12, 7.3 mm [V] | 2.55 N (260 gf) [V] | as above | ≈ 1,000,000 [W] | firmer (fewer accidental presses) | `SW_Omron_B3F.pdf` |
| C&K KSC (e.g. KSC222J soft) | sealed, IP67 [W] | 1.5 N [W] | — | 1,000,000 [W] | soft / quiet feel for a bedroom | C&K catalogue (not downloaded) |
| C&K PTS645 | 6 × 6, heights 4.3–13 mm [W] | 1.0–3.6 N [W] | — | 100,000 [W] | small; needs a cap | Mouser link returned HTML, not PDF |

**Suggestion:** Omron B3F-4050 with a printed cap or a B32 key top, or C&K KSC soft-click if a quiet click matters at night.

---

## Next steps (fit check v01)
1. You choose one candidate per row (or approve the suggestions).
2. Get the mechanical drawings and, where possible, a physical sample (calipers).
3. Replace the placeholder sizes in **v01 only** with the datasheet values and re-run the interference check.
4. Only then convert keep-out zones into real openings (display window, grille, wheel slot, STOP hole, USB-C).

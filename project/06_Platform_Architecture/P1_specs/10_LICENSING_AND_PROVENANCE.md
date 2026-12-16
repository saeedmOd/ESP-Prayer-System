# P1-10 Licensing and source provenance (investigation; no LICENSE file added)

Status: **Investigation report — revision 2 (2026-12-05).** Revision 2 records the owner's answers: Q1 origin unknown; Q2/Q3 under owner review; Q4 preserve commercial distribution. No LICENSE file was added and no source was modified. Per the owner's instruction, the prayer engine is not published, redistributed or substantially modified until its origin and licence are settled.
Tags: [V] verified from repository/fetched source · [S] secondary · [A] assumption · [OPEN].

## 1. Prayer engine provenance (`common/lib/prayer_engine`)

### 1.1 Repository history [V]
| Commit | Date | Committed by (git author field; not proof of authorship) | Change |
|---|---|---|---|
| `b9dd1c8` | 2026-07-29 | saeedmOd | first `PrayerTimes.cpp`: **stub** returning fixed times (comment "مؤقت" = temporary); header declared a `class PrayerTimes` |
| `10bb571` | 2026-08-02 | saeedmOd | **complete engine added in one commit** (+302/−54 lines in `.cpp`, header rewritten): method table, solar formulas, `sunTime`, Asr |
| `4cbbb47` | 2026-08-26 | saeedmOd | "UAE" method entry (18.25/18.13) and `setPrayerTune` |
| `b58148a` | 2026-12-04 | Phase 1 (on owner's behalf) | pure move into `common/lib/` |
No file in the engine has ever carried an author, copyright or licence header. The commits were made under the repository owner's account. **Commit authorship does not establish who wrote the code.** The engine appeared complete in a single commit, which is consistent with code brought in from elsewhere (another project, a tutorial or a code-generation tool) rather than developed incrementally.

**Q1 — origin of the engine: UNKNOWN, pending confirmation and further investigation** (owner statement, 2026-12-05). The engine is **not** attributed to the owner or to anyone else as original work, and it is not described as independently authored.

### 1.2 Comparison with PrayTimes-family code [V: sources fetched to `provenance_evidence/`]
Reference files: `praytimes_v2_cpp_prayertimes.hpp` / `.cpp` (libprayertimes 1.0 C++ port by M. E. Mohammadi Panah, "Based on PrayTimes 1.1 JavaScript", **License: GNU LGPL v3.0** with terms of use "credit … with a link back to PrayTimes.org", "PLEASE DO NOT REMOVE THIS COPYRIGHT BLOCK"), and `praytimes_v2_js_PrayTimes.js` (PrayTimes.js 2.3, H. Zarrabi-Zadeh, **GNU LGPL v3.0**, same terms). Both were fetched from the GitHub mirror `abodehq/Pray-Times`, not from praytimes.org itself. praytimes.org states that version 3.0.0 is MIT [S].

| Element | Engine | libprayertimes C++ (LGPL-3.0) | PrayTimes.js 2.3 (LGPL-3.0) | Assessment |
|---|---|---|---|---|
| Method identifiers and order | `Jafari 0, Karachi 1, ISNA 2, MWL 3, Makkah 4, Egyptian 5, Tehran 6, UmmAlQura 7, UAE 8` (`#define`) | `enum CalculationMethod {Jafari, Karachi, ISNA, MWL, Makkah, Egypt, Custom}` | named object keys, different order | **Same first six identifiers in the same order** as libprayertimes |
| Asr identifiers | `Shafii 0, Hanafi 1` | `enum JuristicMethod {Shafii, Hanafi}` | `'Standard'/'Hanafi'` | identical to libprayertimes |
| High-latitude identifiers | `None 0, MidNight 1, OneSeventh 2, AngleBased 3` | `enum AdjustingMethod {None, MidNight, OneSeventh, AngleBased}` | `'NightMiddle', 'OneSeventh', 'AngleBased'` | **identical** to libprayertimes; the spelling `MidNight` is distinctive |
| Method angles | Jafari 16/14, Karachi 18/18, ISNA 15/15, MWL 18/17, Egypt 19.5/17.5, Tehran 17.7/14, Makkah 18.5/90 min | same values except Makkah 19.0 | same; Makkah 18.5/90 min | public method definitions (facts) |
| Solar position | `L = 280.461 + 0.9856474 d`, `g = 357.528 + 0.9856003 d`, `ε = 23.439 − 0.0000004 d`; day number `367y − ⌊7/4(y+⌊(m+9)/12⌋)⌋ + ⌊275m/9⌋ + d − 730531.5` | `q = 280.459 + 0.98564736 d`, `g = 357.529 + 0.98560028 d`, `ε = 23.439 − 0.00000036 d`; Meeus Julian date | as C++ | **Different coefficients and day-number formula.** The engine's values match the Astronomical Almanac low-precision formulas as published e.g. on Wikipedia "Position of the Sun" [S] |
| Time for angle | `acos((−sin a − sin φ sin δ)/(cos φ cos δ))/15` | same expression | same | standard textbook formula |
| Asr | `atan(1/(shadow + tan|φ−δ|))` | `−arccot(step + tan|φ−δ|)` | same as C++ | same maths, different code |
| Structure | single pass, free functions, file-static state, no iteration, no high-latitude implementation | class, iterative day-portion refinement, high-latitude implemented | object, iterative | **different** |
| Asmaklad Arduino-Prayer-Times (another PrayTimes port) | — | contains `MidNight`; does **not** contain the engine's coefficients or `730531` | — | not the source [V] |

### 1.3 Conclusion (likely source)
- **The public API naming** (calculation-method, Asr and high-latitude identifier sets, including the spelling `MidNight`) very likely derives from the PrayTimes C++ port libprayertimes (LGPL-3.0 + attribution terms) or from code derived from it [A, strong structural evidence].
- **The calculation code** is not a verbatim copy of PrayTimes. It uses different, publicly documented low-precision solar formulas and a different structure; no exact match was found in the sources checked.
- Method angle values are published facts, used by many libraries.
- **Licence risk:** moderate-low for the copied identifiers; unknown for the implementation until the owner answers Q1.

### 1.5 Further investigation (2026-12-05)
| Check | Finding | Class |
|---|---|---|
| Formatting fingerprint vs the rest of the original code base | The engine has the same unusual layout as `v1/firmware/src/prayer.cpp` from the same period: one token per line in expressions, runs of 3+ blank lines (engine 16 runs, prayer.cpp 53; the other original files 0), `float` maths. Share of lines ≤ 3 characters: engine 27.9 %, prayer.cpp 30.4 %, dfplayer.cpp 27.8 %. | [V] measured |
| Interpretation | The engine text passed through the same editing/generation workflow as `prayer.cpp`. It is **not** a verbatim paste of a published, conventionally formatted library file. This does not show who or what produced the logic. | [A] |
| Search: method table `{16,14},{18,18},{15,15},{18,17},{18.5,0},{19.5,17.5},{17.7,14},{18.5,0}` with `MethodConfig {float fajr; float isha;}` and `sunTime()` | No identical code found. Closest: libprayertimes (LGPL-3.0) and its derivatives (asmaklad/Arduino-Prayer-Times, a public Wokwi project) — different struct (`fajr_angle, maghrib_is_minutes, …`), `compute_time()` instead of `sunTime()`, Makkah 19.0 | [S] |
| Search: Fajr 18.25° / Isha 18.13° ("UAE … approx") | Not found in any library or documentation checked; published UAE/Dubai definitions use 18.2°/18.2° | [S] |
| Search: day-number `… − 730531.5` + `noon = 12 − lon/15 − EoT + tz` | No identical prayer-time code found; the solar formulas are the public Astronomical Almanac low-precision set | [S] |
| Code-generation origin | Cannot be confirmed or excluded from the code alone | [OPEN] |

**Licensing implications of the evidence so far**
1. The identifier set copied from libprayertimes (`Jafari…Egypt`, `Shafii/Hanafi`, `None/MidNight/OneSeventh/AngleBased`) is a small, functional API vocabulary. Whether that alone attracts LGPL obligations is a legal question that has not been assessed. Low risk on its own [A].
2. If any part of the implementation was copied from an LGPL-3.0 PrayTimes port, LGPL-3.0 obligations and the PrayTimes terms of use (attribution + link, keep the copyright block) would apply to the engine. No verbatim copy has been found.
3. If the code came from a code-generation tool, the tool provider's terms apply, and generated output may reproduce third-party code. This cannot be ruled out without the original source.
4. Because the origin is unknown, the engine is unsuitable for a commercial product line regardless of its accuracy. Recommendation: **ESP32 products use a replacement engine with a documented licence** (MIT `batoulapps/Adhan` port or `a-saab/PrayerTimes`, or a clean-room implementation from Meeus / Astronomical Almanac formulas with a written design record), validated against official tables in P2. V1 keeps the current engine unchanged (frozen) and unpublished.

### 1.4 Options (owner decision; no change made)
| Option | Effect |
|---|---|
| P-1 Keep the engine for V1 as is (no redistribution change) and add attribution to PrayTimes.org if the owner confirms the derivation | minimal; V1 unchanged until approved |
| P-2 ESP32 family: replace the engine with an implementation of known licence after P2 (e.g. a port of `batoulapps/Adhan`, MIT [V], or `a-saab/PrayerTimes`, MIT [V]), keeping its copyright notice | clean provenance; needs validation against official tables (P2) |
| P-3 Clean-room rewrite from published formulas (Meeus / Astronomical Almanac) | own copyright; effort + validation |
Recommendation: **P-2 for the ESP32 family** and P-1 for V1. The final choice depends on Q1 and on P2 results.

## 2. Third-party components (V1, read from `v1/firmware/.pio/libdeps/nodemcu` and PlatformIO packages) [V]
| Component | Version | Licence found | Note |
|---|---|---|---|
| Arduino ESP8266 core (framework 3.30102.0) | 3.1.2 | **LGPL-2.1** (LICENSE) | linked into every V1 image |
| ESPAsyncWebServer-esphome | 3.4.0 | **LGPL-3.0** (library.json) | |
| ESPAsyncTCP-esphome | 2.0.0 | **LGPL-3.0** (LICENSE.txt) | |
| DFRobotDFPlayerMini | 1.0.6 | **GNU LGPL** (source header; version not stated) | |
| EspSoftwareSerial | bundled | LGPL-2.1 [A — not read] | |
| ArduinoJson | 7.4.3 | MIT | |
| PubSubClient | 2.8.0 | MIT (README / LICENSE) | |
| RTClib | 2.1.4 | MIT | |
| NTPClient | 3.2.1 | MIT (source header) | declared, unused |
| Adafruit BusIO | 1.17.4 | MIT | |
| LiquidCrystal_I2C (marcoschwartz) | 1.1.4 | **none found** (no licence file or header) | [OPEN] |
| Unity (tests only) | — | MIT | not in firmware |
| Repository images (`v1/Image_*.jpg/png`, screenshots), Fritzing file, EasyEDA exports | — | owner-created [A] | confirm (Q2) |
| Audio files (MP3 on SD card) | — | **not in the repository** | rights of the recordings in the field unit unknown (Q3) |

### Likely ESP32-family components (to be confirmed per pinned version)
ESP-IDF Apache-2.0 [S]; arduino-esp32 LGPL-2.1 [S]; esp_audio_codec "Espressif Modified MIT" restricted to Espressif products [S]; Helix MP3 decoder RPSL/RCSL [S] (and GPL-3.0 wrappers such as ESP8266Audio / arduino-libhelix); minimp3 CC0 [S]; snapclient GPL-3.0 [S].

## 3. Licensing strategy compatible with commercial distribution (Q4 — recommendation, nothing added)
Owner goal (2026-12-05): **preserve the possibility of commercial distribution.**

| Element | Recommendation |
|---|---|
| Project-authored code (ESP32 family) | Keep **proprietary ("All rights reserved")** for now. This keeps every option open: a later release under Apache-2.0/MIT, dual licensing, or closed products. Choosing an open licence now cannot be withdrawn for copies already distributed. |
| GitHub visibility | If the repository is public, publishing it under "no licence" does **not** grant reuse rights, but it exposes code whose provenance is unknown (engine). Consider making the repository private until Q1–Q3 are resolved — owner decision [OPEN: visibility not checked]. |
| Third-party code policy | Allowed by default: Apache-2.0, MIT, BSD, CC0, ISC. **Case by case, with a compliance plan:** LGPL-2.1/3.0 (ESP8266/ESP32 Arduino cores, async web libraries). Static linking in firmware requires that recipients can relink: provide the object files of the proprietary part, or the source, plus build instructions and the LGPL notices. **Avoid in commercial firmware:** GPL-2.0/3.0 (snapclient, ESP8266Audio, arduino-audio-tools), RPSL/RCSL (Helix MP3), anything without a licence (LiquidCrystal_I2C 1.1.4 — V1 only). Espressif-restricted licences (esp_audio_codec) are acceptable only on Espressif hardware. |
| ESP32 framework choice | ESP-IDF (Apache-2.0) is unproblematic. Arduino-ESP32 as a component is LGPL-2.1 → relink obligation; alternatively use pure ESP-IDF for production firmware to avoid it. Decide in P3/Phase 3. |
| MP3 decoder | Prefer minimp3 (CC0) or Espressif's esp_audio_codec (Espressif-only licence) over Helix (RPSL) and GPL wrappers. |
| Prayer engine | Replace for ESP32 products (§1.5 item 4); keep the third-party notice of the chosen library. |
| Required artefacts per release | `THIRD_PARTY_NOTICES` (SPDX list with licence texts), LGPL relink package where applicable, licence scan record (e.g. SPDX/ScanCode), signed-off dependency list. |
| Content (Athan, sermons, Takbeerat, images) | Separate from code. Each item needs a rights record (§5). Possession of a file is **not** proof of redistribution rights. Sermons stay disabled until Awqaf permission is obtained. |
| V1 | Stays frozen. V1 already statically links LGPL code. Any V1 distribution (including selling units) requires the same LGPL compliance artefacts — to be prepared before any V1 commercial distribution. |
This is an engineering recommendation, not legal advice. A legal review is advisable before the first commercial release.

## 4. Questions for the owner — status (2026-12-05)
| Q | Question | Status |
|---|---|---|
| Q1 | Origin of the `10bb571` engine code | **UNKNOWN — pending confirmation and further investigation.** Not attributed to the owner or anyone as original work. Not to be published. |
| Q2 | Ownership/licence of images, Fritzing and EasyEDA files | **Under owner review** — see register §5 |
| Q3 | Source and rights of the Athan and other recordings | **Under owner review** — see register §5. Possession ≠ redistribution right. |
| Q4 | Business model | **Preserve commercial distribution** → strategy §3 |

## 5. Rights register (to be completed by the owner)
Template: `10_RIGHTS_REGISTER_TEMPLATE.csv` (same folder). One row per asset or asset group: asset, location, creator/source, evidence of rights, licence/permission, redistribution allowed (yes/no/unknown), commercial use allowed, attribution required, reviewer, date. Pre-filled with the repository images/hardware files and the V1 SD-card audio groups (folders 1, 2 and 4 per `v1/firmware/data/audio.json` and the web UI, including the existing manual-play Eid Takbeerat file 4/5). All rights fields are left **unknown**.

**Observation:** V1 (since v1.10.0, `c33ff9b`) already contains an *Eid Takbeerat* manual-play button (`web_server.cpp:407-410`, plays SD folder 4 file 5) with enable/volume settings. It has no automatic date scheduling. This is existing V1 functionality; nothing was added or changed.

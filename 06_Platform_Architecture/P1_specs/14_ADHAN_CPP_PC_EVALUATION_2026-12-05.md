# P1-14 PC-only evaluation of Lotconn/adhan-cpp (2026-12-05)

Approved by the owner on 2026-12-05 as a **PC-only** evaluation. Nothing was added to the repository, integrated into firmware, committed or tagged. The current prayer engine was not changed or tuned. All work is in `evaluation/prayer_engine_eval/`.
Tags: [V] verified/measured on this PC · [C] calculated · [A] assumption. **No result below is official UAE accuracy evidence.**

## 1. Identity and licence [V]
| Item | Result |
|---|---|
| Repository / pinned commit | `https://github.com/Lotconn/adhan-cpp`, commit `8d65a2906dbdb90a84d30d385a1b5f84e38d0c1f` = tag `v1.0.2` (2026-08-15) |
| History | 62 commits, a single author (Ishraq Hasan); tags v0.1.0 … v1.0.2 |
| Licence | MIT ("Copyright (c) Ishraq Hasan"). Declares itself a port of batoulapps/adhan-js (also MIT) |
| Licence/copyright notices inside `src/` and `include/` | none. No foreign copyright headers found |
| Vendored third-party code | `tests/vendor/doctest.h` (tests only); `json.hpp` in tests/examples (tests/examples only); none in the library itself |
Licence implication: compatible with the commercial strategy (P1-10 §3). The MIT notice is required in `THIRD_PARTY_NOTICES`, and the adhan-js MIT notice is advisable, since it is the origin of the algorithm.

## 2. The `throw` statements — correction
The earlier note "two `throw` statements" counted only `src/Astronomical.cpp`. **The library contains 19 `throw` statements** [V]:
| Location | Count | Condition |
|---|---|---|
| `src/Astronomical.cpp` `julianDay` | 2 | month ∉ [1,12], day ∉ [1,31] |
| `src/CalculationParameters.cpp` | 5 | Fajr/Isha/Maghrib angle ∉ [0,90], Isha interval < 0, invalid high-latitude rule enum |
| `src/Coordinates.cpp` | 2 | latitude ∉ [−90,90], longitude ∉ [−180,180] |
| `src/SolarCoordinates.cpp` | 1 | non-finite Julian day |
| `include/adhan/{Rounding,Madhab,Shafaq,HighLatitudeRule}.hpp` | 9 | invalid enum value / unknown string in to_string/from_string helpers |
All 19 are **input-validation or invalid-enum guards**. None lies on the normal calculation path for validated inputs. They still matter for the build (§3).

## 3. Build compatibility [V]
| Build | Result |
|---|---|
| Host, zig 0.13 (clang) C++20, `-O2`, library + full test suite | **0 errors, 0 warnings** |
| ESP32-S3, xtensa GCC 14.2.0, `-std=gnu++20 -Os`, **`-fno-exceptions` (ESP-IDF default)** | **12 of 13 sources fail**: "exception handling disabled, use -fexceptions to enable" |
| ESP32-C3, riscv32 GCC 14.2.0, same, `-fno-exceptions` | **12 of 13 sources fail** (same error) |
| ESP32-S3, `-fexceptions` | 13 of 13 compile. Unlinked objects: text 22,125 B, data 0, bss 24 |
| ESP32-C3, `-fexceptions` | 13 of 13 compile. Unlinked objects: text 28,238 B, data 32, bss 24 |
Object sizes are upper bounds before linker garbage collection. Linked size, RAM use and execution time on target are **NOT MEASURED** (no firmware built, by instruction).
**Consequence:** using it unchanged requires `CONFIG_COMPILER_CXX_EXCEPTIONS=y` in ESP-IDF, which costs code size and an emergency-pool RAM reservation (to be measured), or a maintained local patch that replaces the 19 throws with error codes or validated-input asserts. The patch would be a modification of third-party code under MIT, recorded as such.

## 4. Test coverage — library's own suite [V]
| Suite | Result |
|---|---|
| All tests (doctest 2.5.0, vendored) | **84 / 84 test cases, 5,484 / 5,484 assertions passed** |
| Shared fixtures (8 cities/methods, ±variance from each file) | 2,780 assertions passed |
| `Dubai-Gulf` fixture alone | **73 / 73 assertions passed** (12 dates × 6 times, tolerance ±1 min, plus 1 file check) |
Test areas: astronomical functions, calculation parameters, high-latitude rules, madhab, math utilities, polar-circle resolution, prayer times, Qibla, Sunnah times, shared fixtures, "language port quirks".
**Status of the Dubai fixture (software test evidence only):** it cites `awqaf.gov.ae` and quotes transcribed 2018 Dubai timetable lines, but its entries are dated 2015–2016. It is a third-party transcription for **Dubai** (25.26 N, 55.30 E), not Abu Dhabi/Al Ain, and not an official Awqaf dataset. It shows that the port reproduces upstream Adhan's expected values. It does **not** show UAE accuracy.

## 5. Calculation outputs — astronomical-reference comparison (NOT official validation) [C]
Dubai method (18.2°/18.2°, sunrise −3, Dhuhr/Asr/Maghrib +3), unrounded, every day of 2026, compared with the P2 astral/NOAA reference using the same parameters:
| Prayer | Abu Dhabi mean / max \|Δ\| (min) | Al Ain mean / max \|Δ\| (min) |
|---|---|---|
| Fajr | +0.08 / 0.13 | +0.08 / 0.26 |
| Sunrise | −0.21 / 0.25 | −0.21 / 0.25 |
| Dhuhr | 0.00 / 0.18 | 0.00 / 0.17 |
| Asr | −0.01 / 0.42 | −0.01 / 0.42 |
| Maghrib | +0.20 / 0.25 | +0.20 / 0.25 |
| Isha | −0.09 / 0.16 | −0.09 / 0.16 |
- Maximum deviation **0.42 min**, versus 0.80 min for the current engine with the same parameters (P2 config B). The displayed minute never differs by more than 1.
- Differences against the current V1 "UAE" preset (Abu Dhabi, max |Δ|): Sunrise 2.09, Asr 2.64 min. This is a parameter-set difference, already documented in P2. **No tuning of the existing engine follows from this.**
- Library rounding `Nearest` yields whole minutes [V]. Which rounding the official table uses is unknown until the Awqaf data arrives.
Files: `adhancpp_output_2026.csv`, `adhancpp_vs_astral_reference_2026.csv`.

## 6. Assessment
| Criterion | Result |
|---|---|
| Licence | ✅ MIT, clean headers |
| Numerical behaviour | ✅ double precision; within 0.42 min of the independent astronomical reference |
| Own tests | ✅ all pass on host |
| Embedded build | ⚠️ needs C++ exceptions or a 19-site patch; C++20 required (GCC 14 in ESP-IDF 5.5.6 compiles it) |
| Maintenance | ⚠️ single maintainer, no external users visible (0 stars, 0 forks) |
| Official UAE accuracy | ❓ unknown, blocked on Awqaf data |

**Recommendation (no action taken):** keep adhan-cpp as the leading candidate. Decide between (a) enabling C++ exceptions in the ESP32 build, measuring its cost on the dev kits, and (b) a small, documented no-throw patch. Re-run the official comparison when Awqaf data exists. Integration requires a separate approval.

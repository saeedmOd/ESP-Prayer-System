# P2 — PC-based prayer-time validation (UAE: Abu Dhabi, Al Ain)

Date: 2026-12-05 · Scope: PC only. **No firmware, engine or repository file was changed; no device was touched.**
Tags: [V] verified/read directly · [C] calculated · [S] secondary source · [A] assumption · [NP] not performed · [BLOCKED]

## 1. Status in one paragraph
The **comparison against official Awqaf tables is BLOCKED**: no official machine-readable or downloadable timetable could be obtained (details §2). Everything that does not need the official values has been done. The current engine (`common/lib/prayer_engine`, unmodified, compiled read-only) was compared over all 365 days of 2026 for both cities with an independent high-precision solar reference (astral 3.2 / NOAA) that uses the UAE ("Dubai") parameter set published in Adhan. A capture template and a ready-to-run comparison script are prepared so that the official comparison can run as soon as the official values are captured.

## 2. Official reference: what was tried
| Source | Result | Class |
|---|---|---|
| `https://www.awqaf.gov.ae/en/prayer-times` (and `/en/Pages/PrayerTimes.aspx`, `/ar/prayer-times`) | 2.6 KB single-page-app shell; the timetable comes from an internal, **obfuscated** API (`v3/.../prayerTimesBetween`) in `assets/index-*.js`. I did **not** reverse-engineer or call this private API. | [V] |
| Same page rendered with headless Edge (visitor view) | Only a grey loading skeleton was captured; no times rendered: `raw/awqaf_prayer_times_en.png` | [V] |
| Awqaf open-data portal / data.gov.ae / bayanat | No official prayer-time dataset or file download found | [S] |
| Dubai IACAD (`iacad.gov.ae`, `services.iacad.gov.ae`) | HTTP 403 / 503 from this PC; also a Dubai authority, so it can only serve as a secondary check for Abu Dhabi | [V] |
| Third-party tables (e.g. uaemercury.com) | Not used: secondary, and how they were derived is unknown | — |

**Needed to unblock (owner action, no code):** capture official times for the 56 rows in `OFFICIAL_REFERENCE_CAPTURE_TEMPLATE.csv` (28 dates × Abu Dhabi + Al Ain: the 1st and 15th of each month plus equinoxes/solstices) from the Awqaf website or app in a normal browser, saving a screenshot per month as evidence. Alternatively, request the yearly tables from Awqaf in writing. That request can go in the same letter as the sermon-rights request (P1 doc 11). Then run:
`<venv>\python.exe harness\compare_official.py OFFICIAL_REFERENCE_CAPTURE_filled.csv`

## 3. Calculation settings used
| Config | Engine / reference | Fajr | Isha | Asr | Minute adjustments (Fajr, Sunrise, Dhuhr, Asr, Maghrib, Isha) | Source of settings |
|---|---|---|---|---|---|---|
| **A** | current engine, V1 "UAE" preset | 18.25° | 18.13° | Shafii | 0, −5, +3, +1, +3, 0 | `PrayerTimes.cpp` method table; `v1/firmware/src/prayer.cpp:112-119` [V] |
| **B** | current engine, Dubai parameters (table entry overridden in the harness only) | 18.2° | 18.2° | Shafii | 0, −3, +3, +3, +3, 0 | adhan-js `CalculationMethod.Dubai()` [V: source fetched] |
| **C** | current engine, MWL | 18° | 17° | Shafii | none | value of `prayer.calculation_method` in `v1/firmware/data/config.json` [V] (firmware fallback when the key is absent is "UAE", `settings.cpp:214`) |
| **R** | astral 3.2 (NOAA), independent | 18.2° | 18.2° | Shafii (bisection on shadow ratio) | 0, −3, +3, +3, +3, 0 | reference implementation of the Dubai parameter set |

Coordinates [A]: Abu Dhabi 24.4539 N, 54.3773 E; Al Ain 24.2075 N, 55.7447 E (V1 config). UTC+4, no DST. Sunrise/sunset at 0.833° depression, elevation 0 m. The coordinates Awqaf uses per city are unknown [OPEN].

## 4. Results (all days of 2026; minutes = candidate − R) [C]

### Abu Dhabi (Al Ain within ±0.15 min of these values)
| Prayer | A mean (min…max) | A days off ≥ 2 min (displayed) | B mean (min…max) | C mean (min…max) |
|---|---|---|---|---|
| Fajr | −0.15 (−0.21…−0.06) | 0 | +0.08 (+0.02…+0.16) | +1.04 (+0.91…+1.22) |
| Sunrise | **−2.20 (−2.32…−2.06)** | **365** | −0.20 (−0.32…−0.06) | +2.80 (+2.68…+2.94) |
| Dhuhr | +0.01 (−0.03…+0.06) | 0 | +0.01 | −2.99 |
| Asr | **−2.01 (−2.40…−1.61)** | **336** | −0.01 (−0.40…+0.39) | −3.01 |
| Maghrib | +0.21 (−0.23…+0.80) | 0 | +0.21 (−0.23…+0.80) | −2.79 |
| Isha | −0.42 (−0.94…+0.34) | 0 | −0.08 (−0.58…+0.66) | **−5.78 (−6.98…−4.72)** |

Full table: `summary_vs_R_Dubai_2026.csv`; raw values: `engine_output_2026.csv`, `reference_output_2026.csv`.

![Engine minus reference, Abu Dhabi 2026](<D:/Project/Dfplayer Athan/Dfplayer Athan/audit/P2_prayer_validation/P2_engine_vs_reference_AbuDhabi_2026.png>)

### Findings
1. **Numerical precision is adequate [C].** With identical parameters (B vs R), the single-precision, non-iterative engine stays within **±0.80 min** of the NOAA reference all year in both cities. The largest error is in Maghrib in Aug–Oct. After rounding to whole minutes, the displayed minute differs by 1 on 2 % (Dhuhr) to 47 % (Isha, Abu Dhabi) of days, and never by ≥ 2.
2. **The V1 "UAE" preset (A) is not the published Dubai/UAE parameter set [C].** Sunrise is consistently about 2.2 min earlier and Asr about 2.0 min earlier (up to 2.4 min) than the Dubai definition. This comes from the tune values (Sunrise −5 instead of −3, Asr +1 instead of +3). Fajr/Isha (18.25°/18.13° vs 18.2°) differ by less than 1 min.
3. **The shipped `config.json` value (C = MWL) differs most [C]:** Dhuhr, Asr and Maghrib are about 3 min earlier, Isha 4.7–7.0 min earlier, Sunrise 2.8 min later. Whether the field unit runs with MWL or "UAE" depends on its stored configuration, which has not been read [NP].
4. **Which set matches the official times is unknown.** The comment in `prayer.cpp` says the V1 tunes were an "Al Ain reference alignment". They may therefore have been fitted to Awqaf tables; equally, the published Dubai parameters may be correct. **Only the official comparison can decide.** No accuracy claim is made for any configuration.
5. **High-latitude handling:** `setHighLatsMethod()` is declared in `PrayerTimes.h:84` but **not defined** in `PrayerTimes.cpp` [V]. It is not needed at UAE latitudes, but the engine cannot be used where twilight persists. That matters for a product family that might ship outside the region.

### Likely causes to check once official data exists
A seasonal pattern in Fajr/Isha points to an angle mismatch. A constant offset points to precaution minutes. Errors in Sunrise/Maghrib point to the refraction/elevation model or the city coordinates. Random ±1 min points to rounding (official tables may round up rather than to the nearest minute), compounded by the engine's 0.8 min numerical error.

### Proposed acceptance criterion (for owner approval)
After the rounding convention has been aligned, |displayed − official| ≤ 1 min for 100 % of the sampled values, and 0 min for ≥ 95 % of them.

## 5. Friday prayer time (official-source check)
- The change to **12:45 pm from Friday 2 January 2026, nationwide** (previously 1:15 pm since January 2022) is reported by Al Bayan (`albayan.ae/news/uae/994383`, 2025-12-09), which quotes the Authority's statement. Khaleej Times, The National and Gulf News report the same, and Gulf News confirms on 2026-01-02 that it took effect [S].
- **Not obtained:** a primary document on `awqaf.gov.ae` (the site is not machine-readable) or a WAM article (a targeted search found none) [OPEN].
- Classification: *reported by several reputable outlets quoting the Authority; primary official document not retrieved*. The Friday time stays a **configurable** setting regardless. 12:45 may be shown as a suggested value with its source, never hard-coded.

## 6. Eid (principle retained)
UAE dates are decided by the moon-sighting committee of the UAE Council for Fatwa (The National, WAM [S]). In the P1 scheduler spec, calculated dates are only `Candidate`. Takbeerat requires manual confirmation or a signed, authenticated announcement.

## 7. Files
- `P2_PRAYER_VALIDATION_REPORT.md` (this file)
- `harness/engine_harness.cpp` (includes the engine source read-only), `harness/engine_harness.exe`, `harness/reference_astral.py`, `harness/compare_official.py`
- `engine_output_2026.csv`, `reference_output_2026.csv`, `summary_vs_R_Dubai_2026.csv`, `P2_engine_vs_reference_AbuDhabi_2026.png`
- `OFFICIAL_REFERENCE_CAPTURE_TEMPLATE.csv`, `raw/awqaf_prayer_times_en.png`
Toolchain: zig 0.13.0 (g++ wrapper) and astral 3.2 in the existing Phase 1 tool venv `work/.tools/venv`. Nothing new was installed. The comparison script was checked with one synthetic row, which was then deleted.

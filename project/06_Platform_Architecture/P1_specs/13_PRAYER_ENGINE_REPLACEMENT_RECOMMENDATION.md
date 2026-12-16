# P1-13 Replacement prayer engine — recommendation (NOT integrated)

Date: 2026-12-05. Scope: the ESP32 product family. **V1 keeps its frozen engine** (`v1-common-baseline-1`). The current engine's provenance stays **unknown**, and it will not be used in new commercial firmware (owner decision 2026-12-05). Nothing was downloaded into, integrated into or changed in the repository.
Tags: [V] verified from the repository/API/source today · [S] secondary · [A] assumption.

## Candidates
| Candidate | Licence | Activity | Language / dependencies | UAE "Dubai" method | Precision | Notes |
|---|---|---|---|---|---|---|
| **batoulapps/adhan-js** (reference) | MIT [V] | active: last push 2026-11-27, 546 stars [V] | TypeScript | yes: 18.2°/18.2°, sunrise −3, Dhuhr/Asr/Maghrib +3 [V: source] | double | Reference implementation and shared test vectors. Not embeddable as is |
| **Lotconn/adhan-cpp** | MIT [V] | last push 2026-10-31; 0 stars, single maintainer [V] | C++20 (`<chrono>` calendar types, `<optional>`); no tz database; ~~`Astronomical.cpp` contains 2 `throw` statements~~ **correction 2026-12-05: 19 `throw` statements in total; build fails with `-fno-exceptions` — see `14_ADHAN_CPP_PC_EVALUATION_2026-12-05.md`** | yes, identical parameters to adhan-js [V: `src/CalculationMethod.cpp`] | double [V] | Port of adhan-js. Ships Adhan's shared test vectors incl. `tests/Shared/Times/Dubai-Gulf.json` [V]. Needs C++20 (GCC 14 in ESP-IDF 5.5 [A]) and a decision on C++ exceptions |
| **a-saab/PrayerTimes** | MIT [V] | last push 2026-02-22; 13 stars, 5 open issues [V] | Arduino C++ (`Arduino.h`) [V] | **no Dubai preset**; custom angles + per-prayer adjustments available [V] | **float** [V] | Simple; float precision and Arduino dependency are drawbacks |
| radcheb/Adhan (C99) | MIT [V] | fork, last push 2019-05-31 [V] | C99 | old upstream state | double [A] | stale → reject |
| Own port of adhan-js core | our code + MIT notice for adhan-js | under our control | C++17/20 | as adhan-js | double | Effort; the cleanest provenance |
| Clean-room (Meeus / Astronomical Almanac) | own | under our control | any | parameters configurable | double | Most effort; needs its own validation set |

## Recommendation
1. **Semantics and parameters:** follow batoulapps Adhan (MIT), the most widely used and actively maintained reference. Parameters stay explicit in configuration (P1-02 §3). The UAE preset stays **PENDING VALIDATION** against official Awqaf tables.
2. **Implementation, first choice:** evaluate **Lotconn/adhan-cpp**, pinned to an exact commit, as a vendored third-party component with its MIT notice. Approval gates before any integration:
   - code review (licence headers, no copied non-MIT code, exception paths, allocations);
   - host tests: its own suite including Adhan's Dubai vectors, plus the P2 astronomical reference for Abu Dhabi/Al Ain over a full year;
   - ESP32 build check (C++20, flash/RAM footprint, `-fno-exceptions` behaviour) on the evaluation toolchain;
   - official-table comparison once Awqaf data exists (P2 gate).
3. **Fallback:** if adhan-cpp fails review (maintenance risk with a single maintainer, exceptions, footprint), write an **own minimal port of the adhan-js core** (solar coordinates, solar time, prayer times, high-latitude rules) with the MIT notice for adhan-js, validated the same way.
4. **Not recommended for production:** a-saab/PrayerTimes (float precision, Arduino dependency, no UAE preset), radcheb/Adhan (stale).
5. **Important caveat:** Adhan's "Dubai" definition and its test vectors are **library expectations, not official UAE tables**. Only the Awqaf comparison can confirm accuracy.

## Licence implications
All candidates are MIT, which is compatible with the commercial strategy in P1-10 §3. Each shipped binary needs the MIT copyright notice in `THIRD_PARTY_NOTICES`. No attribution to the owner is implied for third-party code.

## Next step (needs approval)
Host-only evaluation of adhan-cpp in `evaluation/` (download a pinned commit, run its tests and our P2 comparison, report). No firmware, repository or V1 change.

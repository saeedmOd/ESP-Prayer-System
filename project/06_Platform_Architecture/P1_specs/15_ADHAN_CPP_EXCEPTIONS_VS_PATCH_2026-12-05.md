# P1-15 adhan-cpp: enable C++ exceptions vs. maintain a no-throw patch (comparison only — neither applied)

Date: 2026-12-05. Library: `Lotconn/adhan-cpp` v1.0.2 / `8d65a29` (MIT), 19 `throw` statements (P1-14 §2). **Nothing was patched, integrated or committed.**
Tags: [V] verified (measured here or read in the ESP-IDF v5.5.6 source/docs) · [S] secondary · [C] calculated/estimated · [NM] not measured (needs a linked firmware build on the dev kits).

## Facts used
| Fact | Source |
|---|---|
| ESP-IDF default: exceptions **disabled**. `CONFIG_COMPILER_CXX_EXCEPTIONS` "compiles all IDF C++ files with exception support enabled"; when disabled, "any libstdc++ code which throws an exception will abort instead" | `esp-idf/Kconfig` lines 475–489 [V] |
| Enabling exceptions "normally increases application binary size by a few KB". Optional emergency pool (`..._EMG_POOL_SIZE`, default **0**). About 200 B extra stack **only when an exception is actually thrown**. Non-throwing path "tends to be somewhat faster" | `docs/en/api-guides/cplusplus.rst` (v5.5.6) [V] |
| With exceptions disabled, the `cxx` component **wraps** `__cxa_allocate_exception`, `_Unwind_RaiseException` etc. to abort stubs | `components/cxx/CMakeLists.txt` lines 20–54, `cxx_exception_stubs.cpp` [V] |
| adhan-cpp with `-fno-exceptions`: **12 of 13 files fail to compile** on S3 and C3 | P1-14 §3 [V] |
| Object sizes with `-fexceptions` (`-Os`, unlinked): S3 text+literal 19,611 B, rodata 900 B, `.gcc_except_table` 390 B, `.eh_frame` 1,224 B. C3: 21,378 / 908 / 408 / 4,528 B | measured [V] |
| Exception-runtime symbols the library pulls in: `__cxa_allocate_exception`, `__cxa_throw`, `__cxa_free_exception`, `_Unwind_Resume`, `std::logic_error`, `std::invalid_argument`, `std::runtime_error` (+ typeinfo) | `nm` on the objects [V] |
| Espressif's Arduino library builder sets `CONFIG_COMPILER_CXX_EXCEPTIONS=y` (`configs/defconfig.common`) | fetched today [V]; whether Arduino-as-component *requires* it in our project is [NM] |

## Comparison
| Aspect | A. Enable exceptions project-wide (`CONFIG_COMPILER_CXX_EXCEPTIONS=y`) | B. Small documented no-throw patch |
|---|---|---|
| Change to the library | none — upstream code used as-is | 19 sites changed in 7 files. Recommended form: one header with `ADHAN_FAIL(msg)`; it **throws on host builds** (upstream tests keep working) and on ESP builds either aborts with a logged reason or returns an error/empty optional |
| Change to our build | one sdkconfig option; affects **every** C++ file in the firmware (IDF, Arduino, our code) | none outside the library component |
| Library code size | as measured: S3 ≈ 21.7 KB, C3 ≈ 22.3 KB text+rodata (unlinked), plus exception tables 0.4 KB and eh_frame 1.2/4.5 KB | expected smaller: the exception tables and the 19 throw/cleanup sequences go away [C, estimate ≈ 0.5–1.5 KB less]; eh_frame depends on unwind settings [NM] |
| Firmware-wide size | + "a few KB" for the libstdc++ exception runtime and unwind tables of **all** C++ code [V docs]; exact figure [NM] | no exception runtime needed, unless something else (e.g. Arduino) enables exceptions anyway |
| RAM | emergency pool 0 B by default (optional reserve); +~200 B stack only when a throw happens [V docs] | none |
| Runtime (normal path) | no overhead; may be slightly faster than error-code checks [V docs] | none. Prayer times are computed a few times per day, so runtime is not a deciding factor [C] |
| Runtime (error path) | a throw unwinds (slow, but invalid input only); if uncaught → `abort()` → panic → reboot | depends on the chosen form: logged abort (same outcome as an uncaught exception) or error return (the caller handles it — safest for a device that must keep running) |
| Behaviour change elsewhere | yes: libstdc++ failures (e.g. `new` out of memory) **throw** instead of aborting directly — every component's error handling must assume this | none |
| Maintenance | lowest for the library (track upstream directly) | the patch must be re-applied and re-tested on every upstream update (small, mechanical; 19 sites). Risk mitigation: offer it upstream as an optional `ADHAN_NO_EXCEPTIONS` build switch |
| Compatibility | matches the precompiled Arduino core default (exceptions on) [V]; consistent if we use Arduino-as-component with exceptions | works with the ESP-IDF default (exceptions off); also works if exceptions are later enabled |
| Upstream test suite | runs unchanged | runs unchanged on host (macro throws on host) |
| Licence | MIT, unchanged | MIT allows modification; the patch is recorded in `THIRD_PARTY_NOTICES` as "modified" |

**Option C (not recommended):** compile only the adhan-cpp component with `-fexceptions` while the project keeps exceptions off. It is mechanically possible: the wrapped `__cxa_*` stubs turn any throw into `abort()` [V source]. However, it is not a documented ESP-IDF configuration ([S], docs state the option applies globally) and should not be relied on.

## Preliminary recommendation (no action taken)
- **B (patch with an `ADHAN_FAIL` macro that returns an error on ESP builds) if the product firmware keeps exceptions disabled.** It gives deterministic behaviour (no hidden abort paths), has no firmware-wide side effects, and keeps the library's own tests runnable. In addition, we validate all inputs (coordinates, angles, dates) before calling the library, so the guards are never reached in normal operation.
- **A becomes the simpler choice only if** the framework decision (ESP-IDF + Arduino component) ends up enabling exceptions anyway. That will be known once the evaluation firmware/Arduino component configuration is settled in P3/Phase 3.
- In both cases, measure the linked firmware size and RAM on the dev kits (P3) before deciding. Those numbers are [NM] today.

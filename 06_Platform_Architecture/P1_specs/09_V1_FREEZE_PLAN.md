# P1-09 V1 freeze plan (PROPOSAL — nothing created yet)

Status: **Proposal for approval.** No tag, branch, snapshot, copy or file change has been made. V1 stays exactly as at `v1-stabilize` @ `a83ec41`.

## 1. Exact shared code V1 depends on today [V]
V1 consumes the shared code through `lib_extra_dirs = ../../common/lib` in `v1/firmware/platformio.ini` (lines 30 and 74). Nothing else consumes `common/lib`.

| Path | Git object at `a83ec41` |
|---|---|
| `common/lib` (tree) | `d0abd89a49a676d99472e9ce2fce0c55448af6c4` |
| `common/lib/prayer_engine` (tree) | `a4cc1f2b4b4b5c9638a167d2521a6d6a0d64ca20` |
| `common/lib/athan_core` (tree) | `b4c64bd90104729fd7d101451abde00f94847a3f` |
| `prayer_engine/library.json` | blob `659bb005b009803d47133507a59d3593ed6ae452` |
| `prayer_engine/src/PrayerTimes.h` | blob `f645d386710f88cf493c3e73498fd411e2930e59` |
| `prayer_engine/src/PrayerTimes.cpp` | blob `a777c7485ecae9bda66a5a05bb7a5418d912aa07` |
| `athan_core/library.json` | blob `c5b2f4becaf7ed63e2a9073ef64ac6ff68e86fd0` |
| `athan_core/src/AthanTime.h` / `.cpp` | blobs `f92a03bf…`, `7303b5f5…` |
| `athan_core/src/EventLedger.h` / `.cpp` | blobs `409fddc8…`, `76113454…` |
| `v1/firmware` (tree) | `1971459126eac5e7edd328db4be9af24ab6b2a08` |
The last change to `common/lib` was `165880a` (getHourMinute normalisation). Phase 1 reference images: nodemcu `b9e3bb58b3f0bb19e097400e795a1bf9e878362f8f73b745887cf5984b9a6a28`, esp12f_pcb_v1 `287d6dec88fd079517c0b29d7d5d5280b117867596ffc971cb0331f49d9913f4` (`v1/docs/PHASE1_STABILIZATION.md` §4). Working-tree SHA-256 values of the 8 files are recorded in the appendix. They can differ from git blob content if line-ending conversion applies; the git object IDs are authoritative.

## 2. Proposed mechanism (each step needs approval before execution)
| Step | Action | Changes V1 files? |
|---|---|---|
| F1 | Annotated tag `v1-common-baseline-1` on the commit where V1 is frozen (currently `a83ec41`) | no (tag only) |
| F2 | **Freeze `common/lib` as the V1 shared baseline.** ESP32 development never edits it. New shared ESP32 code goes into a **new location** (proposal: `esp32/core/…`, names like `athan_core2`). Logic is copied forward with attribution to its origin commit; no edit-in-place. | no |
| F3 | Add a guard (CI job or local script) that fails when `git rev-parse HEAD:common/lib` ≠ `d0abd89…` unless the commit message carries a `V1-CHANGE:` marker approved under §4 | adds a new script/CI file (outside `v1/`) |
| F4 | Optional, stronger isolation: vendor `common/lib` into `v1/firmware/lib/` and remove `lib_extra_dirs`. Same source bytes, but it **changes V1 files**, so it needs a rebuild + image-hash check. Recommended only if F2/F3 are judged insufficient. | yes |
Recommendation: **F1 + F2 + F3** (no V1 file changes); F4 only if the owner prefers physical isolation.

## 3. Reproducible V1 builds
1. Everything is already pinned exactly (platform, framework, toolchain, libraries) [V].
2. Reproduction procedure: clean checkout of the tag → delete `.pio` → `pio run -e nodemcu` and `-e esp12f_pcb_v1` → compare `firmware.bin` SHA-256 with §1 → `pio test -e native` (23 cases).
3. Archive the exact PlatformIO packages and library tarballs (offline mirror in `work/backup/`, outside the repo) so a build survives registry removals. Proposed; not yet done.
4. Record the host environment (PlatformIO Core version, OS, host compiler for native tests) in the build record.

## 4. Handling future V1 fixes
- V1 fixes are made only on the V1 line (`v1-stabilize`, later `v1-maint`), each with a written defect, a test reproducing it, the rebuilt image hash and a new V1 version tag.
- When a fix touches `common/lib`, the commit carries `V1-CHANGE: <reason>`, runs the V1 native tests + both builds, and updates the baseline hash in the guard. It is approved like any V1 change.
- A fix found in ESP32 core code is **not** synced back automatically. It is evaluated separately for V1 (does the defect exist in V1? is a change justified?).
- V1 receives no new features (no sermons, no Takbeerat, no GitHub OTA).

## Appendix — file hashes
Working-tree SHA-256 values of the 8 files and the authoritative `git ls-tree` object IDs are in `09_V1_FREEZE_PLAN_hashes.txt` (same folder).

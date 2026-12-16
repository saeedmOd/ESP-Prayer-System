# V1 freeze F1–F3 — execution evidence (2026-12-05)

Authorised by the owner on 2026-12-05 (freeze plan `09_V1_FREEZE_PLAN.md`, steps F1–F3). **No V1 firmware, V1 hardware or `common/lib` file was changed.** `main`, `origin/main` and `v1.11.5` were not touched.

## Result
| Item | Value |
|---|---|
| F1 tag | `v1-common-baseline-1` (annotated, tag object `876f387d648b7400fee35f9ede40c81a15536862`) → commit `a83ec41d2bd31b2174f1f64f29b5d5683beac4e9` |
| F2/F3 commit | `e36aa798140b674d09b3d5f26f7f36799cdb2507` on `v1-stabilize`: adds only `tools/v1_freeze/baseline.json`, `tools/v1_freeze/check_v1_freeze.py`, `tools/v1_freeze/README.md` (3 files, +150 lines) |
| Frozen snapshot | `common/lib` tree `d0abd89a49a676d99472e9ce2fce0c55448af6c4` (prayer_engine `a4cc1f2b…`, athan_core `b4c64bd9…`), recorded with all 8 blob IDs in `baseline.json` |
| Unchanged trees, tag vs new HEAD | `common/lib` d0abd89…, `v1` cb9b24e…, `v1/firmware` 1971459…, `v1/hardware` 12f3fe2… — identical; `git diff v1-common-baseline-1 HEAD` shows only the 3 guard files |
| Other refs | `main` = `origin/main` = `v1.11.5^{commit}` = `bff807e` (unchanged) |

## Build verification from the frozen snapshot
Clean export of the tag with `git archive` (tar SHA-256 `1f253ac46dbd65b5db308453fc154f1272df56b27ff27275c468c43d7cab1d41`) to `work/v1_freeze_verify/src_v1-common-baseline-1/`, no `.pio` cache, then `pio run -e nodemcu -e esp12f_pcb_v1`:

| Target | Result | firmware.bin SHA-256 | Phase 1 reference | Match |
|---|---|---|---|---|
| nodemcu | SUCCESS | `b9e3bb58b3f0bb19e097400e795a1bf9e878362f8f73b745887cf5984b9a6a28` | same | **identical** |
| esp12f_pcb_v1 | SUCCESS | `287d6dec88fd079517c0b29d7d5d5280b117867596ffc971cb0331f49d9913f4` | same | **identical** |
Host tests `pio test -e native`: **23/23 passed** (test_prayer_engine, test_scheduler, test_time_recovery). Logs: `work/v1_freeze_verify/build_log.txt`, `work/v1_freeze_verify/native_test_log.txt`.
This is a software build/test check only. No device was flashed, and V1 physical validation remains NOT PERFORMED.

## Guard verification
| Check | Expected | Result |
|---|---|---|
| HEAD (real repository) | pass | exit 0 — "V1 shared-code freeze intact" |
| `165880a^` (older common/lib) | fail | exit 1 — tree mismatch reported |
| invalid revision | error | exit 2 |
| Throwaway clone: unmarked change to `common/lib` | fail | exit 1 |
| Throwaway clone: `baseline.json` updated without `V1-CHANGE:` | fail | exit 1 |
| Throwaway clone: same update with `V1-CHANGE:` | pass | exit 0 |
Clone tests log: `work/v1_freeze_verify/guard_selftest_log.txt`. The clone was deleted afterwards. The real repository was not modified by these tests.

## Backup
`work/backup/ESP-Prayer-System_v1-stabilize.bundle` was regenerated with `--all` and verified ("okay"). It contains `v1-stabilize` e36aa79, `main` bff807e, tags `v1-common-baseline-1` and `v1.11.5`. Bundle SHA-256 `3531b740d09694bec84c21bc5747f8d5419ab75eec2e6c0189553da7038c0322`.

## Not done (outside F1–F3)
F4 (vendoring) was not done. Nothing was pushed to GitHub. No CI workflow was added; the guard runs locally.

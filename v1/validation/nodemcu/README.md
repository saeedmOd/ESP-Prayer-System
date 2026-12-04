# NodeMCU V1 field unit — hardware validation package (for review)

**Classification:** everything in this package is **prepared material + software checks**. No ESP8266 has been flashed or
tested. Physical validation starts only after approval and is recorded in `records/`.

## Contents
| Item | File |
|---|---|
| Candidate image | `firmware/firmware_nodemcu_1.12.0-rc1.bin` — SHA-256 `b9e3bb58b3f0bb19e097400e795a1bf9e878362f8f73b745887cf5984b9a6a28` |
| Provenance, toolchain, header check | `firmware/BUILD_PROVENANCE.md`, `firmware/SHA256SUMS.txt`, `firmware/image_info.txt`, `.elf` |
| Reference rollback image (rebuild of v1.11.5, not the field binary) | `reference/firmware_nodemcu_v1.11.5_rebuild.bin` — `d67f377ef8d78a4b…` |
| GPIO map (NodeMCU profile = v1.11.5 pins) | `docs/GPIO_MAP.md` |
| Backup / flash / rollback procedure | `PROCEDURE.md` |
| Backup checker (read-only, offline) | `tools/check_backup.py` |
| Dry run of the checker (synthetic images) | `dry_run/DRY_RUN_REPORT.txt` — positive PASS, wrong-offset FAIL, corrupt-read FAIL |
| Validation tests | `docs/HARDWARE_VALIDATION_PLAN.md` (A1–A17, B1–B3) |
| Record templates | `records/test_record_template.csv`, `records/flash_session_log_template.md` |
| Firmware limitations | `docs/PHASE1_STABILIZATION.md` §7 |

## Key risks addressed by the procedure
1. **LittleFS auto-format:** the ESP8266 core formats LittleFS when mounting fails (`LittleFSConfig(autoFormat = true)`, verified in
   framework source). If the field unit's filesystem is not at 0x300000 (4m1m layout) or not mountable, the first boot of the new
   image erases Wi-Fi credentials and settings. → `check_backup.py` must PASS on the unit's own backup before flashing.
2. **Unknown field firmware build:** the exact v1.11.5 binary on the unit is unknown → the full-flash backup is the primary rollback.
3. **Behaviour changes in 1.12.0-rc1:** network OTA stays off until an OTA password is set; the MQTT broker default is empty; a
   new ledger file `/played.bin` is written to LittleFS; boot order changed (local services before Wi-Fi).

## Approval checklist (to be signed before step C)
- [ ] Candidate SHA-256 and provenance reviewed
- [ ] GPIO map reviewed against the physical unit
- [ ] Backup procedure reviewed; storage location for `backup_A.bin` agreed
- [ ] Rollback procedure (E1, E2) reviewed
- [ ] Approval to execute steps A–D on the field unit: ____________ (name / date)

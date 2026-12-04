# NodeMCU field unit — validation status (2026-12-04)

| Gate item | Status |
|---|---|
| Candidate image `1.12.0-rc1` (env:nodemcu) | rebuilt 2026-12-04, SHA-256 `b9e3bb58b3f0bb19e097400e795a1bf9e878362f8f73b745887cf5984b9a6a28` (unchanged, reproducible) |
| GPIO map | `v1/docs/GPIO_MAP.md` (checker PASS) |
| Rollback procedure | `PROCEDURE.md` steps E1 (full 4 MiB restore) / E2 (v1.11.5 rebuild) |
| Full-flash backup of the field unit | **NOT TAKEN** — waiting for the owner's physical identification: disconnect all other USB-serial boards, confirm COM7 disappears when the field unit is unplugged and returns when it is reconnected. After that confirmation only: read-only full-flash read twice + SHA-256 comparison + checker. No erase / write / flash authorized |
| Backup checker report on the real backup | **NOT RUN** (depends on the backup) |
| Flashing | **NOT PERFORMED / NOT APPROVED** |
| Bench tests S1–S9 | **NOT PERFORMED** |

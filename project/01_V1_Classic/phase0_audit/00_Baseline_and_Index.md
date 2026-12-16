# Phase 0 — Baseline, Backup and Document Index

Audit date: 2026-12-04 (workstation clock). Scope: read-only audit. **No original project file was modified during Phase 0.**

## 1. Firmware baseline (GitHub)

| Item | Value |
|---|---|
| Repository | https://github.com/saeedmOd/ESP-Prayer-System |
| Branch | `main` (only branch on origin) |
| Baseline commit | `bff807e029b686a8784aa6e6f442b016e14edbd0` (2026-08-28, "Fix azan/iqama test buttons … (v1.11.5)") |
| Matching tag | `v1.11.5` (tags present: v1.0-stable, v1.1.0 … v1.11.5) |
| Commits | 34 |
| Local read-only snapshot | `D:\Project\Dfplayer Athan\Dfplayer Athan\audit\repo_snapshot` (git clone, untouched) |
| File manifest | `D:\Project\Dfplayer Athan\Dfplayer Athan\audit\baseline\repo_manifest_sha256.txt` (SHA-256 of all 72 files) |

Note: `include/version.h` still reports `FIRMWARE_VERSION "1.11.4"` while the commit/tag is v1.11.5.

## 2. Hardware baseline (EasyEDA Std 6.5.61)

| Document | State when captured | Snapshot |
|---|---|---|
| Schematic `Dfplayer_Athan_AC / Sheet_1` | saved | `baseline\easyeda\V1_schematic_Sheet_1.json` |
| PCB `PCB_Dfplayer_Athan copy` | **has unsaved edits in EasyEDA** (modified flag set); 48 footprints, 0 tracks, 0 vias; still on the *old* netlist | `baseline\easyeda\V1_PCB_Dfplayer_Athan_copy.json` (in-memory state) |
| Schematic netlist **before** this session's edits | exported earlier in this session | `baseline\netlists\V1_schematic_ORIGINAL_before_session_edits.net` |
| Schematic netlist **after** this session's edits | exported earlier in this session | `baseline\netlists\V1_schematic_AFTER_session_edits.net` |

### Important disclosure
Before this strategy was issued, the EasyEDA V1 schematic was edited **at the owner's request** in this session (review items 1–7: GPIO2-to-GND short, GPIO15 strap, buzzer moved off GPIO0 and Q1 C/E corrected, DFPlayer VCC fed through C10, CN1 audio nets, R8 value, encoder pull-ups), and the sheet has since been saved. Therefore the *current* EasyEDA schematic is **not** the original V1 design. The original connectivity is preserved in the "ORIGINAL" netlist above; the original drawing can be restored from EasyEDA's document history if required. The PCB has not been updated from the edited schematic.

### Snapshot hashes
| File | Bytes | SHA-256 (prefix) |
|---|---|---|
| `baseline\easyeda\V1_PCB_Dfplayer_Athan_copy.json` | 701053 | `af741bd66a60793c…` |
| `baseline\easyeda\V1_schematic_Sheet_1.json` | 334066 | `55c750f4c01553ec…` |
| `baseline\netlists\V1_schematic_AFTER_session_edits.net` | 3908 | `c61a9b30adcff74e…` |
| `baseline\netlists\V1_schematic_ORIGINAL_before_session_edits.net` | 3958 | `30dbadc46da99236…` |

## 3. Two different "V1 hardware" definitions exist
1. **V1-NodeMCU (field hardware)** — the wiring documented in the repo (`pcb/netlist.csv`, `diagrams/connection-map.md`, Fritzing `.fzz`, `pcb/BOM.md`): NodeMCU board + LCD I2C + DFPlayer + KY-040 encoder + buzzer. This is what the current firmware targets.
2. **V1-PCB (EasyEDA, unbuilt)** — custom board with bare ESP-12F, AC-mains HLK module, AMS1117, LCD, DFPlayer, PEC11R encoder. Never routed; not fabricated.

Every finding below states which of the two it applies to.

## 4. Document index
1. `01_Repository_Architecture_Report.md`
2. `02_V1_GPIO_Verification_Table.md`
3. `03_V1_Issues_and_Proposed_Corrections.md`
4. `04_V2_Component_List.md`
5. `05_V2_ESP32-S3_GPIO_Allocation.md`
6. `06_V2_I2S_and_MicroSD_Architecture.md`
7. `07_V2_Power_Budget_and_Regulator.md`
8. `08_Unresolved_Engineering_Decisions.md`
9. `09_Development_Milestones.md`

Raw research notes with source URLs: `D:\Project\Dfplayer Athan\Dfplayer Athan\audit\research\*.md`.

## 5. Validation status legend used in all documents
- **[DS]** value taken from a manufacturer datasheet / official documentation (URL given).
- **[CALC]** desk calculation from datasheet values — not a measurement.
- **[CODE]** read from firmware source at the baseline commit.
- **[NET]** read from the EasyEDA netlist/PCB snapshot.
- **[UNVERIFIED]** needs datasheet retrieval or bench measurement before use.
No physical hardware test was performed in Phase 0.

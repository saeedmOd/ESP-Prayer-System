# NodeMCU field unit — backup, flash and rollback procedure

> **STATUS: PREPARED FOR REVIEW — DO NOT EXECUTE until the image, backup, GPIO map and rollback procedure are approved.**
> Nothing in this procedure has been performed. All results recorded so far are software checks only.

Conventions (Windows PowerShell). Replace `COM5` with the unit's port.
```powershell
$PY      = "$env:USERPROFILE\.platformio\penv\Scripts\python.exe"
$ESPTOOL = "$env:USERPROFILE\.platformio\packages\tool-esptoolpy\esptool.py"   # esptool v3.0
$PORT    = "COM5"
$PKG     = "D:\Project\Dfplayer Athan\Dfplayer Athan\work\validation_package_V1_nodemcu"
```

## A. Pre-flight (unit still running its current firmware)
1. Record unit identity in `records/flash_session_log.md`: photos of the wiring, power supply used, current behaviour.
2. Web UI → *Settings → Export* (`GET /api/settings/export`): save the JSON as `records/settings_export_before.json`.
3. `GET /api/system/info`: save as `records/system_info_before.json` (current firmware version, heap, uptime).
4. Connect USB, open a serial monitor at 115200 Bd, power-cycle once and save the boot log (`records/serial_boot_before.txt`).
5. Check the wiring against `docs/GPIO_MAP.md` (NodeMCU column). Any deviation → stop, do not flash.

## B. Full-flash backup (read-only on the device)
```powershell
& $PY $ESPTOOL --port $PORT --baud 460800 flash_id                                   # expect 4MB
& $PY $ESPTOOL --port $PORT --baud 460800 read_flash 0x0 0x400000 "$PKG\records\backup_A.bin"
& $PY $ESPTOOL --port $PORT --baud 460800 read_flash 0x0 0x400000 "$PKG\records\backup_B.bin"
python "$PKG\tools\check_backup.py" "$PKG\records\backup_A.bin" "$PKG\records\backup_B.bin"
```
Pass criteria (all required):
- `flash_id` reports 4MB;
- both reads are identical;
- image magic is 0xE9;
- the **LittleFS region unpacks and contains `config.json`**.

If `check_backup.py` fails: **stop**. The new firmware would auto-format a filesystem it cannot mount and erase the configuration.
Store a copy of `backup_A.bin` and its SHA-256 off the PC (second medium) before continuing.

## C. Flash the candidate (after approval only)
Application only, at 0x0. No erase and no `uploadfs`, so LittleFS (0x300000–0x3FA000) and the configuration are not written.
```powershell
& $PY $ESPTOOL --port $PORT --baud 460800 write_flash --flash_mode keep --flash_freq keep --flash_size keep 0x0 "$PKG\firmware\firmware_nodemcu_1.12.0-rc1.bin"
& $PY $ESPTOOL --port $PORT --baud 460800 verify_flash --flash_mode keep --flash_freq keep --flash_size keep 0x0 "$PKG\firmware\firmware_nodemcu_1.12.0-rc1.bin"
```
Verify the file's SHA-256 against `firmware/SHA256SUMS.txt` before writing.

## D. Smoke test (first boot, serial log captured to `records/serial_boot_after.txt`)
| # | Check | Pass |
|---|---|---|
| S1 | Banner `Version : 1.12.0-rc1`, `Hardware : NodeMCU V1 field unit` | yes |
| S2 | `[BOOT] Reset reason ... consecutive crashes: 0` | yes |
| S3 | `[STORAGE] LittleFS Ready` and settings loaded (no "Config missing") | yes |
| S4 | Wi-Fi connects with the existing credentials; web UI reachable | yes |
| S5 | Time valid (`[TIME] NTP sync`, or RTC if fitted); LCD shows time | yes |
| S6 | Prayer times on LCD/web equal those of `settings_export_before` / previous firmware for the same date | yes |
| S7 | `[DFPlayer] Initialized (module reply: ...)` and *Test Azan* from the web plays once | yes |
| S8 | `[OTA] NOT started: no OTA password configured` (expected until a password is set) | yes |
| S9 | Web export after boot equals `settings_export_before.json` (except new keys) | yes |

Any failure in S1–S7 or S9 → rollback (E).

## E. Rollback
**E1 — full restore (preferred; returns firmware, filesystem and SDK data to the pre-flash state):**
```powershell
& $PY $ESPTOOL --port $PORT --baud 460800 write_flash --flash_mode keep --flash_freq keep --flash_size keep 0x0 "$PKG\records\backup_A.bin"
& $PY $ESPTOOL --port $PORT --baud 460800 verify_flash --flash_mode keep --flash_freq keep --flash_size keep 0x0 "$PKG\records\backup_A.bin"
```
Then repeat A3/A4 and compare with the "before" records.

**E2 — firmware-only fallback (if E1 is impossible):** write `reference/firmware_nodemcu_v1.11.5_rebuild.bin` at 0x0 (same commands as C).
This is a rebuild, not the original binary. Re-import `records/settings_export_before.json` through the web UI if needed.

**Rollback triggers:** boot loop or safe-mode entry, lost configuration, no Wi-Fi with known-good credentials, wrong prayer
times, no audio where v1.11.5 played, LCD failure, or any doubt during the first 24 h.

## F. Validation runs (after a successful smoke test)
Execute `docs/HARDWARE_VALIDATION_PLAN.md` section A (A1–A17) and B (B1–B3 before fitting a DS3231). Record each run in `records/test_record_template.csv`.
Only entries in that file, with date, operator, firmware SHA and measured values, count as **physical validation**.

# P1-04 Firmware update and content manifest specification

Status: **DRAFT — documentation only.** ESP32 family only; V1 has no TLS and is excluded.
Tags: [DS] Espressif documentation (to be re-read for the pinned IDF version) · [A] assumption · [R] proposal.

## 1. Key hierarchy (offline keys, never in the repository)
| Key | Purpose | Algorithm [R] | Where the public part lives |
|---|---|---|---|
| `K_boot` | Secure Boot V2 signature of bootloader + app images | RSA-3072 (RSA-PSS); the ECDSA support on C3/S3 is to be verified for the pinned IDF [DS] | eFuse digest (production units only) |
| `K_rel` | Signs firmware release manifests | ECDSA P-256 (mbedTLS) [A: API to confirm] | compiled into the firmware (2 key slots for rotation) |
| `K_content` | Signs content manifests and announcements (Eid) | ECDSA P-256 | compiled into the firmware (2 slots) |
Development units use signed apps **without** hardware Secure Boot (`CONFIG_SECURE_SIGNED_APPS_NO_SECURE_BOOT`) [DS]. eFuse burning (Secure Boot, flash encryption release mode) is irreversible and is done only under a separate, approved production procedure.

## 2. Firmware release manifest (`release-<channel>.json` + detached `release-<channel>.json.sig`)
The signature covers the exact bytes of the JSON file, so no canonicalisation is needed.
```json
{
  "format": 1,
  "channel": "stable",
  "sequence": 17,
  "issued_utc": "2027-02-01T10:00:00Z",
  "expires_utc": "2027-05-01T00:00:00Z",
  "key_id": "rel-2027a",
  "releases": [
    {
      "model": "room_mini", "hw_revs": ["A1", "A2"],
      "version": "2.3.0", "security_version": 3, "min_from_version": "2.0.0",
      "url": "https://github.com/<owner>/<repo>/releases/download/v2.3.0/room_mini_A_2.3.0.bin",
      "size": 1458176, "sha256": "…",
      "notes_url": "https://github.com/<owner>/<repo>/releases/tag/v2.3.0"
    }
  ]
}
```
Device rules:
1. Fetch the manifest and signature over HTTPS with a pinned CA bundle. Verify the signature with `K_rel`. Reject when `sequence` ≤ the last accepted sequence (replay/rollback of the manifest) or when `expires_utc` has passed (freeze attack). If the clock is invalid, the expiry is not checked but the sequence still is.
2. Select the entry by `model` and `hw_rev` from the board descriptor. No entry → no update.
3. Channel `manual`: never polls; installs only a user-supplied signed image (web upload) or a user-confirmed manifest entry.
4. Download into the inactive OTA slot (`esp_https_ota`), check size and SHA-256, then verify the image signature (signed apps / Secure Boot V2) [DS]. Anti-rollback by `security_version` [DS].
5. Reboot into `ESP_OTA_IMG_PENDING_VERIFY`. Run the **offline self-test**: config loads, RTC/clock valid or recoverable, scheduler computes today's times, storage mounts or reports `NotPresent` cleanly, audio sink opens. The self-test must **not** require Wi-Fi or the Internet. On pass, mark valid; on fail or watchdog, the bootloader rolls back [DS].
6. Never update during an active Athan/Iqama event, nor within ±10 min of a scheduled Athan [R].
7. GitHub specifics: the device fetches static assets, not the REST API (unauthenticated limit 60 requests/h per IP [S]), and follows the 302 redirect to `objects/release-assets.githubusercontent.com` [S]. Polling: at most every 12 h with jitter.

## 3. Content manifest (`content.json` + `content.json.sig`, signed with `K_content`)
```json
{
  "format": 1,
  "sequence": 205,
  "issued_utc": "2027-03-10T08:00:00Z",
  "expires_utc": "2027-06-10T00:00:00Z",
  "key_id": "content-2027a",
  "content_version": "2027.03.10-1",
  "items": [
    {
      "id": "athan.makkah.01", "type": "athan", "language": "ar",
      "file": "athan/makkah_01.mp3", "url": "https://…/athan/makkah_01.mp3",
      "size": 3840000, "sha256": "…", "codec": "mp3", "duration_s": 240,
      "published": "2026-11-01", "valid_from": null, "valid_until": null,
      "source": { "name": "…", "url": "…", "rights": { "basis": "own_recording|licence|written_permission", "reference": "doc-id", "redistribution_allowed": true } }
    }
  ],
  "announcements": [
    { "type": "eid_al_fitr", "gregorian_date": "2027-03-10", "status": "confirmed",
      "authority": "UAE Council for Fatwa", "reference_url": "https://www.wam.ae/…", "published_utc": "2027-03-09T19:30:00Z" }
  ]
}
```
`type` takes one of `athan | iqama | notification | khutbah | takbeer | other`.
**Rights gate (normative):** the device refuses to download any item whose `source.rights.redistribution_allowed` is not `true`. Items of type `khutbah` are refused in addition unless `events.friday.download_enabled` is `true` (default **false**, owner decision 2026-12-04). The third-party sermon mirror is **not** an allowed production source at this stage.

### Atomic activation on SD (power-loss safe)
1. Download each new or changed file to `/content/staging/<sequence>/….part`, then verify size + SHA-256 and rename it to its final name inside staging.
2. When all items have been verified, write the new manifest copy into staging. Then **commit** by writing `active_generation = <sequence>` plus a CRC to NVS. The NVS write is the atomic commit point; FAT renames are not used for commit.
3. Playback resolves files through the active generation. Unchanged files are reused by hash, without copying.
4. The previous generation is kept until the new one has been used successfully once, or for 7 days. Then it is garbage-collected.
5. At boot: if the active generation fails its integrity spot check, fall back to the previous generation, then to built-in flash audio (a minimal Athan/beep fallback held in flash) [R].

## 4. Content source modes (normative)
| Mode | Order tried | When everything fails |
|---|---|---|
| `automatic` | home server (if configured and reachable) → remote (GitHub/other) | keep local content; status `content_update_failed` |
| `home_server_only` | home server only | **no fallback**; status `home_server_unreachable` (HA entity + web banner); keep local content |
| `github_only` | remote only | keep local content |
| `offline_only` | none (no network fetch) | manual import via authenticated web upload or SD import; signatures still verified |
A manifest from the home server must carry a valid `K_content` signature. The home server is a cache and cannot alter content (end-to-end signing). The device accepts the highest valid `sequence` from any allowed source.

## 5. Recovery
- Firmware: dual slot + rollback. If both slots fail, ROM download mode via the service port (07). With secure boot, only signed images are accepted.
- Content: previous generation → flash fallback audio.
- Config: last-known-good copy in NVS; factory reset (07).

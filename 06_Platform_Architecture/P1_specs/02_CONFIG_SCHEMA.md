# P1-02 Device configuration schema (ESP32 family)

Status: **DRAFT — documentation only.** V1 keeps its own existing `config.json` format unchanged.

## 1. Principles
- One versioned JSON document (`schema_version`), validated against this spec. Unknown keys are rejected; missing keys take defaults.
- **Prayer method parameters are stored explicitly** (angles, Asr factor, adjustments, rounding) instead of an opaque method name. The UI may offer named presets. The "UAE" preset stays marked **PENDING VALIDATION** until P2 compares it with official tables.
- Secrets (Wi-Fi PSK, MQTT password, web password hash, API tokens) are **not** stored in the JSON. They live in a separate NVS namespace (encrypted when flash encryption is enabled), are never exported in plain text and are never published.
- Every write increments `config_revision` and is logged (who, when, which section — no values of secrets).
- Migration functions `vN → vN+1` are pure core code and are unit-tested.

## 2. Top-level structure
```json
{
  "schema_version": 1,
  "config_revision": 42,
  "device":   { "label": "Majlis", "room": "majlis", "language": "ar", "time_format": "24h" },
  "location": { "city_id": "AE-AZ-ALAIN", "latitude": 24.2075, "longitude": 55.7447, "utc_offset_min": 240 },
  "prayer":   { "...": "see §3" },
  "audio":    { "...": "see §4" },
  "events":   { "...": "see 05" },
  "content":  { "source_mode": "automatic", "home_server_url": "", "remote_base_url": "", "check_interval_h": 12 },
  "update":   { "channel": "stable", "auto_install": false, "install_window": "02:00-04:00" },
  "network":  { "hostname": "athan-xxxxxx", "mdns": true },
  "mqtt":     { "enabled": false, "host": "", "port": 8883, "tls": true, "base_topic": "athan" },
  "web":      { "auth_required": true, "session_minutes": 30 },
  "display":  { "brightness": 70, "auto_brightness": true, "night_mode": { "enabled": true, "from": "22:00", "to": "05:00", "brightness": 10 }, "screen_timeout_s": 60 },
  "diagnostics": { "log_level": "info", "remote_log": false }
}
```
`display` exists only when the board has `has_display`. `content.source_mode` takes one of `automatic | home_server_only | github_only | offline_only` (behaviour in 04 §4).

## 3. `prayer`
| Key | Type / range | Default | Note |
|---|---|---|---|
| `preset` | string | `"uae_pending_validation"` | label only; the values below are authoritative |
| `fajr_angle_deg` | 10.0–20.0 | 18.2 | |
| `isha_mode` | `angle` \| `interval` | `angle` | |
| `isha_angle_deg` | 10.0–20.0 | 18.2 | |
| `isha_interval_min` | 60–120 | 90 | used when `isha_mode = interval` |
| `asr_factor` | 1 \| 2 | 1 | Shafii = 1, Hanafi = 2 |
| `high_lat_rule` | `none` \| `middle_of_night` \| `seventh_of_night` \| `twilight_angle` | `none` | must be implemented before any non-UAE use |
| `adjust_min` | object of 6 ints, −30…+30 | `{fajr:0, sunrise:-3, dhuhr:3, asr:3, maghrib:3, isha:0}` | default = published Dubai set **[pending official validation]** |
| `rounding` | `nearest` \| `up` \| `down` | `nearest` | to be aligned with the official table convention (P2) |
| `hijri_offset_days` | −2…+2 | 0 | display only; never used for Eid |

Defaults are proposals and change only after P2 completes.

## 4. `audio`
| Key | Type | Note |
|---|---|---|
| `outputs.speaker.volume_db`, `outputs.headphone.volume_db`, `outputs.line.volume_db` | number | present only for the outputs the board has |
| `outputs.headphone.max_db` | number | hearing-protection cap |
| `auto_mute_speaker_on_headphone` | bool, default true | needs jack detect |
| `mute` | bool | manual mute |
| `mute_schedules[]` | `{from, to, days[], except_athan: bool}` | `except_athan` default **true**: scheduled mute never silences Athan unless the user explicitly sets false |
| `night_mode` | `{enabled, from, to, volume_cap_db}` | |
| `ducking` | `{enabled, duck_db}` | lower-priority audio is ducked or stopped by higher priority |
| `zones[]` (Home Audio only) | `{id, label, enabled_for: [event types], volume_db}` | |

## 5. Validation rules (examples)
- latitude −90…90, longitude −180…180, UTC offset −720…+840 min in 15-min steps.
- Times `HH:MM` 24 h; schedule windows may span midnight.
- URLs must be `https://` except `home_server_url`, which may be `http://` on the LAN only when the user explicitly accepts a warning. Content remains signature-verified either way (04).
- `update.auto_install = true` is rejected on boards that have no secure update chain configured.

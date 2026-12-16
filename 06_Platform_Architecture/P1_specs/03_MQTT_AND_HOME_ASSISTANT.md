# P1-03 MQTT topic and Home Assistant integration specification

Status: **DRAFT — documentation only.** V1 keeps its existing MQTT/HA discovery implementation; this spec is for the ESP32 family. The V1 design is the starting point.

## 1. Identity (no personal data)
- `device_id` = `athan-` + 6 hex digits of a hash of the factory MAC. The raw MAC is not published.
- Published descriptor: `model`, `hw_rev`, `fw_version`, `content_generation`, `config_revision`, optional `room` label. Coordinates, Wi-Fi SSID and IP addresses are **not** published by default (IP only via the HA device page if the user enables it).

## 2. Topics (`<base>` default `athan`)
| Topic | Dir | QoS | Retain | Payload |
|---|---|---|---|---|
| `<base>/<id>/availability` | dev→ | 1 | yes | `online` / `offline` (LWT) |
| `<base>/<id>/state` | dev→ | 1 | yes | JSON: next_prayer, next_time, audio_state, mute, volumes, time_source, content_generation, update_state, last_error |
| `<base>/<id>/prayers/today` | dev→ | 1 | yes | JSON: six times + date + method preset label |
| `<base>/<id>/event` | dev→ | 1 | no | JSON: `{type, event_id, at, result}`, e.g. athan_started, playback_error, content_updated |
| `<base>/<id>/diag` | dev→ | 0 | no | heap, uptime, rssi, reset_reason (rate ≤ 1/min) |
| `<base>/<id>/cmd/<name>` | →dev | 1 | **no** | JSON with `request_id` (UUID) and arguments |
| `<base>/<id>/cmd_ack` | dev→ | 1 | no | `{request_id, status, detail}` |
| `<base>/group/<group>/cmd/<name>` | →dev | 1 | no | group commands (§4) |

Commands: `stop`, `mute` `{on}`, `volume` `{output, db}`, `play` `{content_id}`, `test_athan`, `reboot`, `content_check`, `update_check`, `update_install` `{version}` (only if config allows), `eid_confirm` `{event, date}` (05 §4), `config_patch` `{section, values, expected_revision}`.
- **Idempotency:** the device keeps the last 32 `request_id`s and acknowledges duplicates without re-executing them.
- **Optimistic concurrency:** `config_patch` is rejected when `expected_revision` ≠ the current revision.
- Commands are never retained (prevents replay at reconnect).

## 3. Home Assistant discovery
Discovery prefix `homeassistant`, one HA device per unit. Proposed entities:
| Entity | HA platform |
|---|---|
| Next prayer, next prayer time, each prayer time today | `sensor` (timestamp) |
| Audio state, time source, content generation, last error | `sensor` |
| Mute | `switch` |
| Volume per output | `number` |
| Stop, test Athan, content check | `button` |
| Content source mode, update channel | `select` |
| Firmware update | `update` (reports installed/latest; install only if allowed) |
| Eid candidate awaiting confirmation | `binary_sensor` + `button` (confirm), see 05 |
| Online | availability topic |

## 4. Group / multi-room
- Group membership is stored on the device (`events` config) and in the home server; group commands carry `start_at_utc` (≥ 2 s in the future) so that each device can pre-buffer and start from its own clock.
- The device reports `started_at_utc` and its measured start offset in `event`, so alignment can be **measured** (P3). No synchronisation guarantee is claimed.
- Scheduled Athan does **not** depend on group commands: each device schedules locally; groups are for ad-hoc playback.

## 5. Broker security
- Per-device username/password (or client certificate) and broker ACL limited to `<base>/<id>/#` plus the subscribed group topics.
- TLS (8883) recommended on the LAN and mandatory when the broker is off-LAN. The CA certificate is configurable.
- Reconnect with exponential backoff (1 s → 5 min, jitter); state is re-published after reconnect.
- MQTT failure never affects scheduling or playback.

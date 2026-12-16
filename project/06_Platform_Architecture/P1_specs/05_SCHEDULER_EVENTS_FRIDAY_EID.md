# P1-05 Scheduler, event types, Friday sermon and Eid Takbeerat

Status: **DRAFT — documentation only.** V1 is unchanged and gets no sermon or Takbeerat features.

## 1. Event types and policies
| Type | Trigger | Priority | Missed-event policy (late boot / power loss) |
|---|---|---|---|
| Athan (5 prayers) | prayer time | 1 (highest) | play if ≤ `late_window_min` (default 2) after the time, otherwise skip and log; at most once (ledger) |
| Iqama | prayer time + per-prayer delay | 2 | same as Athan |
| Pre-prayer notification | prayer time − N min | 3 | skip if missed |
| Takbeer (Eid) | confirmed Eid periods (§4) | 4 | resume within an active period after reboot, from the start of the next item; never before confirmation |
| Friday sermon | configured Friday time (§3) | 5 | no catch-up |
| Other (adhkar, custom) | configured | 6 | per item |
Higher priority stops or ducks lower priority (configurable). Scheduled mute never silences Athan unless `except_athan = false`.
**Ledger:** the existing `athan::EventLedger` (V1 `common/lib`) is the reference design. The ESP32 family uses a **new versioned copy** with an extended event-ID space so that V1's binary format and IDs stay untouched (09). At-most-once semantics are retained, including the accepted trade-off that a power failure between commit and playback means a missed event, never a duplicate.

## 2. Day computation
The scheduler computes the day's event table at 00:00:05 local time, at boot, after a clock change > 60 s, and after a config change. It evaluates once per second. Event times are minutes since local midnight (UTC+4, no DST); DST-capable logic is kept in the core for other regions.

## 3. Friday sermon (feature exists, downloads disabled)
| Setting | Default | Note |
|---|---|---|
| `events.friday.enabled` | **false** | playback of locally available, rights-cleared files only |
| `events.friday.download_enabled` | **false** | stays false until written permission / explicit licence is confirmed (owner decision) |
| `events.friday.time` | *empty* (must be set by the user) | UI may show "12:45 (reported nationwide from 2026-01-02; source: Al Bayan/Khaleej Times quoting the Authority — primary document not retrieved)" as a suggestion; never hard-coded |
| `events.friday.language` | `ar` | ar / en / ur |
| `events.friday.keep_previous` | true | the previous valid sermon is kept when a new one fails validation |
Each stored sermon records the date, source, rights reference, size and SHA-256 (from the content manifest).

## 4. Eid Takbeerat (confirmation state machine)
```
             calculated Hijri (local)                 signed announcement OR authenticated manual confirm
  (none) ───────────────────────────▶ CANDIDATE ───────────────────────────────────────────────▶ CONFIRMED ──▶ SCHEDULED ──▶ DONE
                                          │  official date differs / user rejects                       │
                                          ▼                                                             ▼
                                      REJECTED                                         CANCELLED (signed retraction or user)
```
- **CANDIDATE** is created ±1 day around the calculated date for display only ("Eid expected around …, awaiting confirmation"). **No audio plays from CANDIDATE.**
- **CONFIRMED** requires either:
  a) a `K_content`-signed `announcements[]` entry (04 §3) published by the maintainer after the official UAE Council for Fatwa announcement, carrying the authority and reference URL; or
  b) a manual confirmation by an authenticated user (local web UI, or HA via `cmd/eid_confirm` with `request_id`), entering or confirming the Gregorian date.
- An unauthenticated or unsigned source can never confirm.
- **Takbeer periods** are user-defined lists of `{start, end, days_relative_to_eid, volume_db, outputs/zones}` with **no built-in default schedule**. The UI explains that the timing should follow the user's approved local practice; no ruling is encoded.
- Offline device without confirmation: nothing plays. An explicit opt-in `play_on_calculated_date` exists, default **false**, with a warning text.

## 5. Display of Hijri date
Computed locally (arithmetic calendar) with `hijri_offset_days` ±2. It is labelled "approximate" in the UI and is never used for scheduling religious events.

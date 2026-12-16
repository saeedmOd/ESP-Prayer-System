# P1-06 Security and reliability threat model (ESP32 family)

Status: **DRAFT — documentation only.**

## 1. Assets
Correct and timely Athan (safety of religious practice), device availability, firmware integrity, content integrity and rights compliance, user credentials (Wi-Fi, MQTT, web), home network (the device must not become a pivot), privacy (location, presence patterns).

## 2. Actors
LAN user or guest device; compromised device on the LAN; Internet attacker (MITM on remote fetch); compromised mirror or home server; physical attacker with access to the device or service port; the maintainer's own build/release machine (supply chain).

## 3. Threats and controls
| # | Threat | Control (spec reference) | Residual |
|---|---|---|---|
| T1 | LAN client changes config or installs firmware (the V1 problem) | Mandatory web authentication (password set at provisioning, hashed with salt), sessions + CSRF tokens, rate limiting; OTA only of **signed** images (04) | Weak user password |
| T2 | Malicious firmware via a spoofed update source | HTTPS + pinned CA; `K_rel`-signed manifest; signed app images; anti-rollback (04) | Key theft → key ceremony, offline keys, rotation slots |
| T3 | Tampered or unlicensed content via mirror/home server | `K_content` signatures; rights gate (04 §3) | — |
| T4 | Replay of an old manifest (downgrade) | `sequence` monotonic + `expires_utc` + `security_version` | Clock invalid → expiry unchecked (sequence still protects) |
| T5 | MQTT command injection | Per-device credentials + ACL; commands non-retained, `request_id` idempotency; config patches need `expected_revision` (03) | Broker admin compromise |
| T6 | Physical extraction of Wi-Fi/MQTT secrets | Flash encryption (release mode) + encrypted NVS on production units; secure download mode | Development units unprotected (documented) |
| T7 | Service port abuse | Internal keyed connector, no power pins; factory reset requires deliberate two-step action (07); production: secure download mode | Physical access = high trust |
| T8 | Default credentials | Unique per-device setup password on the label; no shared default | Label lost → factory reset path |
| T9 | Power loss during OTA / content swap / config write | Dual slot + rollback; NVS generation commit; last-known-good config (04 §3, §5) | — |
| T10 | Corrupted or failing SD card | Mount/health checks, SHA-256 on activation, fallback generation, flash fallback audio; card-detect | Card wear → diagnostics warning |
| T11 | Network loss / server down | Local scheduling; no runtime dependency on HA, MQTT or home server | — |
| T12 | Watchdog/hang in audio or network | Task WDT on all tasks, interrupt WDT, bounded queues, reset-reason logging; boot-loop counter → safe mode (Phase 1 `boot_guard` concept reused as design) | — |
| T13 | Wrong time → wrong Athan | RTC with OSF detection, plausibility (`AthanTime`), NTP only from configured servers, clock-jump handling (05 §2) | RTC battery depletion → diagnostics |
| T14 | Privacy leakage | No coordinates/SSID published; diagnostics without personal data; telemetry off by default | — |
| T15 | Supply chain (build machine, dependencies) | Pinned versions + lock files, reproducible builds, release signing on a separate machine/token, licence and dependency review | — |

## 4. Production-only steps (separate approval)
Secure Boot V2 eFuse programming, flash encryption release mode, disabling or securing ROM download mode, and key ceremony records. **None of this is done on development units.**

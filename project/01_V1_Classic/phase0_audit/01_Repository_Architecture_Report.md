# 01 — Current Repository Architecture Report (baseline v1.11.5, commit bff807e)

## 1. Toolchain and dependencies [CODE]
| Item | Value |
|---|---|
| Build system | PlatformIO (`platformio.ini`) |
| Environment | `[env:nodemcu]`, `platform = espressif8266`, `board = nodemcu`, `framework = arduino` |
| Filesystem | LittleFS (`board_build.filesystem = littlefs`) |
| Flash mode | `dout` |
| Monitor | 115200 baud |
| Pre-script | `extra_script.py` (auto-uploadfs disabled because it erased `config.json`) |
| lib_deps | RTClib, NTPClient, ArduinoJson, PubSubClient, LiquidCrystal_I2C, ESPAsyncWebServer-esphome, DFRobotDFPlayerMini, EspSoftwareSerial, SPI, Adafruit BusIO |
| Versions | **No library versions are pinned** → builds are not reproducible. |
| Unused deps | RTClib and NTPClient are declared but not referenced in `src/` (time uses `configTime()`/`getLocalTime()`). |

## 2. Tree (excluding images)
```
platformio.ini, extra_script.py, README.md, README_AR.md
include/  18 headers (hardware.h, settings.h 288 lines, storage.h 791 lines, …)
src/      18 modules (web_server.cpp 3800 lines, storage.cpp 3103, settings.cpp 1658, prayer.cpp 969, dfplayer.cpp 861 …)
data/     config.json, audio.json, prayer.json, web/ (index.html, settings.html 1828 lines, script.js 2072 lines, style.css, wifi.html)
diagrams/ block-diagram.md, connection-map.md, system-flow.md, wiring-diagram.svg
pcb/      BOM.md, netlist.csv, Fritzing .fzz + breadboard PNG, EasyEDA import guide, Fritzing pinout/wiring guides
test/     README only (no tests)
lib/      README only
.continue/agents/*.yaml  (AI-editor configs; only placeholder keys found — no secrets)
```

## 3. Module map [CODE]
| Module | Files | Responsibility | Observations |
|---|---|---|---|
| Entry | main.cpp | setup()/loop(); gates services on Wi-Fi + NTP | Prayer, DFPlayer, display and MQTT are only initialised **after Wi-Fi connects and NTP succeeds** |
| Time | time_manager.cpp | `configTime()` + blocking wait (30×500 ms) | No RTC; no offline time source |
| Prayer engine | PrayerTimes.cpp/.h | Astronomical calculation, 9 method presets, per-prayer tune | Pure C++ → portable to V2. `high_latitude_rule` setting is stored but never used by the engine |
| Scheduler | prayer.cpp | Azan/Iqama/Adhkar/Quran/custom alerts, 1 s tick, 2-minute trigger window | "Played" flags live in RAM only |
| Audio | dfplayer.cpp | DFPlayer via SoftwareSerial 9600 (RX=D6/GPIO12, TX=D5/GPIO14) | Busy state estimated with a 15 s timer; contains blocking `delay()` calls |
| HW I/O | hardware.cpp/.h | Encoder (polled), buzzer tones (`tone()`), stop button (disabled) | Encoder not interrupt driven |
| UI | display.cpp, rotary_menu.cpp | LCD 16×2 I2C (`Wire.begin(4,5)`) + menu | |
| Storage/Settings | storage.cpp, settings.cpp | JSON config on LittleFS with temp/backup/verify/rename | Robust write pattern (good) |
| Web | web_server.cpp + data/web | ESPAsyncWebServer, gzip assets, settings UI, Wi-Fi setup page | Largest module; several heap/OOM fixes in history |
| Wi-Fi | wifi_manager.cpp | STA with timeout, AP fallback (softAP) | |
| OTA | ota_manager.cpp | ArduinoOTA (password only if set) + HTTP pull update via `Update` | No rollback/health check; HTTP (not HTTPS), no image signature |
| MQTT | mqtt_manager.cpp | PubSubClient | **Non-functional stub**: never calls `connect()`, `subscribe()` or `publish()`; uses compile-time `MQTT_SERVER "192.168.0.100"` instead of stored settings |
| API | api_client.cpp | AlAdhan diagnostics | TLS disabled on ESP8266 → local calculation used |
| Logging | event_log.cpp | Batched event log to LittleFS | |
| Dead code | include/sensor_manager.h | Defines globals in a header (`gmtOffset_sec = 14400`) | Not included anywhere |

## 4. Runtime flow [CODE]
`setup()`: Serial → storage → event log → settings → Wi-Fi → web server → `initialize_network_services()` (OTA, time, **return early if NTP fails**, MQTT, DFPlayer, prayer, display) → command handler → hardware → rotary menu.
`loop()`: hardware → Wi-Fi → (if connected: init services, OTA, MQTT, time) → prayer + menu (**only if services initialised**) → DFPlayer → web → API test → event log.

## 5. Portability assessment for V2
| Reusable as-is or with light changes | Needs a hardware abstraction | Replace for V2 |
|---|---|---|
| PrayerTimes engine, scheduler rules, settings schema/JSON, web assets, event log format | time source, audio player, inputs, display, storage FS | DFPlayer driver, SoftwareSerial, ESP8266WiFi/ESP8266HTTPClient specifics, ArduinoOTA→IDF OTA with rollback |

## 6. Strengths
Modular file split, atomic config writes with backup, AP-mode provisioning, gzip web assets, event log, extensive settings UI, clear git history with tags.

## 7. Key risks (details in 03)
Offline operation impossible; duplicate playback after reboot; MQTT not implemented; OTA without authentication by default and without rollback; blocking delays; no pinned library versions; no automated tests; documentation inconsistent across `hardware.h`, `pcb/netlist.csv`, `diagrams/connection-map.md` and `pcb/BOM.md`.

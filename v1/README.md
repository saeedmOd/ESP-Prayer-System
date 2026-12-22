<p align="center">
  <img src="assets/images/esp-prayer-system-v1.jpg" width="100%" alt="ESP Prayer System V1: ESP8266, LCD, encoder, DFPlayer Mini and speaker">
</p>

# ESP Prayer System — V1 technical documentation

V1 is the ESP8266 generation: a NodeMCU field unit and an unbuilt ESP-12F board design sharing one PlatformIO firmware. For the project overview, see the [main README](../README.md). An Arabic summary of the original release is kept in [README_AR.md](README_AR.md).

**Source on `main`: [1.12.0-rc1](firmware/include/version.h).** The candidate has [recorded builds and host tests](docs/PHASE1_STABILIZATION.md), but [device validation is pending](validation/nodemcu/STATUS.md). The latest [published release, v1.11.5](https://github.com/saeedmOd/ESP-Prayer-System/releases/tag/v1.11.5), uses the older repository layout.

**Table of contents** · [Build](#build) · [Hardware](#hardware) · [Firmware](#firmware) · [Scheduling and audio](#scheduling-and-audio) · [Setup](#setup) · [Validation](#validation) · [Troubleshooting](#troubleshooting) · [Earlier releases](#earlier-releases)

## Build

Install [PlatformIO Core](https://docs.platformio.org/en/latest/core/installation/index.html). From the repository root, build the NodeMCU firmware without flashing a device:

```sh
cd v1/firmware
pio run -e nodemcu
```

The [Arduino project](firmware/platformio.ini) depends on [V1 libraries](../common/lib) outside the firmware directory. Keep the full checkout. For the ESP-12F profile, run `pio run -e esp12f_pcb_v1` from the same directory. Platform, framework, toolchain and library versions are pinned; see [build and test notes](docs/BUILD_AND_TEST.md).

> [!WARNING]
> Before flashing a field unit, verify two full-flash backups using the [backup and rollback procedure](validation/nodemcu/PROCEDURE.md). A failed LittleFS mount can trigger formatting. Do not run `uploadfs` on a configured unit: it replaces the filesystem, including Wi-Fi settings.

## Hardware

The two profiles are **not electrically interchangeable**. The table uses ESP8266 GPIO numbers. See the [pin map](docs/GPIO_MAP.md) for board labels.

| Profile | Encoder A / B / push | Buzzer | STOP |
| --- | --- | --- | --- |
| `nodemcu` · field unit | 13 / 15 / 2 | GPIO0 | Not fitted |
| `esp12f_pcb_v1` · [unbuilt PCB](hardware/easyeda/revB6_1a/OPEN_ITEMS.md) | 13 / 16 / 2 | GPIO15 | GPIO0 after boot |

Both use GPIO12 (ESP RX) and GPIO14 (ESP TX) for DFPlayer serial at 9600 baud. The LCD and optional DS3231 share GPIO4 (SDA) and GPIO5 (SCL). At reset, GPIO15 must be low and GPIO0 and GPIO2 high. Older diagrams in [`hardware/diagrams`](hardware/diagrams) are kept for history; where they differ, the pin map is authoritative.

<details>
<summary>ESP-12F schematic · Rev B6.1a, sheet 1</summary>

Design review only. This is not the NodeMCU wiring diagram.

![ESP-12F schematic showing the controller, DFPlayer, display and controls](hardware/easyeda/revB6_1a/Schematic_revB6_1a_page1.png)

</details>

## Firmware

On a normal boot, [the firmware](firmware/src/main.cpp) initializes local services before Wi-Fi. Scheduling needs a valid clock, not a continuous network connection.

```mermaid
flowchart LR
    ntp[Wi-Fi / SNTP] --> clock[System clock]
    rtc[Optional DS3231] <--> clock
    clock --> engine[Prayer times]
    config[LittleFS settings] --> engine
    engine --> scheduler[Scheduler]
    clock --> scheduler
    scheduler <--> ledger[Daily event ledger]
    scheduler --> audio[DFPlayer Mini]
    scheduler --> tone[Buzzer]
    scheduler --> lcd[16x2 LCD]
```

[Timekeeping](firmware/src/time_manager.cpp) starts SNTP in the background. A DS3231 with a valid reading can restore time after power loss. The documented field unit has no RTC, so scheduled alerts wait for network time after a cold start.

After three consecutive crash resets, the [boot guard](firmware/src/boot_guard.cpp) suspends scheduling, HTTP and MQTT. Recovery then depends on Wi-Fi and a configured OTA updater; there is no automatic rollback.

## Scheduling and audio

The [scheduler](firmware/src/prayer.cpp) recalculates when time becomes valid and when the day changes. Sunrise appears in the timetable but triggers neither Athan nor Iqama.

- **Calculation:** The [engine](../common/lib/prayer_engine/src/PrayerTimes.cpp) uses coordinates and a whole-hour UTC offset. V1 applies the selected method and per-prayer offsets, then adds Iqama delays. There is no automatic daylight-saving adjustment. Selecting the [API source](firmware/src/api_client.cpp) still uses local calculation; the client does not fetch a remote timetable.
- **Alerts:** Athan and Iqama can trigger in the scheduled minute or the next. The [DFPlayer driver](firmware/src/dfplayer.cpp) queues commands for numbered microSD folders and tracks. Other events include Adhkar, Friday Al-Kahf, Quran recitations and a custom alert.
- **Reboots:** The [event ledger](firmware/src/played_ledger.cpp) records each scheduled prayer alert before playback. A reset after that write can silence the alert. A failed write allows playback but risks a repeat after reboot.

> [!IMPORTANT]
> The [settings page](firmware/data/web/settings.html) sends `Egyptian`, but the scheduler expects `Egypt`. In v1.11.5 and in this candidate, selecting Egyptian calculation in the UI falls back to Umm al-Qura. Check the timetable against your local reference.

## Setup

1. **Check storage.** The [web assets](firmware/data/web) must already be present under `/web` on LittleFS. A firmware build does not install them. Keep `/config.json` and device backups private.
2. **Connect.** With Wi-Fi enabled and no saved SSID, the [device](firmware/src/wifi_manager.cpp) starts an access point. Read its IP address over serial at 115200 baud. Open `/` for Wi-Fi setup, then use the assigned network address for the dashboard.
3. **Configure.** In `/settings.html`, set coordinates, calculation method and audio selections. Check `location.timezone` in the configuration and match the folder and track numbers to your own microSD audio.

**Optional MQTT:** Set a broker, port and topic prefix and enable [MQTT](firmware/src/mqtt_manager.cpp). The client publishes `status`, `state` and `event`, subscribes to `cmd` and sends Home Assistant discovery messages.

**Network access:** Use a trusted network. The [HTTP interface](firmware/src/web_server.cpp) has no authentication and can change OTA settings. Standard [ArduinoOTA](firmware/src/ota_manager.cpp) requires a password when enabled. MD5 checks integrity, not publisher identity.

## Validation

Run `pio test -e native` from `v1/firmware` with host GCC/G++ on `PATH`. The stabilization report records **23 passing host tests**: 5 for prayer calculations, 8 for clock recovery and 10 for scheduling. The [tests](firmware/test) do not replace [bench validation](docs/HARDWARE_VALIDATION_PLAN.md).

Run the read-only checks from the repository root with Python 3 and Git:

```sh
python v1/tools/check_gpio_docs.py
python tools/v1_freeze/check_v1_freeze.py
```

The [UAE study](../project/07_Prayer_Times_Validation/P2_PRAYER_VALIDATION_REPORT.md) compares calculations with an astronomical reference, not official Awqaf tables.

<details>
<summary>Abu Dhabi, 2026 — how the calculation presets differ</summary>

The vertical axis shows minutes relative to an Astral/NOAA calculation using Dubai parameters. The middle panel is a test configuration, not a selectable V1 preset.

![Daily differences for the V1 UAE preset, Dubai test parameters and MWL in Abu Dhabi](../project/07_Prayer_Times_Validation/P2_engine_vs_reference_AbuDhabi_2026.png)

</details>

## Troubleshooting

### Known open issues

All of these issues are open in release v1.11.5. Unless a row states otherwise, they are also open in the source on `main` (1.12.0-rc1).

| Symptom | Affected versions | Cause | Status and workaround |
| --- | --- | --- | --- |
| The device stays on the `ESP-Prayer-Setup` access point after a Wi-Fi drop or after booting before the router | v1.11.5, 1.12.0-rc1 | The [Wi-Fi manager](firmware/src/wifi_manager.cpp) enters setup mode on the first disconnect and never retries the saved network | **Open.** A fix is in development and has not been tested on hardware or released. Workaround: power-cycle the device after the router is up. |
| Safari downloads `index.html.gz` instead of showing the page | Only images whose LittleFS contains gzip copies of the web assets; the published sources include none | When a gzip copy exists, [`send_file()`](firmware/src/web_server.cpp) serves it with `Content-Disposition: inline; filename="index.html.gz"` | **Open.** Probable cause identified; a fix is in development and has not been tested on an iPhone or released. Workaround: use a filesystem image without `.gz` files. |
| No Athan after booting without the router | v1.11.5 | Prayer scheduling starts only after Wi-Fi and NTP succeed | **Open in v1.11.5.** 1.12.0-rc1 starts local services before Wi-Fi; this is not yet validated on hardware. Workaround: power-cycle with the router available. |
| Web page shows static values or does not react on an older iPhone | v1.11.5, 1.12.0-rc1 | `script.js` uses syntax that needs iOS 13.4 or later; spacing needs iOS 14.5 or later | **Open.** Use a newer browser for configuration. |
| Egyptian method gives Umm al-Qura times | v1.11.5, 1.12.0-rc1 | UI/firmware value mismatch, see [Scheduling and audio](#scheduling-and-audio) | **Open.** Verify the timetable; choose another method until fixed. |

### Configuration and expected behavior

| Symptom | Cause | What to do |
| --- | --- | --- |
| LCD shows `Syncing Time` / `Please Wait` | No valid clock yet: no SNTP response and no usable DS3231 ([display](firmware/src/display.cpp)) | Check Wi-Fi and internet access, or fit a DS3231 |
| No audio for an event | DFPlayer plays numbered folders and tracks only | Check that the configured folder and track exist on the microSD card and that volume is not 0 |
| Network OTA does not start | OTA starts only when enabled and a password is set ([OTA manager](firmware/src/ota_manager.cpp)) | Set a password with `POST /api/settings/network` (`otaPassword`, 8–32 characters); the web page has no field for it. See the [stabilization report](docs/PHASE1_STABILIZATION.md). |
| MQTT never connects | The broker address is empty by default | Set broker, port and topic prefix, then enable MQTT |

## Earlier releases

Identify older builds by [Git tag](https://github.com/saeedmOd/ESP-Prayer-System/tags), not just the embedded version string. These tags define `nodemcu` at the repository root.

| Git tags | Version in the tagged source |
| --- | --- |
| `v1.0-stable`, `v1.1.0`, `v1.2.0`, `v1.3.0`, `v1.4.0`, `v1.5.0`, `v1.6.0`, `v1.7.0` | `1.0.0` |
| `v1.9.3` | `1.9.3` |
| `v1.10.0`, `v1.11.0` | `1.10.0` |
| `v1.11.5` | `1.11.4` |

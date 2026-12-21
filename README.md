<p align="center">
  <img src="assets/images/esp-prayer-system-banner.jpg" alt="ESP Prayer System banner: illustration of the V1 hardware — NodeMCU ESP8266 board, 16×2 I²C LCD showing the time and the next prayer, KY-040 rotary encoder, DFPlayer Mini with microSD and a speaker, connected by their I²C, UART and GPIO lines" width="100%">
</p>

# ESP Prayer System

[![V1 target: ESP8266](https://img.shields.io/badge/V1-ESP8266-155E75)](v1/firmware/include/board_profile.h) [![Build system: PlatformIO](https://img.shields.io/badge/build-PlatformIO-334155)](v1/firmware/platformio.ini) [![Hardware validation: pending](https://img.shields.io/badge/bench%20validation-pending-995B10)](v1/validation/nodemcu/STATUS.md)

An ESP8266 prayer-time clock. It calculates the daily timetable on the device, shows the next prayer on a 16×2 LCD and announces Athan and Iqama through a DFPlayer Mini or a buzzer. A rotary encoder provides local control; Wi-Fi adds time synchronization, a local web interface and optional MQTT.

**Table of contents** · [Features](#features) · [Project status](#project-status) · [Documentation](#documentation) · [Repository layout](#repository-layout) · [License](#license-and-provenance)

## Features

| Area | V1 firmware |
| --- | --- |
| Prayer times | Calculated on the device from coordinates and a whole-hour UTC offset; selectable method, Asr rule and per-prayer offsets |
| Scheduling | Athan and Iqama (per-prayer delays), morning and evening Adhkar, Friday Al-Kahf, scheduled Quran recitations and a custom alert |
| Local interface | 16×2 I²C LCD with time and next-prayer countdown; rotary-encoder menu for prayer times, volume and backlight |
| Audio | DFPlayer Mini playing numbered tracks from microSD, plus a buzzer for tones and alarms |
| Network | Local web interface, setup access point, SNTP, optional MQTT with Home Assistant discovery, password-protected network OTA |
| Reliability | Scheduling runs without Wi-Fi once the clock is valid; a persistent ledger is designed to prevent repeated announcements after a reboot; optional DS3231 RTC |

Details, limitations and known issues are in the [V1 documentation](v1/README.md).

## Project status

| Item | Status |
| --- | --- |
| [Release v1.11.5](https://github.com/saeedmOd/ESP-Prayer-System/releases/tag/v1.11.5) | Latest published release; original repository layout |
| V1 source on `main` — [1.12.0-rc1](v1/firmware/include/version.h) | [Recorded builds and host tests](v1/docs/PHASE1_STABILIZATION.md); [device validation pending](v1/validation/nodemcu/STATUS.md) |
| ESP-12F board | [Design review](v1/hardware/easyeda/revB6_1a/OPEN_ITEMS.md) only; not fabricated |
| V2 | Separate future platform. The [placeholder](v2/README.md) names ESP32-S3; the [Smart Basic plan](project/02_V2_Smart_Basic/V2_SMART_BASIC_ARCHITECTURE_AND_PLAN.md) proposes ESP32-C3. Neither provides V2 product firmware. |

## Documentation

| Topic | Where |
| --- | --- |
| Build, hardware, firmware, setup and troubleshooting | [V1 documentation](v1/README.md) |
| GPIO map for both board profiles | [GPIO map](v1/docs/GPIO_MAP.md) |
| Build and host tests | [Build and test notes](v1/docs/BUILD_AND_TEST.md) |
| Backup, flashing and rollback of a configured unit | [NodeMCU procedure](v1/validation/nodemcu/PROCEDURE.md) |
| Prayer-time validation study | [UAE study](project/07_Prayer_Times_Validation/P2_PRAYER_VALIDATION_REPORT.md) |
| Development-kit evaluation | [ESP-IDF experiments](project/evaluation/P3_devkit_test_firmware) for ESP32-C3 and ESP32-S3; not V1 upgrades |
| Engineering archive and product concepts | [Start here](project/00_START_HERE.md) · [Living Room](project/03_Living_Room) · [Room Mini](project/04_Room_Mini) · [DIN Rail](project/05_DIN_Rail) |

## Repository layout

| Path | Contents |
| --- | --- |
| [`v1/`](v1) | ESP8266 firmware, web assets, tests, wiring, board revisions and validation material |
| [`common/lib`](common/lib) | Frozen V1 libraries: prayer engine, time policy and event ledger ([freeze guard](tools/v1_freeze)) |
| [`v2/`](v2) | Placeholder for the future platform |
| [`project/`](project) | Plans, decisions, evaluations and design studies |
| [`assets/images/`](assets/images) | Repository images |

## License and provenance

No repository-wide license is specified. **This README grants no rights to use, modify or redistribute the code.** The V1 prayer engine’s origin and license remain unresolved. The [provenance review](project/06_Platform_Architecture/P1_specs/10_LICENSING_AND_PROVENANCE.md) calls for withholding publication and redistribution of that engine pending clarification. Check third-party terms separately.

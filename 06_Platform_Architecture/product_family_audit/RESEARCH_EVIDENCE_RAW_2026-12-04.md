# Raw research evidence (web search answers + direct fetches)

Secondary-source answers are NOT treated as verified unless the report says so.

## c3

The ESP32-C3 features a 32-bit RISC-V single-core processor running up to 160 MHz [1]. It includes 384 KB ROM, 400 KB SRAM [1], and does not support PSRAM [1]. The chip offers 16 or 22 GPIOs [1]; modules ESP32-C3-MINI-1 and ESP32-C3-WROOM-02 both provide 15 GPIOs [2][3]. Strapping pins are GPIO2, GPIO8, and GPIO9 [1][4]. SPI flash uses pins 19, 20, 21, 22, 23, and 24 [1]. The chip includes one I2S interface [1], no parallel RGB/LCD support [1][5], Bluetooth 5 (LE only) [1], and a USB Serial/JTAG controller [1]. Secure Boot V2 and flash encryption are supported [1][6].

Sources:
- ESP32-C3 Series
  https://documentation.espressif.com/esp32-c3_datasheet_en.pdf
- ESP32-C3-MINI-1 & ESP32-C3-MINI-1U Datasheet
  https://documentation.espressif.com/esp32-c3-mini-1_datasheet_en.html
- ESP32-C3-WROOM-02U
  https://documentation.espressif.com/esp32-c3-wroom-02_datasheet_en.pdf
- Schematic Checklist - ESP32-C3 -  — ESP Hardware Design Guidelines latest documentation
  https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32c3/schematic-checklist.html
- ESP32-C3
  https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32c3/esp-dev-kits-en-master-esp32c3.pdf

## s3

The ESP32-S3 is a dual-core Xtensa LX7 microprocessor clocked up to 240 MHz [1][2][3]. It features 512 KB of internal SRAM [1][2][4]. The ESP32-S3-WROOM-1 module supports 8 MB of Octal PSRAM in the N16R8 variant [2]. It provides 36 usable GPIOs on the module (out of 45 on the SoC) [1][2]. Peripherals include two I2S interfaces [1][2], a full-speed USB 2.0 OTG interface [1][2], and a parallel LCD interface supporting 8-bit to 16-bit RGB, I8080, and MOTO6800 [1][2]. As noted, GPIO35, GPIO36, and GPIO37 are used for internal Octal PSRAM communication and are unavailable for other purposes [2][5][6].

Sources:
- ESP32-S3 Series
  https://documentation.espressif.com/esp32-s3_datasheet_en.pdf
- ESP32-S3-WROOM-1U
  https://documentation.espressif.com/esp32-s3-wroom-1_wroom-1u_datasheet_en.pdf
- ESP32-S3 Wi-Fi & BLE 5 SoC | Espressif Systems
  https://www.espressif.com/en/products/socs/esp32-s3
- ESP32-S3
  https://documentation.espressif.com/esp32-s3_technical_reference_manual_en.pdf
- ESP32-S3
  https://documentation.espressif.com/espressif-esp-dev-kits/en/latest/esp32s3/esp-dev-kits-en-master-esp32s3.pdf

## adhan

The batoulapps/Adhan library is a high-precision prayer time calculation library licensed under the MIT License [1]. Supported languages include Swift, JavaScript (TypeScript), and Kotlin [1][2][3]. While the main repository lists an unofficial C port (radcheb/adhan-c) [1][4], there is no official C or C++ port from the batoulapps team [1].

The radcheb/adhan-c repository is licensed under the MIT License [4]. Its status is stagnant; it has been diverged from the parent repository for years [4][5].

The library supports various calculation methods, including the Dubai method, which uses 18.2-degree angles for both Fajr and Isha [2][6]. Other parameters include:

Madhab: Shafi (earlier Asr) and Hanafi (later Asr) [2][6].

High Latitude Rules: Middle of the night, Seventh of the night, and Twilight angle [2][6].

Adjustments: Users can apply custom minute offsets for each prayer [2][6].

The library is available at https://github.com/batoulapps/Adhan and the C port is at https://github.com/radcheb/Adhan.

Sources:
- batoulapps/Adhan
  https://github.com/batoulapps/Adhan
- radcheb/Adhan
  https://github.com/radcheb/Adhan
- batoulapps/adhan-kotlin
  https://github.com/batoulapps/adhan-kotlin/
- batoulapps/adhan-js
  https://github.com/batoulapps/adhan-js
- master...radcheb:Adhan:master
  https://github.com/batoulapps/Adhan/compare/master...radcheb:Adhan:master

## asaab

The a-saab/PrayerTimes repository is a C++ library designed for calculating Islamic prayer times, optimized for Arduino and ESP-based microcontrollers [1][2]. It is licensed under the MIT License [3][4]. The library supports multiple calculation methods, including MWL, ISNA, Umm al-Qura, Egyptian, Karachi, Tehran, and Jafari [1]. For high-latitude regions (above 66.5°), it provides four adjustment methods: NONE, MIDDLE_OF_NIGHT, ONE_SEVENTH, and ANGLE_BASED [1][2].

PrayTimes.org (Hamid Zarrabi-Zadeh) provides a JavaScript library, PrayTime, which is licensed under the MIT License as of version 3.0.0 [5][6]. The library uses standard astronomical formulas for Dhuhr, Sunrise, Sunset, Fajr, and Isha [7]. For high-latitude locations where twilight persists, it employs three primary methods: Middle of the Night, One-Seventh of the Night, and the Angle-Based method [7].

Sources:
- a-saab/PrayerTimes
  https://github.com/a-saab/PrayerTimes
- README.md
  https://github.com/a-saab/PrayerTimes/blob/main/README.md
- LICENSE at main · a-saab/PrayerTimes
  https://github.com/a-saab/PrayerTimes/blob/main/LICENSE
- library.properties
  https://github.com/a-saab/PrayerTimes/blob/main/library.properties
- Changelog | Pray Times!
  https://praytimes.org/docs/changelog

## uae_method

The General Authority of Islamic Affairs, Endowments and Zakat (AWQAF) is the official authority responsible for publishing prayer times in the UAE [1][2]. Official timetables are maintained by this body and followed by all mosques in the country [1].

The UAE utilizes the Dubai method for calculations [1][2]:
* Fajr and Isha are set at a solar depression angle of 18.2 degrees [1][2].
* A 3-minute precautionary offset is added to Sunrise, Dhuhr, Asr, and Maghrib [1][2].
* Asr is calculated using the standard Shafi'i method, where the shadow length equals the object's length [1][2].

You can access official prayer information online at the AWQAF website [3].

Sources:
- Abu Dhabi Prayer Timetable: Monthly Schedule (2026)
  2026-10-09
  https://uaemercury.com/abu-dhabi-prayer-timetable/
- How Prayer Times Are Calculated in the UAE (2026)
  2026-10-09
  https://uaemercury.com/prayer-time-calculation-methods-uae/
- الهيئة العامة للشؤون الإسلامية والأوقاف والزكاة
  https://www.awqaf.gov.ae/en/Pages/PrayerTimes.aspx
- https://services.iacad.gov.ae/SmartPortal/fatwa/Timings/MonthPraytimes
  https://services.iacad.gov.ae/SmartPortal/fatwa/Timings/MonthPraytimes
- دلـــوك - مواقيت الصلاة | دائرة الشؤون الإسلامية والعمل الخيري
  https://iacad.gov.ae/ar/prayer-times

## awqaf_sermon

The UAE General Authority of Islamic Affairs and Endowments (Awqaf) publishes weekly Friday sermon scripts on its official website and mobile application [1][2]. These are provided in Arabic, English, and Urdu [1][2]. While external platforms like Islamic Network archive these sermons in PDF, audio (MP3), and document formats [3], there is no information in the provided sources regarding an official Awqaf API, RSS feed, or open data portal.

Regarding copyright or terms of use for content reuse, the provided sources do not specify these conditions.

Since January 2022, following the adoption of a new workweek, the official time for Friday midday sermons and prayers in the UAE was shifted to 1:15 p.m [1].

Sources:
- UNITED ARAB EMIRATES 2022 INTERNATIONAL RELIGIOUS FREEDOM REPORT
  https://www.state.gov/wp-content/uploads/2023/05/441219-UNITED-ARAB-EMIRATES-2022-INTERNATIONAL-RELIGIOUS-FREEDOM-REPORT.pdf
- United Arab Emirates - United States Department of State
  https://www.state.gov/reports/2020-report-on-international-religious-freedom/united-arab-emirates
- UAE Awqaf Friday Khutbas — Sermons by Islamic Network
  https://sermons.islamic.network/uae-awqaf/
- الهيئة العامة للشؤون الإسلامية والأوقاف والزكاة
  https://www.awqaf.gov.ae/en/FridaySermonArchive
- الهيئة العامة للشؤون الإسلامية والأوقاف والزكاة
  https://www.awqaf.gov.ae/en/Pages/PrayerTimes.aspx

## eid

In the UAE, Eid dates are determined by a moon-sighting committee formed by the UAE Council for Fatwa [1]. This committee meets after Maghrib prayer on the 29th day of the preceding month (Ramadan for Eid al-Fitr, or Dhul Hijjah for Eid al-Adha) to evaluate reports from specialized astronomical observatories and local observers [1][2][3].

The UAE does not use the Umm al-Qura calendar for determining these dates, as religious observance requires visual confirmation of the crescent moon [1][4]. While astronomical calculations support the process, the final decision rests with Islamic legal authorities [1][4]. Because these dates depend on lunar visibility, they are typically confirmed only on the evening of the 29th day of the current month [1][2][5].

Sources:
- Eid Al Fitr: How UAE Moon-sighting committee decides when festival starts | The National
  Salam Al Amir | 2026-02-16
  https://www.thenationalnews.com/news/uae/2026/02/16/uae-moon-sighting-eid-al-fitr/
- UAE Council for Fatwa confirms sighting of Dhul Hijjah crescent, Eid Al Adha to begin on 27 May | Emirates News Agency
  2026-05-17
  https://www.wam.ae/en/article/c09b3a1-uae-council-for-fatwa-confirms-sighting-dhul
- UAE Council for Fatwa to convene Ramadan Crescent Sighting Committee
  2026-02-17
  https://www.mediaoffice.abudhabi/en/government-affairs/uae-council-for-fatwa-to-convene-ramadan-crescent-sighting-committee/
- Eid Al Adha 2025: How UAE moon sighting works, what it means | Khaleej Times
  Nasreen Abdulla | 2025-05-27
  https://www.khaleejtimes.com/uae/eid-al-adha-dhul-hijjah-moon-sighting-2025-meaning-process
- Eid Al Fitr to be confirmed on Wednesday by Moon-sighting committee | The National
  Nick Webster | 2026-03-18
  https://www.thenationalnews.com/news/uae/2026/03/18/eid-al-fitr-to-be-confirmed-on-wednesday-by-moon-sighting-committee/

## thumbwheel

For the common 3-pin SMD micro thumbwheel reset switches used in mobile devices, the electrical configuration typically consists of a common pin and two directional pins (up/down). These components often incorporate an integrated push or center-press function [1].

Key specifications for these miniature SMD switches include:

Rated Voltage and Current: 50V and 0.5A [1].
Contact Resistance: Typically 30mΩ or less [1].
Operating Life: Rated for at least 100,000 cycles [1].
Mechanical Travel: Directional travel is generally -25° to 0° to 25°, with a push-button travel distance of approximately 0.85mm [1].
Actuating Force: Lever force is approximately 70±40gf, and push force is 200±100gf [1].

These SMD tripod-style switches are distinct from larger, panel-mount thumbwheel switches (such as those in the C&K 3 Series or 3P Series) [2][3]. Always consult the specific manufacturer datasheet for your exact part number, as pinning and dimensions can vary between manufacturers [2].

Sources:
- Black SMD 3 Pins Tripod Micro Mini Thumbwheel Toggle Reset Switch For MP3 MP4 Phone|50Pcs • MKTechnic
  https://mktechnic.com/product/tws-l003/
- 3 Series Thumbwheel Switches
  https://wmsc.lcsc.com/wmsc/upload/file/pdf/v2/lcsc/2304140030_C-K-311100001_C2803880.pdf
- C&K Components thumbwheel switches
  https://file.ansinor.com/product/datasheet/2066390/3p-series-datasheet.pdf
- ALPS ALPINE Multi-function Operation Devices - Switch Type Product Catalog
  https://manuals.plus/m/89c3a48071662b9ebd97274089e9d753ca093371b623d3e924d908dc911495f1
- Miniature Thumbwheel Switches
  shelley_haats
  https://media.digikey.com/pdf/Data%20Sheets/C&K/3mSeries.pdf

## friday_time

The General Authority of Islamic Affairs, Endowments and Zakat announced the change to a unified 12:45 pm Friday prayer time in December 2025 [1][2][3]. This change became effective on January 2, 2026, and applies to all emirates nationwide [4][5][3]. While the previous standardized time of 1:15 pm was established in January 2022 to align with the change to a Monday-Friday work week [1][6], the new 12:45 pm schedule creates a single, consistent time across the country to standardize worship and support community planning [4][3].

Sources:
- UAE to hold Friday prayers earlier from start of 2026 | The National
  Shireena Al Nowais | 2025-12-10
  https://www.thenationalnews.com/news/uae/2025/12/10/uae-friday-prayers-timing-change-2026/
- UAE Friday prayer time in Dubai, Sharjah, Abu Dhabi: Check out the timings
  Anupam Varma, Huda Ata | 2025-12-12
  https://gulfnews.com/uae/friday-prayer-time-in-dubai-and-other-emirates-1.500377542
- UAE to standardise Friday sermon and prayer timings from January 2026
  Sibt-e-Arif | 2025-12-09
  https://www.geo.tv/latest/638424-uae-to-standardise-friday-sermon-and-prayer-timings-from-january-2026
- Unified Friday Prayer Time Across UAE Mosques Begins Tomorrow at 12.45pm
  Khitam Al Amir | 2026-01-01
  https://gulfnews.com/uae/people/all-uae-mosques-shift-to-1245pm-friday-prayers-from-tomorrow-1.500395829
- UAE Mosques Adopt New 12.45 PM Timing for Friday Prayers
  Devadasan K P | 2026-01-02
  https://gulfnews.com/uae/uae-mosques-observed-friday-prayers-at-the-new-1245-pm-timing-1.500396565

## awqaf_archive

The Awqaf.gov.ae Friday Sermon Archive provides sermons in PDF format [1]. The provided search results do not specify the URL pattern for these files, nor do they detail the site's specific copyright or reproduction policy.

Sermons.islamic.network/uae-awqaf is a project operated by Mamluk as part of the Islamic Network, providing free, open-source access to UAE Awqaf khutbas dating back to 2015 [1][2]. It offers content in PDF, MP3, and DOCX formats [1][2]. The project provides a static JSON API to access these files [3]. Sermons are published with attribution to the original author/publisher [2].

Sources:
- UAE Awqaf Friday Khutbas — Sermons by Islamic Network
  https://sermons.islamic.network/uae-awqaf/
- About — Sermons by Islamic Network
  https://sermons.islamic.network/about.html
- Sermons API by Islamic Network
  https://sermons.islamic.network/api/
- October 2026 — UAE Awqaf Friday Khutbas
  2026-10-02
  https://sermons.islamic.network/uae-awqaf/2026/10/
- Welcome O Summer — Friday, 03 July 2026 | UAE Awqaf Friday Khutba
  Islamic Network | 2026-07-03
  https://sermons.islamic.network/uae-awqaf/2026/07/03-welcome-o-summer/

## codecs

The WM8960 is a stereo Class-D codec [1] in a 32-QFN package providing 1W per channel into 8Ω (5V supply) and 40mW into 16Ω headphones [1]. It supports I2S and includes integrated jack detection [1]. The Nuvoton NAU88C22 (QFN-20/32) delivers 1W into 8Ω and 40mW into 16Ω headphones with jack detection via GPIO pins [2][3]. The TI TLV320DAC3100 (32-VQFN) offers a mono Class-D driver (1.6W/8Ω or 2.5W/4Ω) and stereo headphone output (30mW/16Ω) with integrated jack detection [4]. The TLV320AIC3204 is a stereo codec (32-VQFN) lacking an integrated speaker amplifier [5]. The ES8311 is mono and requires an external amplifier [2][1][4][5].

Sources:
- WM8960
  https://media.digikey.com/pdf/Data%20Sheets/Cirrus%20Logic%20PDFs/WM8960.pdf
- DataSheet
  https://www.nuvoton.com/export/resource-files/en-us--DS_NAU88C22_DataSheet_EN_Rev2.2.pdf
- 24-bit Stereo Audio Codec with Speaker Driver
  George Hill
  https://www.nuvoton.com/resource-files/NAU8822DataSheetRev3.3.pdf
- TLV320DAC3100 Low-Power Stereo Audio DAC With	 Audio Processing 	 and Mono Class-D Speaker Amplifier  datasheet (Rev. C)
  Texas Instruments, Incorporated [SLAS671,C
]
  https://www.ti.com/lit/ds/symlink/tlv320dac3100.pdf
- TLV320AIC3204 Ultra Low Power Stereo Audio	 Codec datasheet (Rev. E)
  Texas Instruments, Incorporated [SLOS602,E
]
  https://www.ti.com/lit/ds/symlink/tlv320aic3204.pdf

## max98357

At 5V with 10% THD, the MAX98357A delivers 3.2W into 4 ohms and 1.8W into 8 ohms [1]. This filterless Class-D amplifier features a 2.5V to 5.5V supply range and accepts I2S and TDM input data [1]. It provides five selectable gain settings in I2S mode via the GAIN_SLOT pin, while TDM mode uses GAIN_SLOT and SD_MODE for channel selection [1]. The SD_MODE pin also controls shutdown and output channel routing [1]. Due to its bridge-tied load (BTL) output, it cannot be connected to grounded headphones [2][3]. Quiescent current is 2.4mA, and it includes robust thermal shutdown protection [1].

Sources:
- MAX98357A/MAX98357B - Tiny, Low-Cost, PCM Class D Amplifier with Class AB Performance
  https://www.analog.com/media/en/technical-documentation/data-sheets/MAX98357A-MAX98357B.pdf
- Adafruit Stereo I2S 3W Amplifier Breakout - Dual MAX98357A : Adafruit Industries, Unique & fun DIY electronics and kits
  Adafruit Industries
  https://www.adafruit.com/product/6513
- Adafruit MAX98357 I2S Class-D Amps - Stereo and Mono
  https://learn.adafruit.com/adafruit-max98357-i2s-class-d-mono-amp/pinouts.md
- MAX98357A 数据手册和产品信息 | ADI 公司
  https://www.analog.com/cn/products/max98357a.html
- MAX98357 Evaluation System (TQFN)-Evaluates: MAX98357A/MAX98357B (TQFN)
  https://www.analog.com/media/en/technical-documentation/data-sheets/MAX98357DEVTQFN-MAX98357EVSYSTQFN.pdf

## snapcast

CarlosDerSeher/snapclient is a production-ready Snapcast client for ESP32 [1]. It is licensed under GNU General Public License v3.0 [1].

Supported chips include the original ESP32 and ESP32-S2 [1]. While ESP32-S3 can be used, it is currently considered in beta and may experience higher latency or performance issues compared to the classic ESP32 [2][3]. Snapcast does not natively support the ESP32-C3 in this implementation.

PSRAM is not strictly required but is recommended for larger buffers [1][4]. Without PSRAM, you must limit your Snapserver buffer to approximately 700-750ms [1][4].

The client supports FLAC, Opus, and PCM audio [1]. Multi-room synchronization is typically accurate within 200-500µs [5]. Known limitations include potential drift issues requiring modern filtering (like Kalman) to stabilize, and occasional high-latency or performance degradation on S3 hardware [5][2][6].

Sources:
- CarlosDerSeher/snapclient
  https://github.com/CarlosDerSeher/snapclient
- Perfectly synced multi-room audio with Snapcast – Sonocotta
  https://sonocotta.com/snapcast-multiroom-audio/
- sonocotta/esparagus-media-center
  https://github.com/sonocotta/esparagus-media-center/
- Add basic snapclient component
  https://github.com/esphome/esphome/pull/8350
- Sync is sometimes drifting a few milli seconds
  https://github.com/CarlosDerSeher/snapclient/issues/148

## ota_security

Application rollback is enabled via CONFIG_BOOTLOADER_APP_ROLLBACK_ENABLE. Once active, new updates stay in the ESP_OTA_IMG_PENDING_VERIFY state until you call esp_ota_mark_app_valid_cancel_rollback() to confirm the app or esp_ota_mark_app_invalid_rollback_and_reboot() to trigger a revert. Anti-rollback requires CONFIG_BOOTLOADER_APP_ANTI_ROLLBACK and ensures only images with equal or higher security versions can boot.

Signed OTA updates without hardware Secure Boot are supported using CONFIG_SECURE_SIGNED_APPS_NO_SECURE_BOOT and CONFIG_SECURE_SIGNED_ON_UPDATE_NO_SECURE_BOOT. This uses the same RSA-PSS or ECDSA schemes as Secure Boot V2 but relies on the running app to verify the new update rather than hardware-enforced bootloader checks. Flash encryption should always be configured in Release mode for production to prevent UART-based decryption.

Arduino-ESP32 3.x relies on the underlying ESP-IDF SDK. While these security features are available in the IDF, they require custom partition tables and potential modifications to the prebuilt bootloader if the default configuration does not align with your specific security requirements. You may need to rebuild the bootloader from source within an ESP-IDF environment to enable specific Kconfig flags that the prebuilt binary lacks.

Sources:
- Over The Air Updates (OTA) - ESP32-C3 -  — ESP-IDF Programming Guide v6.1.1 documentation
  https://docs.espressif.com/projects/esp-idf/en/stable/esp32c3/api-reference/system/ota.html
- Configuration Options Reference - ESP32-C3 -  — ESP-IDF Programming Guide v6.1.1 documentation
  https://docs.espressif.com/projects/esp-idf/en/stable/esp32c3/api-reference/kconfig-reference.html
- ESP HTTPS OTA - ESP32 -  — ESP-IDF Programming Guide v6.1.1 documentation
  https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/system/esp_https_ota.html
- Over The Air Updates (OTA) - ESP32-S3 -  — ESP-IDF Programming Guide v6.1.1 documentation
  https://docs.espressif.com/projects/esp-idf/en/stable/esp32s3/api-reference/system/ota.html
- Secure Boot v2 - ESP32 -  — ESP-IDF Programming Guide v6.1.1 documentation
  https://docs.espressif.com/projects/esp-idf/en/stable/esp32/security/secure-boot-v2.html

## w5500

The ESP32-C3 does not have an internal Ethernet MAC and does not support RMII [1]. Consequently, it can only use Ethernet via external SPI-Ethernet modules [1].

The W5500 driver is officially supported via the esp-eth-drivers repository, which is accessed through the ESP Component Registry [2][3]. It is no longer included directly in the ESP-IDF source tree [2]. There is no specific throughput cap documented for the W5500 on ESP32-C3, as performance depends on your SPI bus speed and configuration [3].

Regarding internal EMAC support, the original ESP32 and the ESP32-P4 include an integrated Ethernet MAC [4][5].

Sources:
- Miscellaneous System APIs - ESP32-C3 -  — ESP-IDF Programming Guide v6.1.1 documentation
  https://docs.espressif.com/projects/esp-idf/en/stable/esp32c3/api-reference/system/misc_system_api.html
- Networking - ESP32-C3 -  — ESP-IDF Programming Guide v6.1 documentation
  https://docs.espressif.com/projects/esp-idf/en/stable/esp32c3/migration-guides/release-6.x/6.0/networking.html
- w5500/README.md
  https://github.com/espressif/esp-eth-drivers/blob/master/w5500/README.md
- Ethernet - ESP32 -  — ESP-IDF Programming Guide v6.1.1 documentation
  https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/network/esp_eth.html
- components/esp_eth/Kconfig
  https://github.com/espressif/esp-idf/blob/master/components/esp_eth/Kconfig

## c3_audio

MP3 decoding and I2S playback on the ESP32-C3 is feasible, though it requires careful resource management due to the lack of PSRAM and the single-core architecture [1][2]. While the ESP32-C3 supports I2S [3], software-based MP3 decoding is CPU-intensive; projects have successfully achieved playback by optimizing buffer sizes, such as setting the DMA buffer length to 128 to prevent stuttering [1]. Because the ESP32-C3 lacks PSRAM, memory is limited, requiring lean application design if running Wi-Fi, TLS, and audio concurrently [4][2]. Developers must ensure their chosen decoder library is RISC-V compatible [1].

Sources:
- ESP32-C3 support
  https://github.com/earlephilhower/ESP8266Audio/issues/442
- Espressif Audio Development Framework Guide
  Espressif Systems
  https://documentation.espressif.com/esp-adf/en/latest/esp-adf-en-master.pdf
- ESP-IDF User Guide for ESP32-C3, SDK latest | Espressif Documentation
  https://documentation.espressif.com/projects/esp-idf/en/latest/esp32c3/api-reference/peripherals/i2s.html?title=ESP-IDF+User+Guide+for+ESP32-C3%2C+SDK+latest
- Design Considerations -  -  — Espressif Audio Development Framework Guide release-v2.x documentation
  https://docs.espressif.com/projects/esp-adf/en/release-v2.x/design-guide/design-considerations.html
- ESP-ADF Guide | Espressif Documentation
  https://documentation.espressif.com/projects/esp-adf/en/latest/api-reference/codecs/mp3_decoder.html?title=ESP-ADF+Guide

## c3_current

The ESP32-C3 series datasheet specifies a peak current consumption of 335 mA for 802.11b, 1 Mbps transmission at 21 dBm [1]. For Wi-Fi RX, the current consumption is 84 mA for 802.11b/g/n (HT20) and 87 mA for 802.11n (HT40) [1].

The ESP32-C3 does not have a pulse counter (PCNT) peripheral [2].

Regarding I2S, the ESP32-C3 does support Master Clock (MCLK) output [3][4]. The I2S_MCLK_out signal can be mapped to GPIO pins via the GPIO matrix to provide a clock source for external slaves [3].

Sources:
- ESP32-C3 Series
  https://documentation.espressif.com/esp32-c3_datasheet_en.pdf
- Chip Series Comparison - ESP32 -  — ESP-IDF Programming Guide v5.0 documentation
  https://docs.espressif.com/projects/esp-idf/en/v5.0/esp32/hw-reference/chip-series-comparison.html
- ESP32-C3
  https://documentation.espressif.com/esp32-c3_technical_reference_manual_en.pdf
- ESP32-C3
  https://m5stack.oss-cn-shenzhen.aliyuncs.com/resource/docs/datasheet/core/esp32-c3_datasheet_cn.pdf
- ESP32-C3-WROOM-02U
  https://documentation.espressif.com/esp32-c3-wroom-02_datasheet_en.pdf

## codec_status

The TI TLV320DAC3100 is currently active [1][2]. The Cirrus Logic WM8960 is an established component, though users should consult direct manufacturer channels for specific lifecycle status as it has been in production since 2006 [3].

For the TLV320DAC3100, the class-D speaker supply voltage (SPKVDD) range is 2.7 V to 5.5 V [1][2]. It provides 2.5 W of output power into a 4 ohm load at 5.5 V [2]. The device supports I2S without an MCLK signal by using an on-chip PLL to derive the system clock from the BCLK input [2][4]. It also includes integrated hardware support for headphone and headset detection [1][2].

Sources:
- TLV320DAC3100 data sheet, product information and support | TI.com
  https://www.ti.com/product/TLV320DAC3100
- TLV320DAC3100 Low-Power Stereo Audio DAC With	 Audio Processing 	 and Mono Class-D Speaker Amplifier  datasheet (Rev. C)
  Texas Instruments, Incorporated [SLAS671,C
]
  https://www.ti.com/lit/ds/symlink/tlv320dac3100.pdf
- WM8960
  https://media.digikey.com/pdf/Data%20Sheets/Cirrus%20Logic%20PDFs/WM8960.pdf
- Adafruit TLV320DAC3100 - I2S DAC with Headphone and Speaker Out : Adafruit Industries, Unique & fun DIY electronics and kits
  Adafruit Industries
  https://www.adafruit.com/product/6309
- WM8963 | Cirrus Logic
  https://www.cirrus.com/products/wm8963

## github_rate

The primary rate limit for unauthenticated REST API requests is 60 requests per hour [1]. This limit is enforced based on the originating IP address [1][2].

When you request a release asset, the GitHub API typically returns a 302 redirect [3]. This redirect points to a URL hosted on objects.githubusercontent.com or release-assets.githubusercontent.com [3][4]. Because these redirected URLs contain embedded security tokens, you should not forward your original API Authorization headers to the new host; doing so may cause the request to fail with a 403 error [4]. Always follow HTTP redirects as required [5].

Sources:
- Rate limits for the REST API
  https://docs.github.com/en/rest/using-the-rest-api/rate-limits-for-the-rest-api
- REST API endpoints for rate limits
  https://docs.github.com/en/rest/rate-limit/rate-limit
- REST API endpoints for release assets
  https://docs.github.com/en/rest/releases/assets
- Private Artifact Bundle downloads sometimes fail with 403 error
  https://github.com/swiftlang/swift-package-manager/issues/8946
- Best practices for using the REST API
  https://docs.github.com/en/rest/using-the-rest-api/best-practices-for-using-the-rest-api

## direct fetches (2026-12-04)

- https://sermons.islamic.network/api/uae-awqaf/2026/11/friday.json -> HTTP 200; entries list mp3/pdf/docx editions (ar/en/ur); no size or sha256 fields.

- https://sermons.islamic.network/api/ -> 'The copyright for all khutbas and contents remains with the source.'

- https://www.awqaf.gov.ae/en/FridaySermonArchive -> HTTP 200, 2414-byte JavaScript shell; no file links in static HTML (formats not verifiable without a browser).

- radcheb/Adhan (C port): fork=True, last push 2019-05-31T16:23:09Z, MIT.

- a-saab/PrayerTimes: last push 2026-02-22T17:39:59Z, MIT (LICENSE fetched).

- batoulapps/Adhan LICENSE fetched: MIT, (c) 2016 Batoul Apps.

<p align="center">
  <img src="assets/images/esp-prayer-system-v2.png" width="100%" alt="ESP Prayer System V2 Smart Basic — a Fajr countdown against a night skyline in Abu Dhabi">
</p>

# ESP Prayer System · V2 Smart Basic

**V2.1 web preview** · Arabic & English · Offline · ESP32-C3 hardware in development

[معاينة الويب / Web preview](web/index.html) · [خطة العتاد / Hardware plan](../project/02_V2_Smart_Basic/V2_SMART_BASIC_ARCHITECTURE_AND_PLAN.md) · [المشروع الرئيسي / Project home](../README.md)

## تجربة الواجهة

اعرض مواقيت الصلاة في أبوظبي أو العين، وتابع العدّاد حتى الأذان ثم الإقامة. تعمل المعاينة محليًا، من دون إنترنت أو لوحة إلكترونية.

1. نزّل [ملف الواجهة](web/index.html) وافتحه في المتصفح. إذا ظهر الكود في GitHub، اختر **Download raw file** أولًا.
2. اختر المدينة ونظام الساعة من **الرئيسية**. استخدم زر **EN** لتغيير اللغة وأيقونة القمر لتبديل المظهر.
3. من **المواقيت** اختر التاريخ واضبط الدقائق، ثم اضغط **حفظ التعديل**. الإعدادات مستقلة لكل مدينة، وتُطبّق على جميع أيامها. ضع صفرًا لإيقاف عدّاد الإقامة لصلاة محددة.
4. من **الصوت** جرّب النغمة أو شغّل ملفًا محليًا. لا ترفع الواجهة ملفاتك إلى خادم.

> **حدود المعاينة:** لا تتصل باللوحة ولا تشغّل الأذان تلقائيًا. تُحفظ التفضيلات في المتصفح فقط عند توفر التخزين المحلي. المواقيت والتاريخ الهجري تقديريان وليسا مرجعًا رسميًا.

## What works in V2.1

Download the [standalone web page](web/index.html) and open it in a browser. No server, board or build step is required. GitHub displays the source rather than running the app.

| View | Try it |
| --- | --- |
| **Home** | Select Abu Dhabi or Al Ain. The countdown switches from prayer to Iqama when a delay is set. |
| **Times** | Browse dates, adjust prayer times and set Iqama delays per city. The editor checks for overlapping events. |
| **Audio** | Test browser volume, mute and local playback. No audio file is uploaded. |
| **Settings** | Change the clock format or reset local preferences. Device connections are placeholders. |

### Time sources

The preview uses UAE local time (UTC+4). For 2026 it uses the rounded [adhan-cpp evaluation data](../project/evaluation/prayer_engine_eval/adhancpp_output_2026.csv). Other supported dates from 2000 through 2099 use a local solar calculation. Times and the Hijri date are estimates, not an official Awqaf timetable.

### Hardware roadmap

The proposed audio path uses an **ESP32-C3**, a **microSD** card for local files and a **MAX98357A** I²S amplifier. Automatic Athan and Iqama playback, device Wi-Fi setup, MQTT / Home Assistant and OTA updates require firmware integration. The browser preview does not control hardware.

- [Architecture, proposed GPIO map and parts list](../project/02_V2_Smart_Basic/V2_SMART_BASIC_ARCHITECTURE_AND_PLAN.md)
- [Development-kit experiments](../project/evaluation/P3_devkit_test_firmware/README.md) — evaluation only; the test wiring differs from the proposed product.
- [Prayer-time validation report](../project/07_Prayer_Times_Validation/P2_PRAYER_VALIDATION_REPORT.md)

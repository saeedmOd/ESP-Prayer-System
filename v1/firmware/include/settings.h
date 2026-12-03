#ifndef SETTINGS_H
#define SETTINGS_H

#include <Arduino.h>


// =================================
// Default Values
// =================================

#define DEVICE_NAME_DEFAULT "ESP-Prayer-System"

#define DEFAULT_CITY "Al Ain"
#define DEFAULT_COUNTRY "UAE"

#define DEFAULT_LATITUDE 24.2075f
#define DEFAULT_LONGITUDE 55.7447f
#define DEFAULT_TIMEZONE 4

#define DEFAULT_VOLUME 1
#define DEFAULT_TIME_FORMAT "24H"

#define DEFAULT_ALARM_TONE_TYPE 0

#define ALARM_TONE_MIN 0
#define ALARM_TONE_MAX 7

#define ALARM_TONE_CLASSIC     0
#define ALARM_TONE_HIGH        1
#define ALARM_TONE_WARNING     2
#define ALARM_TONE_MELODY      3
#define ALARM_TONE_GENTLE      4
#define ALARM_TONE_ALARM_CLK   5
#define ALARM_TONE_URGENT      6
#define ALARM_TONE_CHIME       7

#define DEFAULT_CUSTOM_ALERT_DAYS 127

#define OTA_HOSTNAME "ESP-Prayer-System"

#define MQTT_SERVER ""   // empty = MQTT not configured
#define MQTT_PORT 1883
#define MQTT_TOPIC "ESP-Prayer-System"

#define DEFAULT_PRAYER_SOURCE "local"
#define DEFAULT_CALCULATION_METHOD "UmmAlQura"
#define DEFAULT_ASR_METHOD "Shafii"
#define DEFAULT_HIGH_LATITUDE_RULE "AngleBased"

// =================================
// Prayer Offsets
// =================================

#define DEFAULT_FAJR_OFFSET 0
#define DEFAULT_DHUHR_OFFSET 0
#define DEFAULT_ASR_OFFSET 0
#define DEFAULT_MAGHRIB_OFFSET 0
#define DEFAULT_ISHA_OFFSET 0

// =================================
// Display
// =================================

#define DEFAULT_BRIGHTNESS 100
#define DEFAULT_SHOW_DATE true
#define DEFAULT_SHOW_TEMPERATURE true




// =================================
// Audio Limits
// =================================

#define AUDIO_VOLUME_MIN 0
#define AUDIO_VOLUME_MAX 30

#define AUDIO_FOLDER_MIN 1
#define AUDIO_FOLDER_MAX 99

#define AUDIO_FILE_MIN 1
#define AUDIO_FILE_MAX 255

#define IQAMA_DELAY_MIN 0
#define IQAMA_DELAY_MAX 60



// =================================
// System Settings Structure
// =================================

#define SET_STR_DEVICE_NAME   33
#define SET_STR_WIFI_SSID     33
#define SET_STR_WIFI_PASS     65
#define SET_STR_MQTT_SERVER   33
#define SET_STR_MQTT_USER     33
#define SET_STR_MQTT_PASS     33
#define SET_STR_MQTT_TOPIC    65
#define SET_STR_OTA_HOST      33
#define SET_STR_OTA_PASS      33
#define SET_STR_CITY          33
#define SET_STR_COUNTRY       17
#define SET_STR_PRAYER_SRC    9
#define SET_STR_CALC_METHOD   17
#define SET_STR_ASR_METHOD    9
#define SET_STR_HI_LAT_RULE   17
#define SET_STR_TIME_FMT      5
#define SET_STR_QURAN_SEL     33

struct SystemSettings
{

    // =========================
    // Device
    // =========================

    char deviceName[SET_STR_DEVICE_NAME];



    // =========================
    // WiFi
    // =========================

    bool wifiEnable;

    char wifiSSID[SET_STR_WIFI_SSID];

    char wifiPassword[SET_STR_WIFI_PASS];

    bool wifiAutoReconnect;



    // =========================
    // MQTT
    // =========================

    bool mqttEnable;

    char mqttServer[SET_STR_MQTT_SERVER];

    int mqttPort;

    char mqttUser[SET_STR_MQTT_USER];

    char mqttPassword[SET_STR_MQTT_PASS];

    char mqttTopic[SET_STR_MQTT_TOPIC];



    // =========================
    // OTA
    // =========================

    bool otaEnable;

    char otaHostname[SET_STR_OTA_HOST];

    char otaPassword[SET_STR_OTA_PASS];



    // =========================
    // Location
    // =========================

    char city[SET_STR_CITY];

    char country[SET_STR_COUNTRY];

    float latitude;

    float longitude;

    int timezone;



    // =========================
    // Prayer
    // =========================

    char prayerSource[SET_STR_PRAYER_SRC];

    char calculationMethod[SET_STR_CALC_METHOD];

    char asrMethod[SET_STR_ASR_METHOD];

    char highLatitudeRule[SET_STR_HI_LAT_RULE];

    char timeFormat[SET_STR_TIME_FMT];


    int fajrOffset;

    int dhuhrOffset;

    int asrOffset;

    int maghribOffset;

    int ishaOffset;



// =========================
// Audio
// =========================

bool audioEnable;

bool azanEnable;

int volume;

bool lowVolumeEnable;

int lowVolumeLevel;

uint8_t alarmToneType;


// =========================
// Custom Alert
// =========================

bool customAlertEnable;

int customAlertSource;  // 0=Buzzer, 1=File

int customAlertHour;

int customAlertMinute;

int customAlertDays;    // bitmask: bit0=Sun ... bit6=Sat

int customAlertRepeat;  // 0=off, 1-4

int customAlertInterval; // minutes between repeats (1-60)

int customAlertFile;    // DFPlayer file (1-11)

int customAlertVolume;  // DFPlayer volume (0-30)


// =========================
// Azan
// =========================

int azanDevice;   // 0=DFPlayer, 1=Buzzer

int azanBuzzerTone; // ALARM_TONE_*

int azanFolder;

int azanFile;


// =========================
// Iqama
// =========================

bool iqamaEnable;

int iqamaDevice;  // 0=DFPlayer, 1=Buzzer

int iqamaBuzzerTone; // ALARM_TONE_*

int iqamaFolder;

int iqamaFile;

int iqamaDelayMinutes;

int iqamaVolume;

bool iqamaPrayerEnable[6];

int iqamaPrayerDelay[6];


// =========================
// Quran
// =========================

bool quranEnable;

int quranHour;

int quranMinute;

int quranVolume;

char quranSelected[SET_STR_QURAN_SEL];

int quranFolder;

int quranFile;


// Structured scheduled Quran items
struct QuranItemSettings
{
    bool enable;
    int hour;
    int minute;
    int volume;
    int folder;
    int file;
};

QuranItemSettings quranBaqarah;
QuranItemSettings quranBaqarahLast;
QuranItemSettings quranAyatKursi;
QuranItemSettings quranMaryam;


// =========================
// Morning Adhkar
// =========================

bool morningAdhkarEnable;

int morningAdhkarFolder;

int morningAdhkarFile;

int morningAdhkarHour;

int morningAdhkarMinute;

int morningAdhkarVolume;

bool morningAdhkarPlayFolder;


// =========================
// Evening Adhkar
// =========================

bool eveningAdhkarEnable;

int eveningAdhkarFolder;

int eveningAdhkarFile;

int eveningAdhkarHour;

int eveningAdhkarMinute;

int eveningAdhkarVolume;

bool eveningAdhkarPlayFolder;


// =========================
// Kahf
// =========================

bool kahfEnable;

int kahfFolder;

int kahfFile;

int kahfHour;

int kahfMinute;

int kahfVolume;

bool kahfPlayFolder;


// =========================
// Short Surah
// =========================

int shortSurahFolder;


// =========================
// Dua
// =========================

int duaFolder;


// =========================
// Eid Takbeerat
// =========================

bool eidTakbeeratEnable;

int eidTakbeeratVolume;


// =========================
// Ruqyah
// =========================

int ruqyahFolder;

int ruqyahFile;

int ruqyahVolume;


// =========================
// Dhikr Repeat
// =========================

bool dhikrRepeatEnable;

int dhikrRepeatInterval; // 1-60 minutes

int dhikrRepeatVolume;


    // =========================
    // Display
    // =========================

    bool displayEnable;

    int brightness;

    bool showDate;

    bool showTemperature;

    int eventDisplayDuration;  // seconds, how long event status shows on LCD

};



// =================================
// Global Object
// =================================

extern SystemSettings settings;



// =================================
// Initialization
// =================================

void settings_init();

void settings_load();

void settings_save();

void settings_reset();



// =================================
// Getters
// =================================


const char* get_device_name();


const char* get_time_format();


int get_volume();


bool wifi_is_enabled();


bool mqtt_is_enabled();


bool audio_is_enabled();



const char* get_city();


const char* get_country();


float get_latitude();


float get_longitude();


int get_timezone();



const char* get_calculation_method();


const char* get_asr_method();


// =================================
// Runtime Update
// =================================


void settings_apply();

#endif

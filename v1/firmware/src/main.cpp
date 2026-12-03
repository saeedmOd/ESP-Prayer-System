#include <Arduino.h>
#include <ESP8266WiFi.h>

#include "version.h"
#include "storage.h"
#include "settings.h"

#include "wifi_manager.h"
#include "time_manager.h"
#include "ota_manager.h"

#include "mqtt_manager.h"
#include "command_handler.h"

#include "web_server.h"

#include "dfplayer.h"
#include "display.h"
#include "prayer.h"
#include "hardware.h"
#include "rotary_menu.h"
#include "api_client.h"
#include "event_log.h"
#include "boot_guard.h"


// =================================
// Service State
// =================================
//
// Local services (display, audio, prayer scheduling) never depend on
// Wi-Fi or NTP. They start once at boot and run from whatever valid
// time source exists (RTC or NTP). Network services (OTA, MQTT) start
// when Wi-Fi connects.

static bool networkServicesInitialized = false;


// =================================
// Initialize Local Services
// =================================

static void initialize_local_services()
{
    Serial.println();
    Serial.println("==============================");
    Serial.println(" Initializing Local Services");
    Serial.println("==============================");

    Serial.println("[INIT] Display");
    display_init();

    Serial.println("[INIT] DFPlayer");
    dfplayer_init();

    // Prayer times are calculated as soon as a valid time is
    // available; prayer_loop() recalculates on the first valid
    // time and on every day change.
    Serial.println("[INIT] Prayer");
    prayer_init();

    Serial.printf("[HEAP] After local init: %d\n", ESP.getFreeHeap());
}


// =================================
// Initialize Network Services
// =================================

static void initialize_network_services()
{
    if (networkServicesInitialized)
    {
        return;
    }

    if (!wifi_connected())
    {
        return;
    }

    Serial.println();
    Serial.println("==============================");
    Serial.println(" Initializing Network Services");
    Serial.println("==============================");

    Serial.println("[INIT] OTA");
    OTA.begin();

    if (!boot_guard_safe_mode())
    {
        Serial.println("[INIT] MQTT");
        mqtt_init();
    }

    networkServicesInitialized = true;

    log_event("SYS", "network_up", "system", "ok");

    Serial.printf("[HEAP] After network init: %d\n", ESP.getFreeHeap());
}


// =================================
// Setup
// =================================

void setup()
{
    // ---------------------------------
    // Serial
    // ---------------------------------

    Serial.begin(115200);
    delay(100);

    Serial.println();
    Serial.println();

    Serial.println("==============================");
    Serial.println(" ESP Prayer System");
    Serial.println(" Starting...");
    Serial.println("==============================");


    // ---------------------------------
    // System Information
    // ---------------------------------

    print_version();


    // ---------------------------------
    // Boot-loop detection (OTA recovery)
    // ---------------------------------

    boot_guard_begin();


    // ---------------------------------
    // Storage
    // ---------------------------------

    Serial.println();
    Serial.println("[INIT] Storage");

    storage_init();


    // ---------------------------------
    // Event Log
    // ---------------------------------

    Serial.println("[INIT] Event Log");

    event_log_init();


    // ---------------------------------
    // Settings
    // ---------------------------------

    Serial.println("[INIT] Settings");

    settings_init();

    Serial.printf("[HEAP] After settings_init: %d\n", ESP.getFreeHeap());


    // ---------------------------------
    // Time (non-blocking; RTC/NTP)
    // ---------------------------------

    Serial.println("[INIT] Time");

    time_init();


    // ---------------------------------
    // Hardware (Rotary / Stop / Buzzer)
    // ---------------------------------

    Serial.println("[INIT] Hardware");

    hardware_init();


    // ---------------------------------
    // Local Services (independent of Wi-Fi)
    // Skipped in SAFE MODE after repeated crashes.
    // ---------------------------------

    if (!boot_guard_safe_mode())
    {
        initialize_local_services();
    }


    // ---------------------------------
    // WiFi
    // ---------------------------------

    Serial.println("[INIT] WiFi");

    wifi_init();

    Serial.print("WiFi connected: ");
    Serial.println(
        wifi_connected()
            ? "YES"
            : "NO"
    );

    Serial.print("AP mode: ");
    Serial.println(
        wifi_is_ap_mode()
            ? "YES"
            : "NO"
    );


    // ---------------------------------
    // Web Server
    // ---------------------------------

    if (!boot_guard_safe_mode())
    {
        Serial.println("[INIT] Web Server");

        web_server_init();
    }


    // ---------------------------------
    // Try Network Services
    // ---------------------------------

    initialize_network_services();


    // ---------------------------------
    // Command Handler
    // ---------------------------------

    Serial.println("[INIT] Command Handler");

    command_init();


    // Play WiFi connected tone after hardware init
    // (startup tone plays first from hardware_init)
    if (wifi_connected())
    {
        buzzer_wifi_connected_tone();
    }


    Serial.println("[INIT] Rotary Menu");

    rotary_menu_init();


    // ---------------------------------
    // System Ready
    // ---------------------------------

    Serial.println();
    Serial.println("==============================");
    Serial.println(" System Ready");
    Serial.println("==============================");


    if (wifi_connected())
    {
        Serial.print("IP Address: ");
        Serial.println(
            WiFi.localIP()
        );

        if (networkServicesInitialized)
        {
            Serial.println("Network Services: READY");
        }
        else
        {
            Serial.println(
                "Network Services: WAITING"
            );
        }
    }
    else
    {
        Serial.println(
            "Network services waiting for WiFi."
        );
    }


    Serial.println("==============================");
    Serial.println();
}


// =================================
// Main Loop
// =================================

void loop()
{
    // ---------------------------------
    // Boot guard (clears crash counter after stable uptime)
    // ---------------------------------

    boot_guard_loop();


    // ---------------------------------
    // SAFE MODE: Wi-Fi + OTA only, so a fixed image can be installed
    // ---------------------------------

    if (boot_guard_safe_mode())
    {
        wifi_loop();

        if (wifi_connected())
        {
            initialize_network_services();
        }

        if (networkServicesInitialized)
        {
            OTA.handle();
        }

        return;
    }

    // ---------------------------------
    // Hardware (Rotary / Stop / Buzzer)
    // ---------------------------------

    hardware_loop();


    // ---------------------------------
    // WiFi
    // ---------------------------------

    wifi_loop();


    // ---------------------------------
    // Time (RTC / NTP bookkeeping, never blocks)
    // ---------------------------------

    time_update();


    // ---------------------------------
    // Network Services (only when Wi-Fi is up)
    // ---------------------------------

    if (wifi_connected())
    {
        initialize_network_services();
    }

    if (networkServicesInitialized)
    {
        OTA.handle();

        mqtt_loop();
    }


    // ---------------------------------
    // Prayer scheduling (independent of Wi-Fi/NTP;
    // prayer_loop() returns early while no valid time exists)
    // ---------------------------------

    prayer_loop();


    // ---------------------------------
    // Display + Rotary Menu
    // ---------------------------------

    rotary_menu_loop();


    // ---------------------------------
    // DFPlayer non-blocking playback
    // ---------------------------------

    dfplayer_loop();


    // ---------------------------------
    // Web Server
    // ---------------------------------

    web_server_loop();


    // ---------------------------------
    // API Diagnostic Test (non-blocking)
    // ---------------------------------

    api_process_test();


    // ---------------------------------
    // Event Log (batch save to LittleFS)
    // ---------------------------------

    event_log_loop();
}

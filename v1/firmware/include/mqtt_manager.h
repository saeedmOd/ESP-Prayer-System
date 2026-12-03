#ifndef MQTT_MANAGER_H
#define MQTT_MANAGER_H

#include <Arduino.h>

// =================================================
// MQTT client
// =================================================
//
// Broker, port, credentials and topic prefix come from the stored
// settings (mqtt.*). Topics, with <base> = mqtt.topic_prefix:
//
//   <base>/status   retained  "online" / "offline" (LWT)
//   <base>/state    retained  JSON snapshot, every 30 s and on change
//   <base>/event    -         JSON events (audio, system)
//   <base>/cmd      subscribe "stop", "test_azan", "volume <0-30>",
//                             "status", "restart"
//
// Home Assistant MQTT discovery configs are published (retained) on
// every connection under homeassistant/<component>/<node>/<object>/config.

void mqtt_init();

// Call every loop. Reconnects with exponential back-off (5 s .. 120 s).
void mqtt_loop();

bool mqtt_connected();

// Publish on <base>/<subtopic> (only when connected).
void mqtt_publish(
    const char* subtopic,
    const char* payload
);

// Queue an event for <base>/event. Safe to call from any non-ISR code
// path (including web handlers); publishing happens in mqtt_loop().
void mqtt_queue_event(
    const char* category,
    const char* action,
    const char* result
);

#endif

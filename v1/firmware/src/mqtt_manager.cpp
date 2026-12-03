#include "mqtt_manager.h"

#include <Arduino.h>
#include <PubSubClient.h>
#include <ESP8266WiFi.h>
#include <ArduinoJson.h>

#include "settings.h"
#include "command_handler.h"
#include "event_log.h"
#include "prayer.h"
#include "time_manager.h"
#include "dfplayer.h"
#include "version.h"


// =================================
// Configuration
// =================================

static const uint32_t MQTT_BACKOFF_MIN_MS = 5000;
static const uint32_t MQTT_BACKOFF_MAX_MS = 120000;
static const uint32_t MQTT_STATE_INTERVAL_MS = 30000;
static const uint16_t MQTT_BUFFER_SIZE = 768;
static const uint16_t MQTT_TCP_TIMEOUT_MS = 2000;
static const uint8_t MQTT_EVENT_QUEUE_LEN = 6;


// =================================
// State
// =================================

static WiFiClient mqttNet;
static PubSubClient mqtt(mqttNet);

static bool mqttStarted = false;
static uint32_t lastAttemptMs = 0;
static uint32_t backoffMs = MQTT_BACKOFF_MIN_MS;
static uint32_t lastStateMs = 0;
static uint32_t configSignature = 0;

static char baseTopic[SET_STR_MQTT_TOPIC] = "";
static char nodeId[24] = "";
static char topicStatus[SET_STR_MQTT_TOPIC + 8];
static char topicCmd[SET_STR_MQTT_TOPIC + 8];

struct PendingEvent
{
    char category[12];
    char action[28];
    char result[12];
};

static PendingEvent eventQueue[MQTT_EVENT_QUEUE_LEN];
static uint8_t eventHead = 0;
static uint8_t eventCount = 0;


// =================================
// Helpers
// =================================

static uint32_t fnv1a(uint32_t h, const char* s)
{
    while (*s)
    {
        h ^= static_cast<uint8_t>(*s++);
        h *= 16777619u;
    }
    return h;
}

static uint32_t current_config_signature()
{
    uint32_t h = 2166136261u;
    h = fnv1a(h, settings.mqttEnable ? "1" : "0");
    h = fnv1a(h, settings.mqttServer);
    h ^= static_cast<uint32_t>(settings.mqttPort);
    h = fnv1a(h, settings.mqttUser);
    h = fnv1a(h, settings.mqttPassword);
    h = fnv1a(h, settings.mqttTopic);
    return h;
}

static bool mqtt_configured()
{
    return settings.mqttEnable &&
           settings.mqttServer[0] != '\0' &&
           settings.mqttPort > 0 &&
           settings.mqttPort <= 65535;
}

static void build_topics()
{
    strlcpy(baseTopic, settings.mqttTopic[0] ? settings.mqttTopic : "esp/prayer", sizeof(baseTopic));

    // Strip a trailing '/'
    size_t n = strlen(baseTopic);
    if (n > 1 && baseTopic[n - 1] == '/')
    {
        baseTopic[n - 1] = '\0';
    }

    snprintf_P(topicStatus, sizeof(topicStatus), PSTR("%s/status"), baseTopic);
    snprintf_P(topicCmd, sizeof(topicCmd), PSTR("%s/cmd"), baseTopic);
    snprintf_P(nodeId, sizeof(nodeId), PSTR("espprayer_%06x"), ESP.getChipId());
}


// =================================
// Command Callback
// =================================

static void mqtt_callback(char* topic, byte* payload, unsigned int length)
{
    if (strcmp(topic, topicCmd) != 0)
    {
        return;
    }

    char message[64];
    const unsigned int n = length < sizeof(message) - 1 ? length : sizeof(message) - 1;
    memcpy(message, payload, n);
    message[n] = '\0';

    log_event("MQTT", "mqtt_command", "user", "ok", message);

    command_mqtt(String(topic), String(message));

    // Reflect changes (e.g. volume) without waiting for the interval
    lastStateMs = 0;
}


// =================================
// Home Assistant Discovery
// =================================

static void publish_discovery_entity(
    const char* component,
    const char* object,
    const char* name,
    const char* extra)  // additional JSON members, starting with ','
{
    char topic[96];
    snprintf_P(topic, sizeof(topic), PSTR("homeassistant/%s/%s/%s/config"), component, nodeId, object);

    char payload[MQTT_BUFFER_SIZE - 128];
    snprintf_P(payload, sizeof(payload), PSTR("{\"name\":\"%s\",\"unique_id\":\"%s_%s\","
        "\"availability_topic\":\"%s\","
        "\"device\":{\"identifiers\":[\"%s\"],\"name\":\"%s\","
        "\"model\":\"ESP Prayer System V1\",\"sw_version\":\"%s\"}%s}"),
        name, nodeId, object,
        topicStatus,
        nodeId, settings.deviceName[0] ? settings.deviceName : "ESP Prayer System",
        FIRMWARE_VERSION,
        extra);

    mqtt.publish(topic, payload, true);
}

static void publish_discovery()
{
    char extra[320];

    snprintf_P(extra, sizeof(extra), PSTR(",\"state_topic\":\"%s/state\",\"value_template\":\"{{ value_json.next_prayer }}\",\"icon\":\"mdi:mosque\""),
        baseTopic);
    publish_discovery_entity("sensor", "next_prayer", "Next prayer", extra);

    snprintf_P(extra, sizeof(extra), PSTR(",\"state_topic\":\"%s/state\",\"value_template\":\"{{ value_json.next_prayer_time }}\",\"icon\":\"mdi:clock-outline\""),
        baseTopic);
    publish_discovery_entity("sensor", "next_prayer_time", "Next prayer time", extra);

    snprintf_P(extra, sizeof(extra), PSTR(",\"state_topic\":\"%s/state\",\"value_template\":\"{{ value_json.time_source }}\",\"entity_category\":\"diagnostic\""),
        baseTopic);
    publish_discovery_entity("sensor", "time_source", "Time source", extra);

    snprintf_P(extra, sizeof(extra), PSTR(",\"state_topic\":\"%s/state\",\"value_template\":\"{{ value_json.rssi }}\","
        "\"unit_of_measurement\":\"dBm\",\"device_class\":\"signal_strength\",\"entity_category\":\"diagnostic\""),
        baseTopic);
    publish_discovery_entity("sensor", "rssi", "Wi-Fi signal", extra);

    snprintf_P(extra, sizeof(extra), PSTR(",\"command_topic\":\"%s\",\"payload_press\":\"stop\",\"icon\":\"mdi:stop\""),
        topicCmd);
    publish_discovery_entity("button", "stop", "Stop audio", extra);

    snprintf_P(extra, sizeof(extra), PSTR(",\"command_topic\":\"%s\",\"payload_press\":\"test_azan\",\"icon\":\"mdi:play\""),
        topicCmd);
    publish_discovery_entity("button", "test_azan", "Test Azan", extra);

    snprintf_P(extra, sizeof(extra), PSTR(",\"command_topic\":\"%s\",\"command_template\":\"volume {{ value | int }}\","
        "\"state_topic\":\"%s/state\",\"value_template\":\"{{ value_json.volume }}\","
        "\"min\":0,\"max\":30,\"step\":1,\"icon\":\"mdi:volume-high\""),
        topicCmd, baseTopic);
    publish_discovery_entity("number", "volume", "Volume", extra);
}


// =================================
// State
// =================================

static void publish_state()
{
    JsonDocument doc;

    doc["time"] = get_current_time();
    doc["date"] = get_current_date();
    doc["time_valid"] = time_is_ready();
    doc["time_source"] = time_source_name();
    doc["next_prayer"] = get_next_prayer_name();
    doc["next_prayer_time"] = get_next_prayer_time();
    doc["countdown_s"] = get_prayer_countdown();
    doc["volume"] = settings.volume;
    doc["audio_ready"] = dfplayer_ready();
    doc["audio_busy"] = dfplayer_is_busy();
    doc["rssi"] = WiFi.RSSI();
    doc["ip"] = WiFi.localIP().toString();
    doc["heap"] = ESP.getFreeHeap();
    doc["fw"] = FIRMWARE_VERSION;

    char payload[MQTT_BUFFER_SIZE - 64];
    const size_t n = serializeJson(doc, payload, sizeof(payload));

    if (n > 0 && n < sizeof(payload))
    {
        char topic[SET_STR_MQTT_TOPIC + 8];
        snprintf_P(topic, sizeof(topic), PSTR("%s/state"), baseTopic);
        mqtt.publish(topic, payload, true);
    }
}

static void flush_events()
{
    char topic[SET_STR_MQTT_TOPIC + 8];
    snprintf_P(topic, sizeof(topic), PSTR("%s/event"), baseTopic);

    while (eventCount > 0)
    {
        const PendingEvent& e = eventQueue[eventHead];

        char payload[128];
        snprintf_P(payload, sizeof(payload), PSTR("{\"category\":\"%s\",\"action\":\"%s\",\"result\":\"%s\",\"time\":\"%s\"}"),
            e.category, e.action, e.result, get_current_time().c_str());

        if (!mqtt.publish(topic, payload, false))
        {
            return;  // keep it queued; retry next loop
        }

        eventHead = (eventHead + 1) % MQTT_EVENT_QUEUE_LEN;
        eventCount--;
    }
}


// =================================
// Connection
// =================================

static bool try_connect()
{
    build_topics();

    // Larger buffer (discovery payloads) only once MQTT is actually used
    if (mqtt.getBufferSize() < MQTT_BUFFER_SIZE)
    {
        mqtt.setBufferSize(MQTT_BUFFER_SIZE);
    }

    mqtt.setServer(settings.mqttServer, static_cast<uint16_t>(settings.mqttPort));

    char clientId[40];
    snprintf_P(clientId, sizeof(clientId), PSTR("%s"), nodeId);

    const bool hasUser = settings.mqttUser[0] != '\0';

    Serial.printf_P(PSTR("[MQTT] Connecting to %s:%d ...\n"), settings.mqttServer, settings.mqttPort);

    const bool ok = mqtt.connect(
        clientId,
        hasUser ? settings.mqttUser : nullptr,
        hasUser ? settings.mqttPassword : nullptr,
        topicStatus,  // LWT topic
        1,            // LWT QoS
        true,         // LWT retain
        "offline");

    if (!ok)
    {
        Serial.printf_P(PSTR("[MQTT] Connect failed, state=%d\n"), mqtt.state());
        return false;
    }

    mqtt.publish(topicStatus, "online", true);
    mqtt.subscribe(topicCmd, 1);
    publish_discovery();
    publish_state();
    lastStateMs = millis();

    Serial.println(F("[MQTT] Connected"));
    log_event("MQTT", "connect", "system", "ok");

    return true;
}


// =================================
// Public API
// =================================

void mqtt_init()
{
    mqttNet.setTimeout(MQTT_TCP_TIMEOUT_MS);

    mqtt.setKeepAlive(30);
    mqtt.setSocketTimeout(3);
    mqtt.setCallback(mqtt_callback);

    configSignature = current_config_signature();
    build_topics();

    mqttStarted = true;
    lastAttemptMs = millis() - MQTT_BACKOFF_MIN_MS;  // first attempt immediately
    backoffMs = MQTT_BACKOFF_MIN_MS;

    if (mqtt_configured())
    {
        Serial.println(F("[MQTT] Ready"));
    }
    else
    {
        Serial.println(F("[MQTT] Disabled or broker not configured"));
    }
}

bool mqtt_connected()
{
    return mqtt.connected();
}

void mqtt_loop()
{
    if (!mqttStarted)
    {
        return;
    }

    // Settings changed in the web UI -> reconnect with the new values
    const uint32_t sig = current_config_signature();
    if (sig != configSignature)
    {
        configSignature = sig;

        if (mqtt.connected())
        {
            mqtt.publish(topicStatus, "offline", true);
            mqtt.disconnect();
        }

        backoffMs = MQTT_BACKOFF_MIN_MS;
        lastAttemptMs = millis() - MQTT_BACKOFF_MIN_MS;
    }

    if (!mqtt_configured() || WiFi.status() != WL_CONNECTED)
    {
        return;
    }

    if (!mqtt.connected())
    {
        const uint32_t now = millis();

        if (now - lastAttemptMs < backoffMs)
        {
            return;
        }

        lastAttemptMs = now;

        if (try_connect())
        {
            backoffMs = MQTT_BACKOFF_MIN_MS;
        }
        else
        {
            backoffMs = backoffMs * 2 > MQTT_BACKOFF_MAX_MS ? MQTT_BACKOFF_MAX_MS : backoffMs * 2;
        }

        return;
    }

    mqtt.loop();

    flush_events();

    if (millis() - lastStateMs >= MQTT_STATE_INTERVAL_MS || lastStateMs == 0)
    {
        lastStateMs = millis();
        publish_state();
    }
}

void mqtt_publish(const char* subtopic, const char* payload)
{
    if (!mqtt.connected())
    {
        return;
    }

    char topic[SET_STR_MQTT_TOPIC + 32];
    snprintf_P(topic, sizeof(topic), PSTR("%s/%s"), baseTopic, subtopic);

    mqtt.publish(topic, payload, false);
}

void mqtt_queue_event(const char* category, const char* action, const char* result)
{
    if (!settings.mqttEnable)
    {
        return;
    }

    if (eventCount == MQTT_EVENT_QUEUE_LEN)
    {
        // Drop the oldest event
        eventHead = (eventHead + 1) % MQTT_EVENT_QUEUE_LEN;
        eventCount--;
    }

    PendingEvent& e = eventQueue[(eventHead + eventCount) % MQTT_EVENT_QUEUE_LEN];
    strlcpy(e.category, category ? category : "", sizeof(e.category));
    strlcpy(e.action, action ? action : "", sizeof(e.action));
    strlcpy(e.result, result ? result : "", sizeof(e.result));
    eventCount++;
}

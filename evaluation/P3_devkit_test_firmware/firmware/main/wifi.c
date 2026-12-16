// Wi-Fi station with exponential reconnect backoff (1 s .. 30 s).
#include <string.h>

#include "esp_event.h"
#include "esp_netif.h"
#include "esp_timer.h"
#include "esp_wifi.h"
#include "eval.h"

static esp_timer_handle_t s_reconnect_timer;
static uint32_t s_backoff_ms = 1000;

static void reconnect_cb(void *arg)
{
    (void)arg;
    if (!atomic_load(&g_wifi_forced_off)) {
        esp_wifi_connect();
    }
}

static void schedule_reconnect(void)
{
    esp_timer_stop(s_reconnect_timer);
    esp_timer_start_once(s_reconnect_timer, (uint64_t)s_backoff_ms * 1000);
    s_backoff_ms = s_backoff_ms * 2 > 30000 ? 30000 : s_backoff_ms * 2;
}

static void event_handler(void *arg, esp_event_base_t base, int32_t id, void *data)
{
    (void)arg;
    if (base == WIFI_EVENT && id == WIFI_EVENT_STA_START) {
        esp_wifi_connect();
    } else if (base == WIFI_EVENT && id == WIFI_EVENT_STA_DISCONNECTED) {
        wifi_event_sta_disconnected_t *info = (wifi_event_sta_disconnected_t *)data;
        if (atomic_exchange(&g_counters.wifi_connected, false)) {
            atomic_fetch_add(&g_counters.wifi_disconnects, 1);
        }
        eval_event("wifi", "disconnected reason=%d backoff_ms=%lu", info->reason, (unsigned long)s_backoff_ms);
        schedule_reconnect();
    } else if (base == IP_EVENT && id == IP_EVENT_STA_GOT_IP) {
        ip_event_got_ip_t *event = (ip_event_got_ip_t *)data;
        atomic_store(&g_counters.wifi_connected, true);
        s_backoff_ms = 1000;
        eval_event("wifi", "got_ip " IPSTR, IP2STR(&event->ip_info.ip));
    }
}

void wifi_start(void)
{
    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    esp_netif_create_default_wifi_sta();
    wifi_init_config_t init = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&init));
    ESP_ERROR_CHECK(esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID, event_handler, NULL));
    ESP_ERROR_CHECK(esp_event_handler_register(IP_EVENT, IP_EVENT_STA_GOT_IP, event_handler, NULL));
    esp_timer_create_args_t timer_args = {.callback = reconnect_cb, .name = "wifi_reconnect"};
    ESP_ERROR_CHECK(esp_timer_create(&timer_args, &s_reconnect_timer));

    wifi_config_t config = {0};
    strlcpy((char *)config.sta.ssid, CONFIG_P3_WIFI_SSID, sizeof(config.sta.ssid));
    strlcpy((char *)config.sta.password, CONFIG_P3_WIFI_PASSWORD, sizeof(config.sta.password));
    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_STA, &config));
    ESP_ERROR_CHECK(esp_wifi_start());
}

// Fault injection: emulate loss of the access point from the device side.
void wifi_force_off(bool off)
{
    atomic_store(&g_wifi_forced_off, off);
    if (off) {
        esp_timer_stop(s_reconnect_timer);
        esp_wifi_disconnect();
        eval_event("wifi", "forced_off");
    } else {
        s_backoff_ms = 1000;
        esp_wifi_connect();
        eval_event("wifi", "forced_on");
    }
}

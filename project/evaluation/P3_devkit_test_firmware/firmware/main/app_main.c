// P3 development-kit evaluation firmware - entry point.
// Runs MP3 playback, an HTTPS download loop, an authenticated web server, a 1 Hz
// "scheduler" emulation and metrics reporting concurrently. Evaluation only.
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include "eval.h"
#include "esp_app_desc.h"
#include "esp_log.h"
#include "esp_system.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "nvs.h"
#include "nvs_flash.h"

static const char *TAG = "p3";

eval_counters_t g_counters;
atomic_bool g_req_sd_release;
atomic_bool g_audio_released;
atomic_bool g_dl_released;
atomic_bool g_dl_abort;
atomic_bool g_wifi_forced_off;
atomic_bool g_play_corrupt;

uint32_t eval_millis(void)
{
    return (uint32_t)(esp_timer_get_time() / 1000);
}

// Event lines are machine-readable: "E,<ms>,<type>,<detail>"
void eval_event(const char *type, const char *detail_fmt, ...)
{
    char detail[160];
    va_list args;
    va_start(args, detail_fmt);
    vsnprintf(detail, sizeof(detail), detail_fmt, args);
    va_end(args);
    printf("E,%lu,%s,%s\n", (unsigned long)eval_millis(), type, detail);
}

static const char *reset_reason_name(esp_reset_reason_t reason)
{
    switch (reason) {
    case ESP_RST_POWERON: return "poweron";
    case ESP_RST_SW: return "software";
    case ESP_RST_PANIC: return "panic";
    case ESP_RST_INT_WDT: return "int_wdt";
    case ESP_RST_TASK_WDT: return "task_wdt";
    case ESP_RST_WDT: return "other_wdt";
    case ESP_RST_BROWNOUT: return "brownout";
    case ESP_RST_DEEPSLEEP: return "deepsleep";
    case ESP_RST_EXT: return "external";
    default: return "other";
    }
}

static uint32_t increment_boot_count(void)
{
    nvs_handle_t handle;
    uint32_t count = 0;
    if (nvs_open("p3eval", NVS_READWRITE, &handle) == ESP_OK) {
        nvs_get_u32(handle, "boots", &count);
        count++;
        nvs_set_u32(handle, "boots", count);
        nvs_commit(handle);
        nvs_close(handle);
    }
    return count;
}

// Emulates the product scheduler: a 1 Hz tick whose lateness is measured.
static void scheduler_task(void *arg)
{
    (void)arg;
    TickType_t last_wake = xTaskGetTickCount();
    int64_t expected_us = esp_timer_get_time();
    for (;;) {
        vTaskDelayUntil(&last_wake, pdMS_TO_TICKS(1000));
        expected_us += 1000000;
        int64_t now_us = esp_timer_get_time();
        int64_t late_us = now_us - expected_us;
        if (late_us < 0) {
            late_us = -late_us;
        }
        unsigned int jitter = (unsigned int)late_us;
        unsigned int previous = atomic_load(&g_counters.sched_jitter_max_us);
        while (jitter > previous &&
               !atomic_compare_exchange_weak(&g_counters.sched_jitter_max_us, &previous, jitter)) {
        }
        atomic_fetch_add(&g_counters.sched_ticks, 1);
        expected_us = now_us;  // measure per-tick lateness, do not accumulate drift
    }
}

void app_main(void)
{
    esp_err_t err = nvs_flash_init();
    if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        nvs_flash_erase();
        nvs_flash_init();
    }
    atomic_store(&g_counters.audio_min_lead_ms, 100000);
    atomic_store(&g_counters.headset_state, -1);

    const esp_app_desc_t *app = esp_app_get_description();
    uint32_t boots = increment_boot_count();
    eval_event("boot", "board=%s idf=%s app=%s boots=%lu reset=%s", BOARD_NAME, app->idf_ver, app->version,
               (unsigned long)boots, reset_reason_name(esp_reset_reason()));
    ESP_LOGI(TAG, "P3 evaluation firmware - development kits only");

    storage_mount();
    wifi_start();
    web_start();
    audio_player_start();
    downloader_start();
    xTaskCreate(scheduler_task, "sched", 3072, NULL, 10, NULL);
    metrics_start();
    commands_start();
}

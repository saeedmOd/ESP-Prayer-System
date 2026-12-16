// Metrics: one CSV line per second ("M,...") and per-task CPU/stack lines every 10 s ("T,...").
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "esp_heap_caps.h"
#include "esp_timer.h"
#include "esp_wifi.h"
#include "eval.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define MAX_TASKS 32

static uint32_t s_prev_idle[2];
static uint32_t s_prev_total;
static int s_cpu_load[2] = {-1, -1};

typedef struct {
    TaskHandle_t handle;
    uint32_t runtime;
} prev_task_t;
static prev_task_t s_prev_tasks[MAX_TASKS];
static int s_prev_task_count;

static uint32_t previous_runtime(TaskHandle_t handle)
{
    for (int i = 0; i < s_prev_task_count; i++) {
        if (s_prev_tasks[i].handle == handle) {
            return s_prev_tasks[i].runtime;
        }
    }
    return 0;
}

// CPU load per core from idle-task run time; prints per-task shares when print_tasks is set.
static void sample_cpu(bool print_tasks)
{
    static TaskStatus_t tasks[MAX_TASKS];
    uint32_t total = 0;
    UBaseType_t count = uxTaskGetSystemState(tasks, MAX_TASKS, &total);
    uint32_t delta_total = total - s_prev_total;
    for (int core = 0; core < portNUM_PROCESSORS; core++) {
        TaskHandle_t idle = xTaskGetIdleTaskHandleForCore(core);
        for (UBaseType_t i = 0; i < count; i++) {
            if (tasks[i].xHandle == idle) {
                uint32_t delta_idle = tasks[i].ulRunTimeCounter - s_prev_idle[core];
                if (s_prev_total != 0 && delta_total > 0) {
                    int load = 100 - (int)((uint64_t)delta_idle * 100 / delta_total);
                    s_cpu_load[core] = load < 0 ? 0 : load;
                }
                s_prev_idle[core] = tasks[i].ulRunTimeCounter;
            }
        }
    }
    if (print_tasks && s_prev_total != 0 && delta_total > 0) {
        for (UBaseType_t i = 0; i < count; i++) {
            uint32_t delta = tasks[i].ulRunTimeCounter - previous_runtime(tasks[i].xHandle);
            unsigned share_x10 = (unsigned)((uint64_t)delta * 1000 / ((uint64_t)delta_total * portNUM_PROCESSORS));
            printf("T,%lu,%s,cpu_x10=%u,stack_free=%lu\n", (unsigned long)eval_millis(), tasks[i].pcTaskName,
                   share_x10, (unsigned long)tasks[i].usStackHighWaterMark);
        }
    }
    if (print_tasks || s_prev_task_count == 0) {
        s_prev_task_count = (int)(count < MAX_TASKS ? count : MAX_TASKS);
        for (int i = 0; i < s_prev_task_count; i++) {
            s_prev_tasks[i].handle = tasks[i].xHandle;
            s_prev_tasks[i].runtime = tasks[i].ulRunTimeCounter;
        }
    }
    s_prev_total = total;
}

void metrics_status_json(char *out, size_t out_size)
{
    snprintf(out, out_size,
             "{\"board\":\"%s\",\"uptime_ms\":%lu,\"heap_free\":%u,\"heap_min\":%u,\"heap_largest\":%u,"
             "\"psram_free\":%u,\"cpu0\":%d,\"cpu1\":%d,\"audio_playing\":%d,\"underruns\":%u,"
             "\"decode_errors\":%u,\"dl_total\":%u,\"dl_cycles\":%u,\"dl_failures\":%u,\"wifi\":%d,"
             "\"rssi\":%d,\"sd\":%d,\"headset\":%d,\"http_requests\":%u}",
             BOARD_NAME, (unsigned long)eval_millis(), (unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL),
             (unsigned)heap_caps_get_minimum_free_size(MALLOC_CAP_INTERNAL),
             (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL),
             (unsigned)heap_caps_get_free_size(MALLOC_CAP_SPIRAM), s_cpu_load[0], s_cpu_load[1],
             atomic_load(&g_counters.audio_playing) ? 1 : 0, atomic_load(&g_counters.audio_underruns),
             atomic_load(&g_counters.audio_decode_errors), atomic_load(&g_counters.dl_bytes_total),
             atomic_load(&g_counters.dl_cycles_ok), atomic_load(&g_counters.dl_failures),
             atomic_load(&g_counters.wifi_connected) ? 1 : 0, atomic_load(&g_counters.wifi_rssi),
             atomic_load(&g_counters.sd_mounted) ? 1 : 0, atomic_load(&g_counters.headset_state),
             atomic_load(&g_counters.http_requests));
}

static void metrics_task(void *arg)
{
    (void)arg;
    printf("H,ms,heap_free,heap_min,heap_largest,psram_free,psram_min,cpu0,cpu1,audio_frames,underruns,"
           "near_underruns,min_lead_ms,q_ovf,dec_us_avg,dec_us_max,decode_errors,file_errors,sample_rate,"
           "dl_kBps,dl_total,dl_state,dl_cycles,dl_failures,dl_resumes,tls_ms,http_requests,auth_failures,"
           "wifi,wifi_disconnects,rssi,sched_ticks,sched_jitter_max_us,sd,headset\n");
    TickType_t last = xTaskGetTickCount();
    uint32_t seconds = 0;
    for (;;) {
        vTaskDelayUntil(&last, pdMS_TO_TICKS(1000));
        seconds++;
        sample_cpu(seconds % 10 == 0);
        wifi_ap_record_t ap;
        if (atomic_load(&g_counters.wifi_connected) && esp_wifi_sta_get_ap_info(&ap) == ESP_OK) {
            atomic_store(&g_counters.wifi_rssi, ap.rssi);
        }
#if CONFIG_P3_AUDIO_OUT_TLV320DAC3100
        int headset = tlv320_poll_headset();
        atomic_store(&g_counters.headset_state, headset);
#endif
        uint32_t dec_count = atomic_exchange(&g_counters.audio_dec_count, 0);
        uint32_t dec_sum = atomic_exchange(&g_counters.audio_dec_us_sum, 0);
        uint32_t dec_max = atomic_exchange(&g_counters.audio_dec_us_max, 0);
        int min_lead = atomic_exchange(&g_counters.audio_min_lead_ms, 100000);
        uint32_t dl_window = atomic_exchange(&g_counters.dl_bytes_window, 0);
        uint32_t jitter = atomic_exchange(&g_counters.sched_jitter_max_us, 0);
        printf("M,%lu,%u,%u,%u,%u,%u,%d,%d,%u,%u,%u,%d,%u,%lu,%lu,%u,%u,%u,%lu,%u,%d,%u,%u,%u,%u,%u,%u,%d,%u,%d,"
               "%u,%lu,%d,%d\n",
               (unsigned long)eval_millis(), (unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL),
               (unsigned)heap_caps_get_minimum_free_size(MALLOC_CAP_INTERNAL),
               (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL),
               (unsigned)heap_caps_get_free_size(MALLOC_CAP_SPIRAM),
               (unsigned)heap_caps_get_minimum_free_size(MALLOC_CAP_SPIRAM), s_cpu_load[0], s_cpu_load[1],
               atomic_load(&g_counters.audio_frames), atomic_load(&g_counters.audio_underruns),
               atomic_load(&g_counters.audio_near_underruns), min_lead == 100000 ? -1 : min_lead,
               atomic_load(&g_counters.audio_q_ovf), (unsigned long)(dec_count ? dec_sum / dec_count : 0),
               (unsigned long)dec_max, atomic_load(&g_counters.audio_decode_errors),
               atomic_load(&g_counters.audio_file_errors), atomic_load(&g_counters.audio_sample_rate),
               (unsigned long)(dl_window / 1024), atomic_load(&g_counters.dl_bytes_total),
               atomic_load(&g_counters.dl_state), atomic_load(&g_counters.dl_cycles_ok),
               atomic_load(&g_counters.dl_failures), atomic_load(&g_counters.dl_resumes),
               atomic_load(&g_counters.dl_tls_handshake_ms), atomic_load(&g_counters.http_requests),
               atomic_load(&g_counters.http_auth_failures), atomic_load(&g_counters.wifi_connected) ? 1 : 0,
               atomic_load(&g_counters.wifi_disconnects), atomic_load(&g_counters.wifi_rssi),
               atomic_load(&g_counters.sched_ticks), (unsigned long)jitter,
               atomic_load(&g_counters.sd_mounted) ? 1 : 0, atomic_load(&g_counters.headset_state));
    }
}

void metrics_start(void)
{
    xTaskCreate(metrics_task, "metrics", 4096, NULL, 8, NULL);
}

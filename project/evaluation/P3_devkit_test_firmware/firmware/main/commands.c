// Fault-injection and control commands, available on the serial console (one per line)
// and through the authenticated web endpoint /cmd?c=<command>.
//
//   status            print the status JSON
//   wifi_off|wifi_on  emulate access-point loss from the device side
//   dl_abort          abort the current download (partial file kept for resume)
//   sd_release        close all files and unmount the card ("soft removal")
//   sd_mount          mount the card again
//   corrupt_on|off    play /sdcard/corrupt.mp3 instead of the test file
//   ballast <KB>      allocate internal RAM to reduce free heap; "ballast 0" frees it
//   wdt               start a task that spins without yielding -> task watchdog panic + reboot
//   reboot            esp_restart()
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "driver/uart.h"
#include "esp_heap_caps.h"
#include "esp_system.h"
#include "esp_task_wdt.h"
#include "eval.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define MAX_BALLAST_BLOCKS 64
static void *s_ballast[MAX_BALLAST_BLOCKS];
static char s_reply[800];

static void free_ballast(void)
{
    for (int i = 0; i < MAX_BALLAST_BLOCKS; i++) {
        heap_caps_free(s_ballast[i]);
        s_ballast[i] = NULL;
    }
}

static int add_ballast(int kilobytes)
{
    int allocated = 0;
    for (int i = 0; i < MAX_BALLAST_BLOCKS && allocated < kilobytes; i++) {
        if (s_ballast[i]) {
            continue;
        }
        int block = kilobytes - allocated > 4 ? 4 : kilobytes - allocated;
        s_ballast[i] = heap_caps_malloc((size_t)block * 1024, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
        if (!s_ballast[i]) {
            break;
        }
        memset(s_ballast[i], 0xA5, (size_t)block * 1024);
        allocated += block;
    }
    return allocated;
}

static void hog_task(void *arg)
{
    (void)arg;
    esp_task_wdt_add(NULL);
    eval_event("fault", "wdt_hog_started");
    for (;;) {
        // never yields and never resets the watchdog
    }
}

static bool wait_released(int timeout_ms)
{
    for (int waited = 0; waited < timeout_ms; waited += 50) {
        if (atomic_load(&g_audio_released) && atomic_load(&g_dl_released)) {
            return true;
        }
        vTaskDelay(pdMS_TO_TICKS(50));
    }
    return false;
}

const char *commands_execute(const char *command)
{
    eval_event("cmd", "%s", command);
    if (strcmp(command, "status") == 0) {
        metrics_status_json(s_reply, sizeof(s_reply));
        return s_reply;
    }
    if (strcmp(command, "wifi_off") == 0) {
        wifi_force_off(true);
        return "ok";
    }
    if (strcmp(command, "wifi_on") == 0) {
        wifi_force_off(false);
        return "ok";
    }
    if (strcmp(command, "dl_abort") == 0) {
        atomic_store(&g_dl_abort, true);
        return "ok";
    }
    if (strcmp(command, "sd_release") == 0) {
        atomic_store(&g_req_sd_release, true);
        bool released = wait_released(3000);
        storage_unmount();
        snprintf(s_reply, sizeof(s_reply), "unmounted released=%d", released ? 1 : 0);
        return s_reply;
    }
    if (strcmp(command, "sd_mount") == 0) {
        bool ok = storage_mount();
        atomic_store(&g_req_sd_release, false);
        return ok ? "mounted" : "mount_failed";
    }
    if (strcmp(command, "corrupt_on") == 0 || strcmp(command, "corrupt_off") == 0) {
        atomic_store(&g_play_corrupt, strcmp(command, "corrupt_on") == 0);
        return "ok (takes effect at the next file start; use sd_release/sd_mount to restart now)";
    }
    if (strncmp(command, "ballast ", 8) == 0) {
        int kilobytes = atoi(command + 8);
        if (kilobytes <= 0) {
            free_ballast();
            return "ballast freed";
        }
        snprintf(s_reply, sizeof(s_reply), "ballast allocated_kb=%d", add_ballast(kilobytes));
        eval_event("fault", "%s", s_reply);
        return s_reply;
    }
    if (strcmp(command, "wdt") == 0) {
        xTaskCreate(hog_task, "hog", 2048, NULL, 21, NULL);
        return "watchdog test started";
    }
    if (strcmp(command, "reboot") == 0) {
        esp_restart();
    }
    return "unknown command";
}

static void console_task(void *arg)
{
    (void)arg;
    const uart_port_t port = (uart_port_t)CONFIG_ESP_CONSOLE_UART_NUM;
    if (!uart_is_driver_installed(port)) {
        uart_driver_install(port, 512, 0, 0, NULL, 0);
    }
    char line[64];
    size_t length = 0;
    for (;;) {
        uint8_t c;
        if (uart_read_bytes(port, &c, 1, pdMS_TO_TICKS(1000)) != 1) {
            continue;
        }
        if (c == '\r' || c == '\n') {
            if (length > 0) {
                line[length] = '\0';
                printf("R,%s\n", commands_execute(line));
                length = 0;
            }
        } else if (length < sizeof(line) - 1) {
            line[length++] = (char)c;
        }
    }
}

void commands_start(void)
{
    xTaskCreate(console_task, "console", 4096, NULL, 6, NULL);
}

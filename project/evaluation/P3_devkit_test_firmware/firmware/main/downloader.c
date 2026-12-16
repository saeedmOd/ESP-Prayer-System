// HTTPS download loop to SD staging with redirect following, Range resume and SHA-256 check.
// Each cycle fetches bytes [0, LIMIT) of CONFIG_P3_DOWNLOAD_URL into /sdcard/staging/dl.part.
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

#include "esp_crt_bundle.h"
#include "esp_http_client.h"
#include "esp_timer.h"
#include "eval.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "mbedtls/sha256.h"

#define STAGING_DIR SD_MOUNT_POINT "/staging"
#define PART_PATH STAGING_DIR "/dl.part"
#define CHUNK 4096
#define MAX_REDIRECTS 5

static uint8_t s_chunk[CHUNK];

static long file_size(const char *path)
{
    struct stat st;
    return stat(path, &st) == 0 ? (long)st.st_size : 0;
}

static bool sd_usable(void)
{
    return atomic_load(&g_counters.sd_mounted) && !atomic_load(&g_req_sd_release);
}

// Returns true when [offset, limit) was fully received.
static bool fetch_range(long offset, long limit)
{
    esp_http_client_config_t config = {
        .url = CONFIG_P3_DOWNLOAD_URL,
        .crt_bundle_attach = esp_crt_bundle_attach,
        .timeout_ms = 15000,
        .buffer_size = 4096,
        .buffer_size_tx = 4096,  // GitHub asset redirect URLs are long
        .disable_auto_redirect = true,
        .keep_alive_enable = true,
    };
    esp_http_client_handle_t client = esp_http_client_init(&config);
    if (!client) {
        return false;
    }
    char range[48];
    snprintf(range, sizeof(range), "bytes=%ld-%ld", offset, limit - 1);
    esp_http_client_set_header(client, "Range", range);
    esp_http_client_set_header(client, "User-Agent", "p3-eval");

    bool done = false;
    FILE *out = NULL;
    atomic_store(&g_counters.dl_state, 1);
    for (int redirects = 0; redirects <= MAX_REDIRECTS; redirects++) {
        int64_t t0 = esp_timer_get_time();
        esp_err_t err = esp_http_client_open(client, 0);
        if (err != ESP_OK) {
            eval_event("dl", "open_failed err=%s", esp_err_to_name(err));
            goto finish;
        }
        atomic_store(&g_counters.dl_tls_handshake_ms, (uint32_t)((esp_timer_get_time() - t0) / 1000));
        int64_t length = esp_http_client_fetch_headers(client);
        int status = esp_http_client_get_status_code(client);
        if (status == 301 || status == 302 || status == 303 || status == 307 || status == 308) {
            esp_http_client_set_redirection(client);
            esp_http_client_close(client);
            continue;
        }
        if (status == 200 && offset > 0) {
            eval_event("dl", "range_ignored restarting");  // server sent the whole file
            offset = 0;
        } else if (status != 206 && status != 200) {
            eval_event("dl", "http_status=%d", status);
            goto finish;
        }
        out = fopen(PART_PATH, offset > 0 ? "ab" : "wb");
        if (!out) {
            eval_event("dl", "staging_open_failed");
            goto finish;
        }
        if (offset > 0) {
            atomic_fetch_add(&g_counters.dl_resumes, 1);
        }
        eval_event("dl", "receiving status=%d offset=%ld content_length=%lld", status, offset, length);
        atomic_store(&g_counters.dl_state, 2);
        long received = offset;
        while (received < limit) {
            if (atomic_load(&g_dl_abort) || !sd_usable()) {
                eval_event("dl", "aborted at=%ld", received);
                goto finish;
            }
            int want = (int)((limit - received) < CHUNK ? (limit - received) : CHUNK);
            int got = esp_http_client_read(client, (char *)s_chunk, want);
            if (got < 0) {
                eval_event("dl", "read_error at=%ld", received);
                goto finish;
            }
            if (got == 0) {
                if (esp_http_client_is_complete_data_received(client)) {
                    break;
                }
                eval_event("dl", "connection_closed at=%ld", received);
                goto finish;
            }
            if (fwrite(s_chunk, 1, (size_t)got, out) != (size_t)got) {
                eval_event("dl", "sd_write_failed at=%ld", received);
                goto finish;
            }
            received += got;
            atomic_fetch_add(&g_counters.dl_bytes_total, (unsigned)got);
            atomic_fetch_add(&g_counters.dl_bytes_window, (unsigned)got);
        }
        done = received >= limit || esp_http_client_is_complete_data_received(client);
        goto finish;
    }
    eval_event("dl", "too_many_redirects");
finish:
    if (out) {
        fclose(out);
    }
    esp_http_client_close(client);
    esp_http_client_cleanup(client);
    return done;
}

static void verify_staged_file(void)
{
    atomic_store(&g_counters.dl_state, 3);
    FILE *in = fopen(PART_PATH, "rb");
    if (!in) {
        eval_event("dl", "verify_open_failed");
        return;
    }
    mbedtls_sha256_context ctx;
    mbedtls_sha256_init(&ctx);
    mbedtls_sha256_starts(&ctx, 0);
    size_t n;
    long total = 0;
    while ((n = fread(s_chunk, 1, sizeof(s_chunk), in)) > 0) {
        mbedtls_sha256_update(&ctx, s_chunk, n);
        total += (long)n;
        if (!sd_usable()) {
            break;
        }
    }
    fclose(in);
    uint8_t digest[32];
    mbedtls_sha256_finish(&ctx, digest);
    mbedtls_sha256_free(&ctx);
    char hex[65];
    for (int i = 0; i < 32; i++) {
        snprintf(hex + 2 * i, 3, "%02x", digest[i]);
    }
    eval_event("dl", "verified bytes=%ld sha256=%s", total, hex);
}

static void downloader_task(void *arg)
{
    (void)arg;
    const long limit = (long)CONFIG_P3_DOWNLOAD_LIMIT_MB * 1024L * 1024L;
    if (strlen(CONFIG_P3_DOWNLOAD_URL) == 0) {
        eval_event("dl", "disabled_no_url");
        vTaskDelete(NULL);
        return;
    }
    for (;;) {
        if (!sd_usable()) {
            atomic_store(&g_dl_released, true);
            atomic_store(&g_counters.dl_state, 0);
            vTaskDelay(pdMS_TO_TICKS(200));
            continue;
        }
        atomic_store(&g_dl_released, false);
        if (!atomic_load(&g_counters.wifi_connected)) {
            vTaskDelay(pdMS_TO_TICKS(1000));
            continue;
        }
        mkdir(STAGING_DIR, 0775);
        long offset = file_size(PART_PATH);
        if (offset >= limit) {
            offset = 0;
        }
        atomic_store(&g_dl_abort, false);
        int64_t t0 = esp_timer_get_time();
        if (fetch_range(offset, limit)) {
            uint32_t seconds = (uint32_t)((esp_timer_get_time() - t0) / 1000000);
            eval_event("dl", "cycle_complete seconds=%lu", (unsigned long)seconds);
            verify_staged_file();
            remove(PART_PATH);
            atomic_fetch_add(&g_counters.dl_cycles_ok, 1);
            atomic_store(&g_counters.dl_state, 0);
            vTaskDelay(pdMS_TO_TICKS(CONFIG_P3_DOWNLOAD_PAUSE_S * 1000));
        } else {
            atomic_fetch_add(&g_counters.dl_failures, 1);
            atomic_store(&g_counters.dl_state, 4);
            vTaskDelay(pdMS_TO_TICKS(5000));  // keep the partial file; the next attempt resumes
        }
    }
}

void downloader_start(void)
{
#if CONFIG_IDF_TARGET_ESP32S3
    xTaskCreatePinnedToCore(downloader_task, "download", 8192, NULL, 5, NULL, 0);
#else
    xTaskCreate(downloader_task, "download", 8192, NULL, 5, NULL);
#endif
}

// MP3 from SD -> decoder -> software volume -> I2S, looping, with underrun measurement.
//
// Underrun measurement: the task tracks the audio "lead" = duration of PCM handed to the
// I2S driver minus wall time since playback (re)started. i2s_channel_write() blocks while
// the DMA ring is full, so in steady state the lead is about the DMA depth. A lead <= 0 means
// the DMA ring ran empty (auto_clear sends silence) = underrun; the reference is then reset.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "driver/i2s_std.h"
#include "esp_attr.h"
#include "esp_heap_caps.h"
#include "esp_timer.h"
#include "esp_task_wdt.h"
#include "eval.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#if CONFIG_P3_DECODER_ESP_AUDIO_CODEC
#include "esp_audio_dec_default.h"
#include "esp_audio_simple_dec.h"
#include "esp_audio_simple_dec_default.h"
#else
#define MINIMP3_IMPLEMENTATION
#include "minimp3.h"
#endif

#define INPUT_BUFFER_BYTES (8 * 1024)
#define READ_CHUNK_BYTES (4 * 1024)
#define PCM_STEREO_SAMPLES (1152 * 2)

static i2s_chan_handle_t s_tx;
static uint32_t s_rate;
static int16_t *s_stereo;  // stereo staging buffer for mono sources and volume scaling

static bool IRAM_ATTR on_send_q_ovf(i2s_chan_handle_t handle, i2s_event_data_t *event, void *ctx)
{
    (void)handle;
    (void)event;
    (void)ctx;
    atomic_fetch_add(&g_counters.audio_q_ovf, 1);
    return false;
}

static void i2s_setup(uint32_t rate)
{
    i2s_chan_config_t chan_cfg = I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_0, I2S_ROLE_MASTER);
    chan_cfg.dma_desc_num = CONFIG_P3_I2S_DMA_DESC;
    chan_cfg.dma_frame_num = CONFIG_P3_I2S_DMA_FRAMES;
    chan_cfg.auto_clear = true;
    ESP_ERROR_CHECK(i2s_new_channel(&chan_cfg, &s_tx, NULL));
    i2s_std_config_t std_cfg = {
        .clk_cfg = I2S_STD_CLK_DEFAULT_CONFIG(rate),
        .slot_cfg = I2S_STD_PHILIPS_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_STEREO),
        .gpio_cfg = {
            .mclk = I2S_GPIO_UNUSED,
            .bclk = PIN_I2S_BCLK,
            .ws = PIN_I2S_WS,
            .dout = PIN_I2S_DOUT,
            .din = I2S_GPIO_UNUSED,
            .invert_flags = {.mclk_inv = false, .bclk_inv = false, .ws_inv = false},
        },
    };
    ESP_ERROR_CHECK(i2s_channel_init_std_mode(s_tx, &std_cfg));
    i2s_event_callbacks_t callbacks = {.on_send_q_ovf = on_send_q_ovf};
    ESP_ERROR_CHECK(i2s_channel_register_event_callback(s_tx, &callbacks, NULL));
    ESP_ERROR_CHECK(i2s_channel_enable(s_tx));
    s_rate = rate;
    atomic_store(&g_counters.audio_sample_rate, rate);
}

static void i2s_set_rate(uint32_t rate)
{
    if (rate == s_rate || rate == 0) {
        return;
    }
    i2s_std_clk_config_t clk = I2S_STD_CLK_DEFAULT_CONFIG(rate);
    i2s_channel_disable(s_tx);
    i2s_channel_reconfig_std_clock(s_tx, &clk);
    i2s_channel_enable(s_tx);
    s_rate = rate;
    atomic_store(&g_counters.audio_sample_rate, rate);
    eval_event("audio", "sample_rate=%lu", (unsigned long)rate);
}

// Playback clock for the lead measurement
static int64_t s_ref_us;
static uint64_t s_frames_since_ref;

static void lead_reset(void)
{
    s_ref_us = esp_timer_get_time();
    s_frames_since_ref = 0;
}

static void write_pcm_chunk(const int16_t *pcm, int frames, int channels);

// Splits arbitrarily long PCM blocks into chunks that fit the stereo staging buffer.
static void write_pcm(const int16_t *pcm, int frames, int channels)
{
    const int max_frames = PCM_STEREO_SAMPLES / 2;
    while (frames > 0) {
        int chunk = frames > max_frames ? max_frames : frames;
        write_pcm_chunk(pcm, chunk, channels);
        pcm += chunk * channels;
        frames -= chunk;
    }
}

static void write_pcm_chunk(const int16_t *pcm, int frames, int channels)
{
    // Expand to stereo and apply software volume (Q15).
    const int32_t gain = (int32_t)(CONFIG_P3_VOLUME_PERCENT * 32767 / 100);
    for (int i = 0; i < frames; i++) {
        int32_t left = pcm[i * channels];
        int32_t right = channels > 1 ? pcm[i * channels + 1] : left;
        s_stereo[2 * i] = (int16_t)((left * gain) >> 15);
        s_stereo[2 * i + 1] = (int16_t)((right * gain) >> 15);
    }

    int64_t now = esp_timer_get_time();
    int64_t written_us = (int64_t)(s_frames_since_ref * 1000000ULL / (s_rate ? s_rate : 44100));
    int32_t lead_ms = (int32_t)((written_us - (now - s_ref_us)) / 1000);
    if (s_frames_since_ref > 0) {
        if (lead_ms <= 0) {
            atomic_fetch_add(&g_counters.audio_underruns, 1);
            lead_reset();
        } else if (lead_ms < CONFIG_P3_UNDERRUN_GUARD_MS) {
            atomic_fetch_add(&g_counters.audio_near_underruns, 1);
        }
        int previous = atomic_load(&g_counters.audio_min_lead_ms);
        while (lead_ms < previous &&
               !atomic_compare_exchange_weak(&g_counters.audio_min_lead_ms, &previous, lead_ms)) {
        }
    } else {
        lead_reset();
    }

    size_t bytes = (size_t)frames * 2 * sizeof(int16_t);
    size_t written = 0;
    i2s_channel_write(s_tx, s_stereo, bytes, &written, pdMS_TO_TICKS(500));
    s_frames_since_ref += written / (2 * sizeof(int16_t));
    atomic_fetch_add(&g_counters.audio_frames, 1);
}

static void record_decode_time(uint32_t elapsed_us)
{
    unsigned int us = (unsigned int)elapsed_us;
    atomic_fetch_add(&g_counters.audio_dec_us_sum, us);
    atomic_fetch_add(&g_counters.audio_dec_count, 1);
    unsigned int previous = atomic_load(&g_counters.audio_dec_us_max);
    while (us > previous && !atomic_compare_exchange_weak(&g_counters.audio_dec_us_max, &previous, us)) {
    }
}

// ---------------------------------------------------------------------------
// Decoder abstraction: feed bytes, get PCM frames
// ---------------------------------------------------------------------------
typedef struct {
#if CONFIG_P3_DECODER_ESP_AUDIO_CODEC
    esp_audio_simple_dec_handle_t handle;
    uint8_t *out;
    uint32_t out_size;
#else
    mp3dec_t *dec;
    int16_t *pcm;
#endif
} decoder_t;

static bool decoder_open(decoder_t *d)
{
    memset(d, 0, sizeof(*d));
#if CONFIG_P3_DECODER_ESP_AUDIO_CODEC
    esp_audio_simple_dec_cfg_t cfg = {.dec_type = ESP_AUDIO_SIMPLE_DEC_TYPE_MP3};
    if (esp_audio_simple_dec_open(&cfg, &d->handle) != ESP_AUDIO_ERR_OK) {
        return false;
    }
    d->out_size = PCM_STEREO_SAMPLES * sizeof(int16_t);
    d->out = heap_caps_malloc(d->out_size, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
    return d->out != NULL;
#else
    d->dec = heap_caps_malloc(sizeof(mp3dec_t), MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
    d->pcm = heap_caps_malloc(MINIMP3_MAX_SAMPLES_PER_FRAME * sizeof(int16_t), MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
    if (!d->dec || !d->pcm) {
        return false;
    }
    mp3dec_init(d->dec);
    return true;
#endif
}

static void decoder_reset(decoder_t *d)
{
#if CONFIG_P3_DECODER_ESP_AUDIO_CODEC
    esp_audio_simple_dec_reset(d->handle);
#else
    mp3dec_init(d->dec);
#endif
}

// Decodes from buf[0..len). Returns bytes consumed. Emits PCM through write_pcm().
static size_t decoder_feed(decoder_t *d, uint8_t *buf, size_t len, bool eos)
{
    int64_t start = esp_timer_get_time();
#if CONFIG_P3_DECODER_ESP_AUDIO_CODEC
    esp_audio_simple_dec_raw_t raw = {.buffer = buf, .len = (uint32_t)len, .eos = eos};
    esp_audio_simple_dec_out_t out = {.buffer = d->out, .len = d->out_size};
    esp_audio_err_t rc = esp_audio_simple_dec_process(d->handle, &raw, &out);
    if (rc == ESP_AUDIO_ERR_BUFF_NOT_ENOUGH) {
        uint8_t *bigger = heap_caps_realloc(d->out, out.needed_size, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
        if (bigger) {
            d->out = bigger;
            d->out_size = out.needed_size;
        }
        return 0;
    }
    record_decode_time((uint32_t)(esp_timer_get_time() - start));
    if (rc != ESP_AUDIO_ERR_OK) {
        atomic_fetch_add(&g_counters.audio_decode_errors, 1);
        return raw.consumed > 0 ? raw.consumed : 1;  // skip a byte so corrupt data cannot stall the loop
    }
    if (out.decoded_size > 0) {
        esp_audio_simple_dec_info_t info;
        if (esp_audio_simple_dec_get_info(d->handle, &info) == ESP_AUDIO_ERR_OK && info.bits_per_sample == 16 &&
            info.channel > 0) {
            i2s_set_rate(info.sample_rate);
            int frames = (int)(out.decoded_size / (sizeof(int16_t) * info.channel));
            write_pcm((const int16_t *)d->out, frames, info.channel);
        } else {
            atomic_fetch_add(&g_counters.audio_decode_errors, 1);
        }
    }
    return raw.consumed;
#else
    mp3dec_frame_info_t info;
    int samples = mp3dec_decode_frame(d->dec, buf, (int)len, d->pcm, &info);
    record_decode_time((uint32_t)(esp_timer_get_time() - start));
    if (samples > 0) {
        i2s_set_rate((uint32_t)info.hz);
        write_pcm(d->pcm, samples, info.channels);
    } else if (info.frame_bytes > 0) {
        atomic_fetch_add(&g_counters.audio_decode_errors, 1);  // skipped garbage / ID3 / invalid frame
    } else if (eos) {
        return len;  // no complete frame left
    }
    (void)eos;
    return (size_t)info.frame_bytes;
#endif
}

static void audio_task(void *arg)
{
    (void)arg;
    uint8_t *input = heap_caps_malloc(INPUT_BUFFER_BYTES, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
    s_stereo = heap_caps_malloc(PCM_STEREO_SAMPLES * sizeof(int16_t), MALLOC_CAP_INTERNAL | MALLOC_CAP_DMA);
    decoder_t decoder;
    if (!input || !s_stereo || !decoder_open(&decoder)) {
        eval_event("audio", "init_failed_no_memory");
        vTaskDelete(NULL);
        return;
    }
    esp_task_wdt_add(NULL);

    for (;;) {
        esp_task_wdt_reset();
        if (atomic_load(&g_req_sd_release) || !atomic_load(&g_counters.sd_mounted)) {
            atomic_store(&g_audio_released, true);
            atomic_store(&g_counters.audio_playing, false);
            vTaskDelay(pdMS_TO_TICKS(200));
            continue;
        }
        atomic_store(&g_audio_released, false);
        const char *path = atomic_load(&g_play_corrupt) ? SD_MOUNT_POINT "/corrupt.mp3" : CONFIG_P3_MP3_PATH;
        FILE *file = fopen(path, "rb");
        if (!file) {
            atomic_fetch_add(&g_counters.audio_file_errors, 1);
            eval_event("audio", "open_failed path=%s", path);
            vTaskDelay(pdMS_TO_TICKS(1000));
            continue;
        }
        eval_event("audio", "play path=%s", path);
        atomic_store(&g_counters.audio_playing, true);
        decoder_reset(&decoder);
        lead_reset();
        size_t filled = 0;
        bool eof = false;
        while (!atomic_load(&g_req_sd_release)) {
            esp_task_wdt_reset();
            if (!eof && filled + READ_CHUNK_BYTES <= INPUT_BUFFER_BYTES) {
                size_t got = fread(input + filled, 1, READ_CHUNK_BYTES, file);
                if (got == 0) {
                    if (ferror(file)) {
                        atomic_fetch_add(&g_counters.audio_file_errors, 1);
                        eval_event("audio", "read_error");
                    }
                    eof = true;
                }
                filled += got;
            }
            if (filled == 0) {
                break;  // end of file
            }
            size_t used = decoder_feed(&decoder, input, filled, eof);
            if (used > filled) {
                used = filled;
            }
            if (used > 0) {
                memmove(input, input + used, filled - used);
                filled -= used;
            } else if (eof) {
                break;  // trailing bytes that cannot form a frame
            } else if (filled + READ_CHUNK_BYTES > INPUT_BUFFER_BYTES) {
                filled = 0;  // buffer full without progress: drop it
                atomic_fetch_add(&g_counters.audio_decode_errors, 1);
            }
        }
        fclose(file);
        atomic_store(&g_counters.audio_playing, false);
        eval_event("audio", "end_of_file");
    }
}

void audio_player_start(void)
{
    i2s_setup(44100);
#if CONFIG_P3_AUDIO_OUT_TLV320DAC3100
    // The codec PLL runs from BCLK, so I2S is started (sending silence) before the codec init.
    vTaskDelay(pdMS_TO_TICKS(20));
    if (!tlv320_init()) {
        eval_event("codec", "init_failed");
    }
#endif
#if CONFIG_P3_DECODER_ESP_AUDIO_CODEC
    esp_audio_dec_register_default();
    esp_audio_simple_dec_register_default();
#endif
#if CONFIG_IDF_TARGET_ESP32S3
    xTaskCreatePinnedToCore(audio_task, "audio", 12288, NULL, 20, NULL, 1);
#else
    xTaskCreate(audio_task, "audio", 12288, NULL, 20, NULL);
#endif
}

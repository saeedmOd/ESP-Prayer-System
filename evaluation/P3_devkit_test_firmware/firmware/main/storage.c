// SD card mount/unmount (SPI on ESP32-C3; SDMMC 4-bit or SPI on ESP32-S3).
#include <string.h>

#include "driver/sdspi_host.h"
#include "driver/spi_common.h"
#include "esp_vfs_fat.h"
#include "eval.h"
#include "sdmmc_cmd.h"
#if CONFIG_P3_SD_SDMMC
#include "driver/sdmmc_host.h"
#endif

static sdmmc_card_t *s_card;
#if !CONFIG_P3_SD_SDMMC
static bool s_spi_bus_ready;
#endif

bool storage_mount(void)
{
    if (atomic_load(&g_counters.sd_mounted)) {
        return true;
    }
    esp_vfs_fat_sdmmc_mount_config_t mount_config = {
        .format_if_mount_failed = false,
        .max_files = 6,
        .allocation_unit_size = 16 * 1024,
    };
    esp_err_t err;
#if CONFIG_P3_SD_SDMMC
    sdmmc_host_t host = SDMMC_HOST_DEFAULT();
    sdmmc_slot_config_t slot = SDMMC_SLOT_CONFIG_DEFAULT();
    slot.width = 4;
    slot.clk = PIN_SD_CLK;
    slot.cmd = PIN_SD_CMD;
    slot.d0 = PIN_SD_D0;
    slot.d1 = PIN_SD_D1;
    slot.d2 = PIN_SD_D2;
    slot.d3 = PIN_SD_D3;
    slot.flags |= SDMMC_SLOT_FLAG_INTERNAL_PULLUP;
    err = esp_vfs_fat_sdmmc_mount(SD_MOUNT_POINT, &host, &slot, &mount_config, &s_card);
#else
    sdmmc_host_t host = SDSPI_HOST_DEFAULT();
    if (!s_spi_bus_ready) {
        spi_bus_config_t bus = {
            .mosi_io_num = PIN_SD_MOSI,
            .miso_io_num = PIN_SD_MISO,
            .sclk_io_num = PIN_SD_SCK,
            .quadwp_io_num = -1,
            .quadhd_io_num = -1,
            .max_transfer_sz = 4096,
        };
        err = spi_bus_initialize(host.slot, &bus, SDSPI_DEFAULT_DMA);
        if (err != ESP_OK) {
            eval_event("sd", "spi_bus_init_failed err=0x%x", err);
            atomic_fetch_add(&g_counters.sd_mount_failures, 1);
            return false;
        }
        s_spi_bus_ready = true;
    }
    sdspi_device_config_t slot = SDSPI_DEVICE_CONFIG_DEFAULT();
    slot.gpio_cs = PIN_SD_CS;
    slot.host_id = host.slot;
    err = esp_vfs_fat_sdspi_mount(SD_MOUNT_POINT, &host, &slot, &mount_config, &s_card);
#endif
    if (err != ESP_OK) {
        eval_event("sd", "mount_failed err=0x%x", err);
        atomic_fetch_add(&g_counters.sd_mount_failures, 1);
        return false;
    }
    atomic_store(&g_counters.sd_mounted, true);
    eval_event("sd", "mounted name=%s size_mb=%llu", s_card->cid.name,
               ((uint64_t)s_card->csd.capacity) * s_card->csd.sector_size / (1024 * 1024));
    return true;
}

void storage_unmount(void)
{
    if (!atomic_load(&g_counters.sd_mounted)) {
        return;
    }
    atomic_store(&g_counters.sd_mounted, false);
    esp_vfs_fat_sdcard_unmount(SD_MOUNT_POINT, s_card);
    s_card = NULL;
    eval_event("sd", "unmounted");
}

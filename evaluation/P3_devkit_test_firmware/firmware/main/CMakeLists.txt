idf_component_register(
    SRCS "app_main.c" "storage.c" "wifi.c" "audio_player.c" "tlv320dac3100.c"
         "downloader.c" "web.c" "metrics.c" "commands.c"
    INCLUDE_DIRS "." "third_party"
    PRIV_REQUIRES esp_driver_i2s esp_driver_i2c esp_driver_sdspi esp_driver_sdmmc esp_driver_spi
                  esp_driver_uart sdmmc fatfs esp_http_client esp_http_server esp_wifi esp_netif
                  esp_event nvs_flash esp_timer mbedtls esp_app_format esp_system)

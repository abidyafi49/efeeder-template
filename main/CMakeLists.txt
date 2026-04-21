idf_component_register(SRCS "ota_handler.c" "web_server.c" "dns_server.c" "wifi_ap.c" "main.c"
                       PRIV_REQUIRES spi_flash
                       REQUIRES esp_wifi esp_event esp_netif nvs_flash esp_http_server app_update
                       INCLUDE_DIRS ".")

idf_component_register(SRCS "ota_handler.c" "web_server.c" "dns_server.c" "wifi_ap.c" "main.c"
                       PRIV_REQUIRES spi_flash
                       INCLUDE_DIRS "")

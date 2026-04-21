#include "nvs_flash.h"
#include "wifi_ap.h"
#include "web_server.h"
#include "dns_server.h"
#include "esp_netif.h"
#include "esp_event.h"

void app_main(void)
{
    nvs_flash_init();
    esp_netif_init();
    esp_event_loop_create_default();

    wifi_init_softap();

    start_webserver();

    // optional (run as task)
    // xTaskCreate(dns_server_start, "dns", 4096, NULL, 5, NULL);
}
#include "ota_handler.h"
#include "esp_http_server.h"
#include "esp_ota_ops.h"
#include "esp_log.h"

static const char *TAG = "ota";

static esp_err_t ota_post_handler(httpd_req_t *req)
{
    esp_ota_handle_t ota_handle;
    const esp_partition_t *update_partition =
        esp_ota_get_next_update_partition(NULL);

    esp_ota_begin(update_partition, OTA_SIZE_UNKNOWN, &ota_handle);

    char buffer[1024];
    int received;

    while ((received = httpd_req_recv(req, buffer, sizeof(buffer))) > 0) {
        esp_ota_write(ota_handle, buffer, received);
    }

    esp_ota_end(ota_handle);
    esp_ota_set_boot_partition(update_partition);

    httpd_resp_sendstr(req, "Update Success! Rebooting...");

    esp_restart();
    return ESP_OK;
}

void register_ota_handler(httpd_handle_t server)
{
    httpd_uri_t ota = {
        .uri = "/update",
        .method = HTTP_POST,
        .handler = ota_post_handler
    };

    httpd_register_uri_handler(server, &ota);
}
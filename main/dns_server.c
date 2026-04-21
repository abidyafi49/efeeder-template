#include "dns_server.h"
#include "lwip/sockets.h"
#include "esp_log.h"

static const char *TAG = "dns";

void dns_server_start(void)
{
    int sock = socket(AF_INET, SOCK_DGRAM, 0);

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(53),
        .sin_addr.s_addr = INADDR_ANY
    };

    bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));

    while (1) {
        char buffer[512];
        struct sockaddr_in client_addr;
        socklen_t len = sizeof(client_addr);

        int n = recvfrom(sock, buffer, sizeof(buffer), 0,
                         (struct sockaddr *)&client_addr, &len);

        if (n > 0) {
            // simple: echo request (bisa dikembangkan jadi DNS response proper)
            sendto(sock, buffer, n, 0,
                   (struct sockaddr *)&client_addr, len);
        }
    }
}
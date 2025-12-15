#include <zephyr/kernel.h>
#include <zephyr/net/net_if.h>
#include <zephyr/net/wifi_mgmt.h>
#include <zephyr/net/net_event.h>
#include <zephyr/logging/log.h>
#include <zephyr/net/net_ip.h>
#include <zephyr/net/net_if.h>
LOG_MODULE_REGISTER(wifi_app);

#define WIFI_SSID     "POCO_24"
#define WIFI_PASSWORD "12345678"

static struct net_mgmt_event_callback wifi_cb;

static void wifi_event_handler(struct net_mgmt_event_callback *cb,
                               uint64_t mgmt_event,
                               struct net_if *iface)
{
    if (mgmt_event == NET_EVENT_WIFI_CONNECT_RESULT) {
        printk("WiFi connected\n");
    }

    if (mgmt_event == NET_EVENT_IPV4_ADDR_ADD) {
    const struct in_addr *addr;
    char ip[NET_IPV4_ADDR_LEN];

    addr = net_if_ipv4_get_global_addr(iface, NET_ADDR_DHCP);
    if (addr) {
        net_addr_ntop(AF_INET, addr, ip, sizeof(ip));
        printk("IP address assigned: %s\n", ip);
    }
}
}


int main(void)
{
    struct net_if *iface = net_if_get_default();
    struct wifi_connect_req_params params = {0};

    net_mgmt_init_event_callback(&wifi_cb, wifi_event_handler,
        NET_EVENT_WIFI_CONNECT_RESULT |
        NET_EVENT_WIFI_DISCONNECT_RESULT |
        NET_EVENT_IPV4_ADDR_ADD);

    net_mgmt_add_event_callback(&wifi_cb);

    params.ssid = WIFI_SSID;
    params.ssid_length = strlen(WIFI_SSID);
    params.psk = WIFI_PASSWORD;
    params.psk_length = strlen(WIFI_PASSWORD);
    params.security = WIFI_SECURITY_TYPE_PSK;
    params.channel = WIFI_CHANNEL_ANY;

    LOG_INF("Connecting to WiFi...");

    net_mgmt(NET_REQUEST_WIFI_CONNECT, iface,
             &params, sizeof(params));
}

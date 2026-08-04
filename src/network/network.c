#include "network.h"
#include "bsp.h"
#include "log.h"

/*
 * TODO: this is a skeleton, not wired into any board yet -- no board has
 * Ethernet hardware and lwIP isn't vendored. Once both exist:
 *   1. Vendor lwIP into lib/lwip (pinned, like lib/lwrb -- see README).
 *   2. Add a struct netif here. Its .output/.linkoutput should call
 *      bsp_ethernet_transmit_frame().
 *   3. network_on_receive_frame() should wrap data/len in a pbuf and hand
 *      it to the netif's input function.
 *   4. network_poll() should call sys_check_timeouts().
 */

void network_init(void)
{
    uint8_t mac[6];

    bsp_ethernet_init();
    bsp_ethernet_get_mac_address(mac);
    log_printf("network: MAC %02X:%02X:%02X:%02X:%02X:%02X, link %s\r\n", mac[0], mac[1], mac[2], mac[3], mac[4],
               mac[5], bsp_ethernet_link_is_up() ? "up" : "down");
    /* TODO: netif_add(...) once lwIP is vendored. */
}

void network_poll(void)
{
    /* TODO: sys_check_timeouts() once lwIP is vendored. */
}

void network_on_receive_frame(const uint8_t *data, uint16_t len)
{
    (void)data;
    (void)len;
    /* TODO: wrap into a pbuf and hand to the netif's input function. */
}

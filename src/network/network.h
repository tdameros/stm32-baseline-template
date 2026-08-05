/**
 * @file network.h
 * @brief Bridges bsp_ethernet_* to a TCP/IP stack.
 *
 * TODO: skeleton until lwIP is vendored (pin it into lib/lwip, same
 * discipline as lib/lwrb -- see README). Nothing outside this file and
 * network.c needs to change when that happens: src/app and
 * src/network/tcp_server.c only ever call into this header and tcp_server.h.
 */
#ifndef NETWORK_H
#define NETWORK_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief One-time init: brings up the MAC (bsp_ethernet_init()) and will
 * attach lwIP's netif once lwIP is vendored.
 */
void network_init(void);

/**
 * @brief Call periodically from the main loop. Will service lwIP's timers
 * once lwIP is vendored; no-op until then.
 */
void network_poll(void);

/**
 * @brief Board-side notification: one Ethernet frame was received. Call
 * from whatever context the MAC signals completion (IT, DMA complete...).
 * @param data Complete frame; only valid for the duration of this call.
 */
void network_on_receive_frame(const uint8_t *data, uint16_t len);

#ifdef __cplusplus
}
#endif

#endif /* NETWORK_H */

/**
 * @file tcp_server.h
 * @brief The actual "act as a TCP server" logic, on top of src/network.
 *
 * TODO: skeleton until lwIP is vendored (see src/network/network.c). Once it
 * is, implement this against lwIP's raw (callback) API, not sockets: there
 * is no OS here to block a thread on accept()/recv(), and raw matches the
 * async, non-blocking style already used for UART/shell.
 */
#ifndef TCP_SERVER_H
#define TCP_SERVER_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Start listening on port. Call after network_init(). */
void tcp_server_init(uint16_t port);

#ifdef __cplusplus
}
#endif

#endif /* TCP_SERVER_H */

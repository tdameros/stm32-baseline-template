#include "tcp_server.h"
#include "log.h"

void tcp_server_init(uint16_t port)
{
    /*
     * TODO: once lwIP is vendored (see src/network/network.c), replace this
     * with the raw API: tcp_new() / tcp_bind() / tcp_listen(), an accept
     * callback (tcp_accept()) that registers a receive callback per
     * connection (tcp_recv()) to handle incoming data and tcp_write() to
     * reply.
     */
    log_printf("tcp_server: TODO -- listen on port %u once lwIP is vendored\r\n", (unsigned)port);
}

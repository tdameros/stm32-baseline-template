#include "uart_nonblocking.h"
#include "bsp.h"
#include "lwrb/lwrb.h"

static lwrb_t transmit_ring_buffer;
static uint8_t transmit_ring_buffer_data[UART_NONBLOCKING_TRANSMIT_BUFFER_SIZE];
static lwrb_t receive_ring_buffer;
static uint8_t receive_ring_buffer_data[UART_NONBLOCKING_RECEIVE_BUFFER_SIZE];

/* Set for the duration of one bsp_uart_transmit_nonblocking() call; cleared
 * (and the ring buffer skipped by this many bytes) when
 * uart_nonblocking_on_transmit_complete() fires. Only ever touched from:
 * main-loop code while transmit_in_progress is 0, or the transmit-complete
 * callback right after it observes transmit_in_progress is 1 -- so there is
 * no window where both sides write it at once. */
static volatile uint8_t transmit_in_progress;
static size_t transmit_chunk_length;

static void uart_nonblocking_start_transmit_if_idle(void)
{
    if (transmit_in_progress) {
        return;
    }
    size_t available = (size_t)lwrb_get_linear_block_read_length(&transmit_ring_buffer);
    if (available == 0U) {
        return;
    }
    transmit_chunk_length = available;
    transmit_in_progress = 1U;
    bsp_uart_transmit_nonblocking((const uint8_t *)lwrb_get_linear_block_read_address(&transmit_ring_buffer),
                                  (uint16_t)available);
}

void uart_nonblocking_init(void)
{
    lwrb_init(&transmit_ring_buffer, transmit_ring_buffer_data, sizeof(transmit_ring_buffer_data));
    lwrb_init(&receive_ring_buffer, receive_ring_buffer_data, sizeof(receive_ring_buffer_data));
    transmit_in_progress = 0U;
    bsp_uart_receive_start();
}

size_t uart_nonblocking_write(const uint8_t *data, size_t len)
{
    size_t written = (size_t)lwrb_write(&transmit_ring_buffer, data, len);
    uart_nonblocking_start_transmit_if_idle();
    return written;
}

size_t uart_nonblocking_read(uint8_t *data, size_t max_len)
{
    return (size_t)lwrb_read(&receive_ring_buffer, data, max_len);
}

size_t uart_nonblocking_receive_available(void)
{
    return (size_t)lwrb_get_full(&receive_ring_buffer);
}

void uart_nonblocking_on_transmit_complete(void)
{
    lwrb_skip(&transmit_ring_buffer, transmit_chunk_length);
    transmit_in_progress = 0U;
    uart_nonblocking_start_transmit_if_idle();
}

void uart_nonblocking_on_receive_byte(uint8_t byte)
{
    lwrb_write(&receive_ring_buffer, &byte, 1);
}

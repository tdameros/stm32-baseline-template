/**
 * @file uart_nonblocking.h
 * @brief Portable non-blocking, full-duplex UART driver on top of lwrb.
 *
 * Owns one transmit and one receive ring buffer. Bytes queued by
 * uart_nonblocking_write() are drained by the board asynchronously (IT or
 * DMA, board's choice) via bsp_uart_transmit_nonblocking(); bytes pushed by
 * the board's ISR land in the receive ring buffer for uart_nonblocking_read()
 * to pick up from the main loop.
 *
 * Single producer / single consumer on each buffer (main writes the transmit
 * side, ISR consumes it; ISR writes the receive side, main consumes it),
 * which is exactly the concurrency model lwrb is built for -- no extra
 * locking needed.
 */
#ifndef UART_NONBLOCKING_H
#define UART_NONBLOCKING_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifndef UART_NONBLOCKING_TRANSMIT_BUFFER_SIZE
#define UART_NONBLOCKING_TRANSMIT_BUFFER_SIZE 256U
#endif

#ifndef UART_NONBLOCKING_RECEIVE_BUFFER_SIZE
#define UART_NONBLOCKING_RECEIVE_BUFFER_SIZE 128U
#endif

/** @brief One-time init. Must run before any other uart_nonblocking_* call. */
void uart_nonblocking_init(void);

/**
 * @brief Queue bytes for transmission. Never blocks.
 * @return Number of bytes actually queued; less than len if the transmit
 *         ring buffer is full. Caller decides whether to drop or retry the rest.
 */
size_t uart_nonblocking_write(const uint8_t *data, size_t len);

/**
 * @brief Pull already-received bytes out of the receive ring buffer. Never blocks.
 * @return Number of bytes copied into data; 0 if nothing is available.
 */
size_t uart_nonblocking_read(uint8_t *data, size_t max_len);

/** @brief Number of bytes currently available to uart_nonblocking_read(). */
size_t uart_nonblocking_receive_available(void);

/**
 * @brief Board-side notification: the in-flight
 * bsp_uart_transmit_nonblocking() transfer completed. Call from the
 * transmit-complete interrupt/callback.
 */
void uart_nonblocking_on_transmit_complete(void);

/**
 * @brief Board-side notification: one byte was received. Call from the
 * receive interrupt/callback, once per byte.
 */
void uart_nonblocking_on_receive_byte(uint8_t byte);

#ifdef __cplusplus
}
#endif

#endif /* UART_NONBLOCKING_H */

/**
 * @file bsp.h
 * @brief Generic board-support interface implemented by every board in boards/.
 *
 * This header is hand-written and shared across all boards. It must never
 * depend on a vendor HAL header, so that src/app and src/power stay
 * portable across STM32 families.
 */
#ifndef BSP_H
#define BSP_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Suspend the core until the next interrupt (WFI-based sleep).
 *
 * Baseline implementation: Sleep mode only (core clock gated, peripherals
 * and SysTick keep running). Going deeper (Stop/Standby) requires a wake
 * source configured per project and is out of scope of this generic call.
 */
void bsp_enter_low_power(void);

/**
 * @brief Milliseconds elapsed since boot, as maintained by the board's tick source.
 */
uint32_t bsp_get_tick_ms(void);

/**
 * @brief Start a non-blocking transmission on the board's debug UART.
 *
 * Returns immediately; the board must call
 * uart_nonblocking_on_transmit_complete() (see src/uart/uart_nonblocking.h)
 * once the transfer finishes, from whichever context signals completion (IT
 * transmit-complete callback, DMA transmit-complete callback, ...).
 *
 * Never called again for a new chunk until that notification fires, so the
 * implementation does not need to queue or reject overlapping calls.
 *
 * @param data Buffer to transmit. Must stay valid until the completion
 *             notification fires (it is a live view into the caller's ring
 *             buffer, not copied).
 * @param len  Number of bytes to transmit, > 0.
 */
void bsp_uart_transmit_nonblocking(const uint8_t *data, uint16_t len);

/**
 * @brief Arm reception of the next byte on the board's debug UART.
 *
 * Called once by uart_nonblocking_init() to start listening. Boards without
 * receive wired up (no receive pin/IRQ configured) must still provide a
 * (no-op) implementation so the app layer stays portable.
 *
 * The board must call uart_nonblocking_on_receive_byte() (see
 * src/uart/uart_nonblocking.h) for each byte received, and is responsible
 * for re-arming its own reception after each byte (this call only kicks off
 * the first one).
 */
void bsp_uart_receive_start(void);

#ifdef __cplusplus
}
#endif

#endif /* BSP_H */

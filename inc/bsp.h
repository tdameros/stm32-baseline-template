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
 * @brief Blocking debug print on whatever the board uses as a debug UART.
 *
 * Boards without a debug UART configured must still provide a (no-op)
 * implementation so the app layer stays portable.
 *
 * @param msg Null-terminated string, not retained after the call returns.
 */
void bsp_debug_print(const char *msg);

#ifdef __cplusplus
}
#endif

#endif /* BSP_H */

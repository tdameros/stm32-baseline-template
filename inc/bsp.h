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

#include <stdbool.h>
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

/**
 * @brief Turn the board's status LED on or off.
 */
void bsp_led_status_set(bool on);

/**
 * @brief Arm the user button's edge interrupt.
 *
 * Called once by button_user_init() (see src/button/button.h). The board
 * must call button_user_on_edge() on every raw edge (falling edge only, if
 * the button is active-low, which is the usual case) from its EXTI
 * callback; button.c does the debouncing, not the board.
 */
void bsp_button_user_start(void);

/**
 * @brief Outcome of an I2C transaction.
 */
typedef enum {
    BSP_I2C_OK = 0,
    BSP_I2C_ERROR,
    BSP_I2C_TIMEOUT,
} bsp_i2c_status_t;

/**
 * @brief Width of a device's internal memory/register address, in bytes.
 *
 * Small devices (most sensors, small EEPROMs) address registers with a
 * single byte; larger EEPROMs (typically > 2 Kbit) need two.
 */
typedef enum {
    BSP_I2C_MEMORY_ADDRESS_SIZE_8BIT = 0,
    BSP_I2C_MEMORY_ADDRESS_SIZE_16BIT,
} bsp_i2c_memory_address_size_t;

/**
 * @brief Raw I2C write/read, no register addressing (rarely needed directly --
 * most devices should go through bsp_i2c_memory_write/read below).
 *
 * @param device_address 8-bit address, i.e. the 7-bit device address already
 *                        shifted left by one (matches ST HAL's convention).
 */
bsp_i2c_status_t bsp_i2c_write(uint8_t device_address, const uint8_t *data, uint16_t len);
bsp_i2c_status_t bsp_i2c_read(uint8_t device_address, uint8_t *data, uint16_t len);

/**
 * @brief Write/read at a device-internal memory/register address (the pattern
 * almost every I2C sensor and EEPROM uses: write the address, then
 * transfer the data).
 *
 * @param device_address 8-bit address, see bsp_i2c_write().
 */
bsp_i2c_status_t bsp_i2c_memory_write(uint8_t device_address, uint16_t memory_address,
                                       bsp_i2c_memory_address_size_t memory_address_size, const uint8_t *data,
                                       uint16_t len);
bsp_i2c_status_t bsp_i2c_memory_read(uint8_t device_address, uint16_t memory_address,
                                      bsp_i2c_memory_address_size_t memory_address_size, uint8_t *data,
                                      uint16_t len);

/**
 * @brief Bring up the Ethernet MAC + PHY. Called once, before any other
 * bsp_ethernet_* call.
 */
void bsp_ethernet_init(void);

/**
 * @brief True once the PHY reports a physical link (cable plugged in, negotiated).
 */
bool bsp_ethernet_link_is_up(void);

/**
 * @brief Read this board's MAC address into mac[6].
 */
void bsp_ethernet_get_mac_address(uint8_t mac[6]);

/**
 * @brief Send one complete Ethernet frame (destination MAC .. payload).
 *
 * May take a little while (typical MAC DMA descriptor rings free up in
 * microseconds) but must not block indefinitely: drop and return on a full
 * descriptor ring rather than stall the caller.
 *
 * Received frames go the other way via network_on_receive_frame() (see
 * src/network/network.h) -- the board calls that, it isn't declared here,
 * same as uart_nonblocking_on_receive_byte() for the UART.
 */
void bsp_ethernet_transmit_frame(const uint8_t *data, uint16_t len);

#ifdef __cplusplus
}
#endif

#endif /* BSP_H */

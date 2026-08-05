/**
 * @file bsp_nucleo_f401re.c
 * @brief Implements inc/bsp.h for the Nucleo-F401RE using the CubeMX-generated
 *        HAL in Inc/ and Src/. This file is hand-written and lives outside
 *        Inc/Src so CubeMX regeneration never touches it.
 *
 * UART is IT-driven (HAL_UART_Transmit_IT / HAL_UART_Receive_IT), not DMA:
 * simplest option that needs only the USART2 global interrupt enabled in
 * CubeMX, no DMA stream to allocate. Requires NVIC.USART2_IRQn enabled in
 * the .ioc (see README) so CubeMX generates the USART2_IRQHandler in
 * stm32f4xx_it.c that calls HAL_UART_IRQHandler(&huart2) -- without it,
 * these callbacks never fire and uart_nonblocking never drains/fills past
 * 1 byte.
 *
 * LED/button/I2C need the following added in CubeMX before this file builds
 * (none of it exists in the .ioc yet -- see README):
 * - PA5 (already a GPIO_Output here): give it the User Label "LD2" so CubeMX
 *   generates LD2_Pin/LD2_GPIO_Port in main.h.
 * - PC13: GPIO_EXTI13, User Label "B1", pull-up, trigger on falling edge.
 *   Enable NVIC.EXTI15_10_IRQn so HAL_GPIO_EXTI_Callback() below actually fires.
 * - I2C1 (PB6/PB7 on this board): enable the peripheral (default 100 kHz is
 *   fine to start). Generates the hi2c1 handle used below.
 */
#include "bsp.h"
#include "button.h"
#include "main.h"
#include "stm32f4xx_hal.h"
#include "uart_nonblocking.h"

/* Defined in Src/main.c (CubeMX-generated, USART2/I2C1 configured via the .ioc). */
extern UART_HandleTypeDef huart2;
extern I2C_HandleTypeDef hi2c1;

#define BSP_I2C_TIMEOUT_MS 100U

/* Target of the single-byte, continuously re-armed receive. Only ever
 * touched from USART2 ISR context (bsp_uart_receive_start's initial arm
 * happens before that interrupt is enabled), so no volatile/locking needed. */
static uint8_t received_byte;

void bsp_enter_low_power(void)
{
    /* Sleep mode: core clock gated, SysTick and peripherals keep running.
     * Wakes on the next SysTick interrupt (1 ms) or any other enabled IRQ. */
    __WFI();
}

uint32_t bsp_get_tick_ms(void)
{
    return HAL_GetTick();
}

void bsp_uart_transmit_nonblocking(const uint8_t *data, uint16_t len)
{
    HAL_UART_Transmit_IT(&huart2, (uint8_t *)data, len);
}

void bsp_uart_receive_start(void)
{
    HAL_UART_Receive_IT(&huart2, &received_byte, 1);
}

void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART2) {
        uart_nonblocking_on_transmit_complete();
    }
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART2) {
        uart_nonblocking_on_receive_byte(received_byte);
        HAL_UART_Receive_IT(&huart2, &received_byte, 1);
    }
}

void bsp_led_status_set(bool on)
{
    HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, on ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

void bsp_button_user_start(void)
{
    /* Nothing to arm here: CubeMX's MX_GPIO_Init() already configured PC13
     * as GPIO_EXTI13 and enabled NVIC.EXTI15_10_IRQn, so the interrupt is
     * live as soon as the board boots. */
}

void HAL_GPIO_EXTI_Callback(uint16_t gpio_pin)
{
    if (gpio_pin == B1_Pin) {
        button_user_on_edge();
    }
}

static bsp_i2c_status_t bsp_i2c_status_from_hal(HAL_StatusTypeDef status)
{
    switch (status) {
    case HAL_OK:
        return BSP_I2C_OK;
    case HAL_TIMEOUT:
        return BSP_I2C_TIMEOUT;
    default:
        return BSP_I2C_ERROR;
    }
}

static uint16_t bsp_i2c_memory_address_size_to_hal(bsp_i2c_memory_address_size_t memory_address_size)
{
    return (memory_address_size == BSP_I2C_MEMORY_ADDRESS_SIZE_16BIT) ? I2C_MEMADD_SIZE_16BIT : I2C_MEMADD_SIZE_8BIT;
}

bsp_i2c_status_t bsp_i2c_write(uint8_t device_address, const uint8_t *data, uint16_t len)
{
    return bsp_i2c_status_from_hal(
        HAL_I2C_Master_Transmit(&hi2c1, device_address, (uint8_t *)data, len, BSP_I2C_TIMEOUT_MS));
}

bsp_i2c_status_t bsp_i2c_read(uint8_t device_address, uint8_t *data, uint16_t len)
{
    return bsp_i2c_status_from_hal(HAL_I2C_Master_Receive(&hi2c1, device_address, data, len, BSP_I2C_TIMEOUT_MS));
}

bsp_i2c_status_t bsp_i2c_memory_write(uint8_t device_address, uint16_t memory_address,
                                       bsp_i2c_memory_address_size_t memory_address_size, const uint8_t *data,
                                       uint16_t len)
{
    return bsp_i2c_status_from_hal(HAL_I2C_Mem_Write(&hi2c1, device_address, memory_address,
                                                      bsp_i2c_memory_address_size_to_hal(memory_address_size),
                                                      (uint8_t *)data, len, BSP_I2C_TIMEOUT_MS));
}

bsp_i2c_status_t bsp_i2c_memory_read(uint8_t device_address, uint16_t memory_address,
                                     bsp_i2c_memory_address_size_t memory_address_size, uint8_t *data, uint16_t len)
{
    return bsp_i2c_status_from_hal(HAL_I2C_Mem_Read(&hi2c1, device_address, memory_address,
                                                     bsp_i2c_memory_address_size_to_hal(memory_address_size), data,
                                                     len, BSP_I2C_TIMEOUT_MS));
}

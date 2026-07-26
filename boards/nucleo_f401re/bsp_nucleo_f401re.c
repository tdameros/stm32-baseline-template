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
 */
#include "bsp_nucleo_f401re.h"
#include "bsp.h"
#include "stm32f4xx_hal.h"
#include "uart_nonblocking.h"

/* Defined in Src/main.c (CubeMX-generated, USART2 configured via the .ioc). */
extern UART_HandleTypeDef huart2;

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

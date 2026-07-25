/**
 * @file bsp_nucleo_f401re.c
 * @brief Implements inc/bsp.h for the Nucleo-F401RE using the CubeMX-generated
 *        HAL in Inc/ and Src/. This file is hand-written and lives outside
 *        Inc/Src so CubeMX regeneration never touches it.
 */
#include <string.h>

#include "bsp_nucleo_f401re.h"
#include "bsp.h"
#include "stm32f4xx_hal.h"

/* Defined in Src/main.c (CubeMX-generated, USART2 configured via the .ioc). */
extern UART_HandleTypeDef huart2;

#define BSP_DEBUG_UART_TIMEOUT_MS 100U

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

void bsp_debug_print(const char *msg)
{
    HAL_UART_Transmit(&huart2, (const uint8_t *)msg, (uint16_t)strlen(msg), BSP_DEBUG_UART_TIMEOUT_MS);
}

/**
 * @file bsp_stub.h
 * @brief Test-only control knob for bsp_stub.c's bsp_get_tick_ms().
 */
#ifndef TESTS_BSP_STUB_H
#define TESTS_BSP_STUB_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Makes the next bsp_get_tick_ms() call return ms, instead of a real clock. */
void bsp_stub_set_tick_ms(uint32_t ms);

#ifdef __cplusplus
}
#endif

#endif /* TESTS_BSP_STUB_H */

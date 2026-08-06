/**
 * @file bsp_stub.c
 * @brief Minimal inc/bsp.h stand-in for native unit tests: only the
 *        functions actually linked by the modules under test, controllable
 *        from the test itself instead of driven by real hardware/time.
 *
 * Add a function here only when a new module under test needs it -- this
 * file is not meant to become a full bsp.h implementation like the boards.
 */
#include "bsp.h"
#include "bsp_stub.h"

static uint32_t fake_tick_ms;

void bsp_stub_set_tick_ms(uint32_t ms)
{
    fake_tick_ms = ms;
}

uint32_t bsp_get_tick_ms(void)
{
    return fake_tick_ms;
}

void bsp_button_user_start(void)
{
}

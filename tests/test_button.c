#include "utest.h"
#include "button.h"
#include "bsp_stub.h"

UTEST(button, first_edge_registers_a_press)
{
    bsp_stub_set_tick_ms(1000U);
    button_user_init();

    button_user_on_edge();

    ASSERT_TRUE(button_user_was_pressed());
}

UTEST(button, edge_within_debounce_window_is_ignored)
{
    bsp_stub_set_tick_ms(1000U);
    button_user_init();
    button_user_on_edge();
    ASSERT_TRUE(button_user_was_pressed());

    bsp_stub_set_tick_ms(1000U + BUTTON_USER_DEBOUNCE_MS - 1U);
    button_user_on_edge();

    ASSERT_FALSE(button_user_was_pressed());
}

UTEST(button, edge_after_debounce_window_registers_again)
{
    bsp_stub_set_tick_ms(1000U);
    button_user_init();
    button_user_on_edge();
    ASSERT_TRUE(button_user_was_pressed());

    bsp_stub_set_tick_ms(1000U + BUTTON_USER_DEBOUNCE_MS);
    button_user_on_edge();

    ASSERT_TRUE(button_user_was_pressed());
}

UTEST(button, was_pressed_clears_the_flag)
{
    bsp_stub_set_tick_ms(1000U);
    button_user_init();
    button_user_on_edge();
    ASSERT_TRUE(button_user_was_pressed());

    ASSERT_FALSE(button_user_was_pressed());
}

UTEST_MAIN();

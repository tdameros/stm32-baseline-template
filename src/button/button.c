#include "button.h"
#include "bsp.h"

static volatile uint32_t last_edge_tick_ms;
static volatile bool pressed_flag;

void button_user_init(void)
{
    last_edge_tick_ms = 0U;
    pressed_flag = false;
    bsp_button_user_start();
}

void button_user_on_edge(void)
{
    uint32_t now_ms = bsp_get_tick_ms();

    if ((now_ms - last_edge_tick_ms) >= BUTTON_USER_DEBOUNCE_MS) {
        pressed_flag = true;
    }
    last_edge_tick_ms = now_ms;
}

bool button_user_was_pressed(void)
{
    bool was_pressed = pressed_flag;

    pressed_flag = false;
    return was_pressed;
}

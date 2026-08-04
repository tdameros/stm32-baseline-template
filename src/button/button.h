/**
 * @file button.h
 * @brief Portable debounced user button, on top of bsp_button_user_start()/on_edge().
 */
#ifndef BUTTON_H
#define BUTTON_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifndef BUTTON_USER_DEBOUNCE_MS
#define BUTTON_USER_DEBOUNCE_MS 50U
#endif

/** @brief One-time init. Arms the button interrupt via bsp_button_user_start(). */
void button_user_init(void);

/**
 * @brief True once per debounced press, then clears itself. Call from the main loop.
 */
bool button_user_was_pressed(void);

/**
 * @brief Board-side notification: a raw edge fired. Call from the button's
 * EXTI callback; this function debounces and never blocks.
 */
void button_user_on_edge(void);

#ifdef __cplusplus
}
#endif

#endif /* BUTTON_H */

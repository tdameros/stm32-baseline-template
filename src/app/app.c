#include "app.h"
#include "bsp.h"
#include "button.h"
#include "log.h"
#include "low_power.h"
#include "shell.h"
#include "uart_nonblocking.h"

static bool led_status_on;

void app_init(void)
{
    uart_nonblocking_init();
    log_init();
    log_printf("boot\r\n");
    shell_init();
    button_user_init();
}

void app_run(void)
{
    shell_poll();

    if (button_user_was_pressed()) {
        led_status_on = !led_status_on;
        bsp_led_status_set(led_status_on);
        log_printf("button: pressed, LED %s\r\n", led_status_on ? "on" : "off");
    }

    low_power_idle();
}

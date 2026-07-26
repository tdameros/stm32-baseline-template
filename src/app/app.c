#include "app.h"
#include "log.h"
#include "low_power.h"
#include "shell.h"
#include "uart_nonblocking.h"

void app_init(void)
{
    uart_nonblocking_init();
    log_init();
    log_printf("boot\r\n");
    shell_init();
}

void app_run(void)
{
    shell_poll();
    low_power_idle();
}

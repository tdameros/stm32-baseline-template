#include "app.h"
#include "log.h"
#include "low_power.h"
#include "uart_nonblocking.h"

void app_init(void)
{
    uart_nonblocking_init();
    log_init();
    log_printf("boot\r\n");
}

void app_run(void)
{
    low_power_idle();
}

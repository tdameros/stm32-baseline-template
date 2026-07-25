#include "app.h"
#include "bsp.h"
#include "low_power.h"

void app_init(void)
{
    bsp_debug_print("boot\r\n");
}

void app_run(void)
{
    low_power_idle();
}

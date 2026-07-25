#include "low_power.h"
#include "bsp.h"

void low_power_idle(void)
{
    bsp_enter_low_power();
}

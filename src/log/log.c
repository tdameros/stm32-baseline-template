#include "log.h"
#include "uart_nonblocking.h"
#include "lwprintf/lwprintf.h"
#include <stdarg.h>
#include <stdint.h>

static int log_out_fn(int ch, lwprintf_t *lwobj)
{
    (void)lwobj;
    if (ch != '\0') {
        uint8_t byte = (uint8_t)ch;
        uart_nonblocking_write(&byte, 1);
    }
    return ch;
}

void log_init(void)
{
    lwprintf_init(log_out_fn);
}

int log_printf(const char *fmt, ...)
{
    va_list args;
    int ret;

    va_start(args, fmt);
    ret = lwprintf_vprintf(fmt, args);
    va_end(args);
    return ret;
}

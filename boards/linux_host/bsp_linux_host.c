/**
 * @file bsp_linux_host.c
 * @brief Implements inc/bsp.h on a Linux host, for dev/test without hardware.
 *
 * There is no CubeMX export for this "board" -- no MCU, so nothing to
 * generate. This file is the entire board.
 *
 * UART: fd 1 (stdout) for transmit, a background thread reading fd 0 (stdin)
 * byte-by-byte for receive (a host has no UART-RX-interrupt equivalent, so a
 * thread stands in for it). stdin is left in the terminal's normal line-
 * buffered mode, so input only reaches the shell after Enter -- fine for
 * basic testing, but microrl's live echo/history features need raw mode
 * (termios) to work properly; add that if you need full parity.
 *
 * LED: printed to stderr (fd 2), so it never interleaves with the UART's
 * fd 1 stream (that one is the actual debug console/shell).
 *
 * Button: SIGUSR1 simulates a press -- `kill -USR1 <pid>` (pid printed at
 * startup). The handler only calls button_user_on_edge(), which just reads
 * a clock and sets a volatile flag -- both signal-safe.
 *
 * I2C: Linux i2c-dev (/dev/i2c-1 by default, see BSP_I2C_DEVICE_PATH). Needs
 * a real I2C adapter (e.g. Raspberry Pi, or a USB-I2C bridge) to do
 * anything; without one every call returns BSP_I2C_ERROR. Compiled out
 * (falls back to that same "always errors" stub) on non-Linux hosts, so
 * this file still builds elsewhere -- only this board's usefulness is
 * Linux-specific, not the whole template.
 */
#include "bsp.h"
#include "button.h"
#include "uart_nonblocking.h"

#include <pthread.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#ifdef __linux__
#include <fcntl.h>
#include <linux/i2c-dev.h>
#include <linux/i2c.h>
#include <sys/ioctl.h>
#endif

#ifndef BSP_I2C_DEVICE_PATH
#define BSP_I2C_DEVICE_PATH "/dev/i2c-1"
#endif

/* ---- System ---- */

void bsp_enter_low_power(void)
{
    /* No real sleep states on a host; just avoid busy-spinning the loop. */
    usleep(1000);
}

uint32_t bsp_get_tick_ms(void)
{
    struct timespec ts;

    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint32_t)((uint64_t)ts.tv_sec * 1000U + (uint64_t)ts.tv_nsec / 1000000U);
}

/* ---- UART ---- */

void bsp_uart_transmit_nonblocking(const uint8_t *data, uint16_t len)
{
    /* write() to a terminal/pipe is effectively synchronous from our side,
     * so there is no real "in flight" state to track: complete immediately. */
    ssize_t written = write(STDOUT_FILENO, data, len);

    (void)written;
    uart_nonblocking_on_transmit_complete();
}

static void *bsp_uart_receive_thread(void *unused_arg)
{
    uint8_t byte;

    (void)unused_arg;
    for (;;) {
        ssize_t received = read(STDIN_FILENO, &byte, 1);

        if (received == 1) {
            uart_nonblocking_on_receive_byte(byte);
        } else if (received <= 0) {
            break; /* stdin closed */
        }
    }
    return NULL;
}

void bsp_uart_receive_start(void)
{
    static pthread_t receive_thread;

    pthread_create(&receive_thread, NULL, bsp_uart_receive_thread, NULL);
    pthread_detach(receive_thread);
}

/* ---- LED ---- */

void bsp_led_status_set(bool on)
{
    /* stderr, not stdout: stdout is the UART/shell console (see file header). */
    fprintf(stderr, "[led] status %s\n", on ? "on" : "off");
}

/* ---- Button ---- */

static void bsp_button_user_signal_handler(int signal_number)
{
    (void)signal_number;
    button_user_on_edge();
}

void bsp_button_user_start(void)
{
    struct sigaction action;

    memset(&action, 0, sizeof(action));
    action.sa_handler = bsp_button_user_signal_handler;
    sigaction(SIGUSR1, &action, NULL);
    fprintf(stderr, "[button] press simulated with: kill -USR1 %d\n", (int)getpid());
}

/* ---- I2C ---- */

#ifdef __linux__

static int bsp_i2c_fd(void)
{
    static int fd = -1;

    if (fd < 0) {
        fd = open(BSP_I2C_DEVICE_PATH, O_RDWR);
    }
    return fd;
}

bsp_i2c_status_t bsp_i2c_write(uint8_t device_address, const uint8_t *data, uint16_t len)
{
    int fd = bsp_i2c_fd();

    if (fd < 0 || ioctl(fd, I2C_SLAVE, device_address >> 1) < 0) {
        return BSP_I2C_ERROR;
    }
    return (write(fd, data, len) == (ssize_t)len) ? BSP_I2C_OK : BSP_I2C_ERROR;
}

bsp_i2c_status_t bsp_i2c_read(uint8_t device_address, uint8_t *data, uint16_t len)
{
    int fd = bsp_i2c_fd();

    if (fd < 0 || ioctl(fd, I2C_SLAVE, device_address >> 1) < 0) {
        return BSP_I2C_ERROR;
    }
    return (read(fd, data, len) == (ssize_t)len) ? BSP_I2C_OK : BSP_I2C_ERROR;
}

bsp_i2c_status_t bsp_i2c_memory_write(uint8_t device_address, uint16_t memory_address,
                                      bsp_i2c_memory_address_size_t memory_address_size, const uint8_t *data,
                                      uint16_t len)
{
    int fd = bsp_i2c_fd();
    uint8_t address_len = (memory_address_size == BSP_I2C_MEMORY_ADDRESS_SIZE_16BIT) ? 2U : 1U;
    uint8_t buffer[2 + 256]; /* address bytes + payload; bump if a project needs bigger single writes */

    if (fd < 0 || len > sizeof(buffer) - address_len || ioctl(fd, I2C_SLAVE, device_address >> 1) < 0) {
        return BSP_I2C_ERROR;
    }

    if (address_len == 2U) {
        buffer[0] = (uint8_t)(memory_address >> 8);
        buffer[1] = (uint8_t)(memory_address & 0xFFU);
    } else {
        buffer[0] = (uint8_t)(memory_address & 0xFFU);
    }
    memcpy(&buffer[address_len], data, len);

    return (write(fd, buffer, (size_t)(address_len + len)) == (ssize_t)(address_len + len)) ? BSP_I2C_OK
                                                                                              : BSP_I2C_ERROR;
}

bsp_i2c_status_t bsp_i2c_memory_read(uint8_t device_address, uint16_t memory_address,
                                     bsp_i2c_memory_address_size_t memory_address_size, uint8_t *data, uint16_t len)
{
    int fd = bsp_i2c_fd();
    uint8_t address_bytes[2];
    uint8_t address_len = (memory_address_size == BSP_I2C_MEMORY_ADDRESS_SIZE_16BIT) ? 2U : 1U;
    struct i2c_msg messages[2];
    struct i2c_rdwr_ioctl_data transfer;

    if (fd < 0) {
        return BSP_I2C_ERROR;
    }

    if (address_len == 2U) {
        address_bytes[0] = (uint8_t)(memory_address >> 8);
        address_bytes[1] = (uint8_t)(memory_address & 0xFFU);
    } else {
        address_bytes[0] = (uint8_t)(memory_address & 0xFFU);
    }

    messages[0].addr = (uint16_t)(device_address >> 1);
    messages[0].flags = 0;
    messages[0].len = address_len;
    messages[0].buf = address_bytes;

    messages[1].addr = (uint16_t)(device_address >> 1);
    messages[1].flags = I2C_M_RD;
    messages[1].len = len;
    messages[1].buf = data;

    transfer.msgs = messages;
    transfer.nmsgs = 2U;

    return (ioctl(fd, I2C_RDWR, &transfer) >= 0) ? BSP_I2C_OK : BSP_I2C_ERROR;
}

#else /* !__linux__: no i2c-dev available, stub so the template still builds */

bsp_i2c_status_t bsp_i2c_write(uint8_t device_address, const uint8_t *data, uint16_t len)
{
    (void)device_address;
    (void)data;
    (void)len;
    return BSP_I2C_ERROR;
}

bsp_i2c_status_t bsp_i2c_read(uint8_t device_address, uint8_t *data, uint16_t len)
{
    (void)device_address;
    (void)data;
    (void)len;
    return BSP_I2C_ERROR;
}

bsp_i2c_status_t bsp_i2c_memory_write(uint8_t device_address, uint16_t memory_address,
                                      bsp_i2c_memory_address_size_t memory_address_size, const uint8_t *data,
                                      uint16_t len)
{
    (void)device_address;
    (void)memory_address;
    (void)memory_address_size;
    (void)data;
    (void)len;
    return BSP_I2C_ERROR;
}

bsp_i2c_status_t bsp_i2c_memory_read(uint8_t device_address, uint16_t memory_address,
                                     bsp_i2c_memory_address_size_t memory_address_size, uint8_t *data, uint16_t len)
{
    (void)device_address;
    (void)memory_address;
    (void)memory_address_size;
    (void)data;
    (void)len;
    return BSP_I2C_ERROR;
}

#endif /* __linux__ */

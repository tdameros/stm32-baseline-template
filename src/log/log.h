/**
 * @file log.h
 * @brief Portable, non-blocking debug logging: lwprintf formatting on top of
 *        uart_nonblocking (see src/uart/uart_nonblocking.h). Never blocks the
 *        caller -- bytes that don't fit in the TX ring buffer are silently
 *        dropped.
 */
#ifndef LOG_H
#define LOG_H

#ifdef __cplusplus
extern "C" {
#endif

/** @brief One-time init. Call after uart_nonblocking_init(). */
void log_init(void);

/**
 * @brief printf-style formatted log line, non-blocking.
 *
 * Formats directly into the UART TX ring buffer one character at a time; if
 * the buffer is full mid-format the remaining characters are dropped (no
 * blocking, no dynamic allocation).
 */
int log_printf(const char *fmt, ...);

#ifdef __cplusplus
}
#endif

#endif /* LOG_H */

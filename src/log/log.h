/**
 * @file log.h
 * @brief Portable, non-blocking debug logging: lwprintf formatting on top of
 *        uart_nonblocking (see src/uart/uart_nonblocking.h). Never blocks the
 *        caller -- bytes that don't fit in the TX ring buffer are silently
 *        dropped.
 *
 * LOG_ERROR/WARN/INFO/DEBUG come from lib/log (log_levels.h), a
 * project-agnostic lib with no transport dependency, meant to be reused
 * as-is across projects. log_printf() below is this project's sink --
 * necessarily project-specific, since it depends on the actual transport --
 * and is also usable unguarded for output that isn't a leveled diagnostic
 * (e.g. shell command responses).
 */
#ifndef LOG_H
#define LOG_H

#include "log_levels.h"

#ifdef __cplusplus
extern "C" {
#endif

/** @brief One-time init. Call after uart_nonblocking_init(). */
void log_init(void);

/**
 * @brief printf-style formatted log line, non-blocking. Also the sink used
 * by LOG_ERROR/WARN/INFO/DEBUG (see log_levels.h).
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

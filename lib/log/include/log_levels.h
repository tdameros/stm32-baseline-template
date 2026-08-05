/**
 * @file log_levels.h
 * @brief Compile-time-gated log level macros. Generic on purpose: no
 *        dependency on any transport (UART, USB, RTT...), so this file is
 *        meant to be copied as-is into other projects.
 *
 * Each project provides the actual sink: a printf-style function, named
 * log_printf by default, matching:
 *     int log_printf(const char *fmt, ...);
 * Point LOG_SINK at a different name if that project's sink is called
 * something else.
 *
 * LOG_ERROR/WARN/INFO/DEBUG(...) below the configured LOG_LEVEL expand to
 * nothing -- not even their format string -- so disabled levels cost zero
 * flash. Set LOG_LEVEL as a compile definition (e.g.
 * -DLOG_LEVEL=LOG_LEVEL_DEBUG); defaults to LOG_LEVEL_INFO if unset.
 */
#ifndef LOG_LEVELS_H
#define LOG_LEVELS_H

#ifdef __cplusplus
extern "C" {
#endif

#define LOG_LEVEL_NONE 0
#define LOG_LEVEL_ERROR 1
#define LOG_LEVEL_WARN 2
#define LOG_LEVEL_INFO 3
#define LOG_LEVEL_DEBUG 4

#ifndef LOG_LEVEL
#define LOG_LEVEL LOG_LEVEL_INFO
#endif

#ifndef LOG_SINK
#define LOG_SINK log_printf
#endif

#if LOG_LEVEL >= LOG_LEVEL_ERROR
#define LOG_ERROR(fmt, ...) LOG_SINK("[E] " fmt, ##__VA_ARGS__)
#else
#define LOG_ERROR(fmt, ...) ((void)0)
#endif

#if LOG_LEVEL >= LOG_LEVEL_WARN
#define LOG_WARN(fmt, ...) LOG_SINK("[W] " fmt, ##__VA_ARGS__)
#else
#define LOG_WARN(fmt, ...) ((void)0)
#endif

#if LOG_LEVEL >= LOG_LEVEL_INFO
#define LOG_INFO(fmt, ...) LOG_SINK("[I] " fmt, ##__VA_ARGS__)
#else
#define LOG_INFO(fmt, ...) ((void)0)
#endif

#if LOG_LEVEL >= LOG_LEVEL_DEBUG
#define LOG_DEBUG(fmt, ...) LOG_SINK("[D] " fmt, ##__VA_ARGS__)
#else
#define LOG_DEBUG(fmt, ...) ((void)0)
#endif

#ifdef __cplusplus
}
#endif

#endif /* LOG_LEVELS_H */

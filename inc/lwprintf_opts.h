/**
 * @file lwprintf_opts.h
 * @brief Project-wide lwprintf configuration.
 *
 * Picked up automatically by lib/lwprintf/include/lwprintf/lwprintf_opt.h.
 * Every option not set here falls back to the upstream default; see
 * lib/lwprintf/include/lwprintf/lwprintf_opts_template.h for the full list.
 *
 * Float/engineering/long-long support is off by default: dtoa-style
 * float-to-string conversion pulls in a non-trivial amount of flash that
 * a debug logger rarely needs. Turn them back on per-project if a board
 * actually prints floats.
 */
#ifndef LWPRINTF_OPTS_HDR_H
#define LWPRINTF_OPTS_HDR_H

#define LWPRINTF_CFG_OS                     0
#define LWPRINTF_CFG_SUPPORT_LONG_LONG      0
#define LWPRINTF_CFG_SUPPORT_TYPE_FLOAT     0
#define LWPRINTF_CFG_SUPPORT_TYPE_ENGINEERING 0
#define LWPRINTF_CFG_ENABLE_SHORTNAMES      0
#define LWPRINTF_CFG_ENABLE_STD_NAMES       0

#endif /* LWPRINTF_OPTS_HDR_H */

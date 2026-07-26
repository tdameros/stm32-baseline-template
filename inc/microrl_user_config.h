/**
 * @file microrl_user_config.h
 * @brief Project-wide microrl configuration.
 *
 * Picked up automatically by lib/microrl/include/microrl/microrl_config.h.
 * Every option not set here falls back to the upstream default; see
 * lib/microrl/include/microrl/microrl_config.h for the full list.
 *
 * MICRORL_CFG_USE_ECHO_OFF is not optional here: microsh's console
 * sessions (src/shell) call microrl_set_echo() to mask password input,
 * which only exists when this is enabled -- leaving it off fails the build
 * as soon as MICROSH_CFG_CONSOLE_SESSIONS is on.
 */
#ifndef MICRORL_HDR_USER_CONFIG_H
#define MICRORL_HDR_USER_CONFIG_H

#define MICRORL_CFG_USE_ECHO_OFF 1

#endif /* MICRORL_HDR_USER_CONFIG_H */

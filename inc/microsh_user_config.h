/**
 * @file microsh_user_config.h
 * @brief Project-wide microsh configuration.
 *
 * Picked up automatically by lib/microsh/include/microsh/microsh_config.h.
 * Every option not set here falls back to the upstream default; see
 * lib/microsh/include/microsh/microsh_config.h for the full list
 * (MICROSH_CFG_HASHED_PASSWORDS and MICROSH_CFG_PASSWD_CMD default to
 * enabled already, so they are not repeated here).
 */
#ifndef MICROSH_HDR_USER_CONFIG_H
#define MICROSH_HDR_USER_CONFIG_H

/* Off by default upstream; this template's shell (src/shell) uses it. */
#define MICROSH_CFG_CONSOLE_SESSIONS 1

/* Matches the number of demo accounts in src/shell/shell.c; raise if you
 * add more. */
#define MICROSH_CFG_MAX_CREDENTIALS 2

#endif /* MICROSH_HDR_USER_CONFIG_H */

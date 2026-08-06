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

/* Matches the number of accounts in src/shell/shell.c's credentials[]; keep
 * in sync -- lib/microsh loops over this full array size (not the count
 * actually populated), so a stale, too-large value leaves unused slots
 * zero-initialized (NULL username) and crashes on the first username
 * comparison that reaches one (e.g. typing 'login' as a password, then
 * 'login <anything>': the segfault is strcmp() against that NULL). */
#define MICROSH_CFG_MAX_CREDENTIALS 1

#endif /* MICROSH_HDR_USER_CONFIG_H */

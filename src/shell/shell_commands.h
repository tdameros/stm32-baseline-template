/**
 * @file shell_commands.h
 * @brief Registration points for this template's shell commands.
 */
#ifndef SHELL_COMMANDS_H
#define SHELL_COMMANDS_H

#include "microsh.h"

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Register commands usable without logging in (help, version). Call once from shell_init(). */
void shell_commands_register_public(microsh_t *msh);

/**
 * @brief Register commands that require a logged-in session (echo, logout).
 *
 * With MICROSH_CFG_CONSOLE_SESSIONS on, call this from shell_logged_in_callback()
 * only -- that's what actually gates them behind login. With it off there is no
 * login to gate behind, so shell_init() calls this unconditionally too.
 */
void shell_commands_register_protected(microsh_t *msh);

#ifdef __cplusplus
}
#endif

#endif /* SHELL_COMMANDS_H */

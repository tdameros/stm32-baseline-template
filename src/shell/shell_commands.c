/**
 * @file shell_commands.c
 * @brief This template's shell commands -- add yours here.
 *
 * Two groups, kept separate so a command can't be reached without logging in
 * just because it happened to get registered too early:
 *   - public_commands[]: registered once from shell_init(), always reachable.
 *   - protected_commands[]: registered from shell_logged_in_callback() (shell.c)
 *     once MICROSH_CFG_CONSOLE_SESSIONS is on -- shell_init() only calls this
 *     itself when sessions are off, since then there's no login to gate behind.
 *
 * To add a command: write a
 *   `static int shell_cmd_<name>(microsh_t *msh, int argc, const char *const *argv)`
 * returning microshEXEC_OK (see microsh.h's microsh_execr_t for error codes),
 * then add one entry to whichever of the two tables matches the command.
 *
 * `arg_num` is the max argument count *including* the command name itself
 * (microsh rejects 0); microrl caps every command line at
 * MICRORL_CFG_CMD_TOKEN_NMB tokens total (8 by default) regardless.
 */
#include "shell_commands.h"
#include "log.h"

typedef struct {
    const char *name;
    size_t arg_num;
    const char *desc;
    microsh_cmd_fn fn;
} shell_command_entry_t;

static int shell_cmd_help(microsh_t *msh, int argc, const char *const *argv);
static int shell_cmd_version(microsh_t *msh, int argc, const char *const *argv);
static int shell_cmd_echo(microsh_t *msh, int argc, const char *const *argv);
#if MICROSH_CFG_CONSOLE_SESSIONS
static int shell_cmd_logout(microsh_t *msh, int argc, const char *const *argv);
#endif /* MICROSH_CFG_CONSOLE_SESSIONS */

static const shell_command_entry_t public_commands[] = {
    { "help", 1, "list available commands", shell_cmd_help },
    { "version", 1, "print microsh/microrl versions", shell_cmd_version },
};

static const shell_command_entry_t protected_commands[] = {
    { "echo", 8, "print back the given arguments", shell_cmd_echo },
#if MICROSH_CFG_CONSOLE_SESSIONS
    { "logout", 1, "end the current session", shell_cmd_logout },
#endif /* MICROSH_CFG_CONSOLE_SESSIONS */
};

static void shell_commands_register_array(microsh_t *msh, const shell_command_entry_t *entries, size_t count)
{
    for (size_t i = 0; i < count; ++i) {
        microshr_t result =
            microsh_cmd_register(msh, entries[i].arg_num, entries[i].name, entries[i].fn, entries[i].desc);
        if (result != microshOK) {
            log_printf("shell: failed to register command '%s' (err %d) -- raise MICROSH_CFG_NUM_OF_CMDS?\r\n",
                       entries[i].name, (int)result);
        }
    }
}

void shell_commands_register_public(microsh_t *msh)
{
    shell_commands_register_array(msh, public_commands, sizeof(public_commands) / sizeof(public_commands[0]));
}

void shell_commands_register_protected(microsh_t *msh)
{
    shell_commands_register_array(msh, protected_commands,
                                   sizeof(protected_commands) / sizeof(protected_commands[0]));
}

static int shell_cmd_help(microsh_t *msh, int argc, const char *const *argv)
{
    (void)argc;
    (void)argv;

    for (size_t i = 0; i < msh->cmds_index; ++i) {
        log_printf("%s - %s\r\n", msh->cmds[i].name, msh->cmds[i].desc);
    }
    return microshEXEC_OK;
}

static int shell_cmd_version(microsh_t *msh, int argc, const char *const *argv)
{
    (void)msh;
    (void)argc;
    (void)argv;

    log_printf("microsh %u.%u.%u, microrl %u.%u.%u\r\n", MICROSH_VERSION_MAJOR, MICROSH_VERSION_MINOR,
               MICROSH_VERSION_PATCH, MICRORL_VERSION_MAJOR, MICRORL_VERSION_MINOR, MICRORL_VERSION_PATCH);
    return microshEXEC_OK;
}

static int shell_cmd_echo(microsh_t *msh, int argc, const char *const *argv)
{
    (void)msh;

    for (int i = 1; i < argc; ++i) {
        log_printf(i + 1 < argc ? "%s " : "%s\r\n", argv[i]);
    }
    if (argc <= 1) {
        log_printf("\r\n");
    }
    return microshEXEC_OK;
}

#if MICROSH_CFG_CONSOLE_SESSIONS
static int shell_cmd_logout(microsh_t *msh, int argc, const char *const *argv)
{
    (void)argc;
    (void)argv;

    microsh_session_logout(msh);
    microsh_cmd_unregister_all(msh);
    shell_commands_register_public(msh);
    log_printf("shell: logged out\r\n");
    return microshEXEC_OK;
}
#endif /* MICROSH_CFG_CONSOLE_SESSIONS */

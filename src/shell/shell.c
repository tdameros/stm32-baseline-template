/**
 * @file shell.c
 * @brief Wires microsh to uart_nonblocking.
 *
 * MICROSH_CFG_CONSOLE_SESSIONS (inc/microsh_user_config.h) controls whether
 * this is a plain debug shell or one gated by login/passwd:
 * - 1 (default): single-account, password-only session (no username to type
 *   -- see shell_start_password_prompt). Demo password "demo" exists so
 *   this template runs out of the box. Replace it before using this
 *   template for a real project: generate a fresh salt/hash pair with
 *   tools/mkpasswd.c and paste the result into the credentials[] entry.
 *   The hash function (shell_hash_password) is backed by lib/sha256, an
 *   unaudited example-grade SHA-256 (see lib/sha256/VERSION) -- swap it for
 *   a vetted implementation before shipping anything beyond a demo/prototype.
 * - 0: no login, no credentials, no sha256 pulled in -- just microsh's
 *   command shell. Set this on products that only need a debug console.
 */
#include "shell.h"
#include "uart_nonblocking.h"
#include "log.h"
#include "microsh.h"
#include "shell_commands.h"
#include <string.h>

#if MICROSH_CFG_CONSOLE_SESSIONS
#include "sha256/sha256.h"

typedef enum {
    SHELL_LOGIN_TYPE_USER = 1,
} shell_login_type_t;

/* Single account: no username to pick, so shell_init() skips the 'login
 * <username>' step and jumps straight to the password prompt (see
 * shell_start_password_prompt). username[] stays only because
 * microsh_credentials_t requires the field. */
static microsh_credentials_t credentials[] = {
    {
        .login_type = SHELL_LOGIN_TYPE_USER,
        .username = "user",
        .salt = { 0x41, 0x62, 0x07, 0x82, 0xCF, 0x50, 0x48, 0x65, 0x6D, 0xD1, 0x7D, 0xAE, 0xF6, 0xB4, 0x6D, 0xAB },
        .hash = { 0x3B, 0x98, 0x99, 0xFC, 0x64, 0xD4, 0x27, 0x7A, 0x97, 0xE9, 0x3A, 0x3B, 0x70, 0x61, 0x39, 0x2F,
                  0xAE, 0x47, 0xC9, 0xA4, 0x41, 0x34, 0x99, 0xB0, 0x58, 0xD8, 0xB4, 0x0A, 0x34, 0x6F, 0xB2, 0x91 },
    },
};
#endif /* MICROSH_CFG_CONSOLE_SESSIONS */

static microsh_t shell;

static int shell_output(microrl_t *mrl, const char *str)
{
    (void)mrl;
    return (int)uart_nonblocking_write((const uint8_t *)str, strlen(str));
}

#if MICROSH_CFG_CONSOLE_SESSIONS
static microshr_t shell_hash_password(const char *password, size_t password_len, const uint8_t *salt, size_t salt_len,
                                      uint8_t *out_hash)
{
    sha256_ctx_t ctx;

    sha256_init(&ctx);
    sha256_update(&ctx, salt, salt_len);
    sha256_update(&ctx, (const uint8_t *)password, password_len);
    sha256_final(&ctx, out_hash);
    return microshOK;
}

static void shell_logged_in_callback(microsh_t *msh)
{
    shell_commands_register_protected(msh);
    LOG_INFO("shell: logged in\r\n");
}

static void shell_passwd_changed_callback(microsh_t *msh, uint32_t login_type)
{
    (void)msh;
    LOG_WARN("shell: TODO persist new salt/hash for login_type %u to non-volatile storage\r\n", (unsigned)login_type);
}

/* Whenever the session is fully logged out (login_type==0, not waiting on a
 * password), lib/microsh expects 'login <username>' next -- true right after
 * microsh_session_init(), and again after a lockout (3 wrong passwords) or
 * 'logout'. With a single account there's no username to ask for, so this
 * reaches into the session state directly (microsh_session_t's fields are
 * public, see microsh.h) to set the same state prv_execute_login would after
 * a successful 'login': the account picked and passw_wait=1. The next line
 * typed is then checked as a password by that same handler, with no login
 * step ever visible to the user. Called every shell_poll() so it re-arms
 * itself in all three cases above without needing a hook into each one. */
static void shell_start_password_prompt_if_logged_out(void)
{
    if (shell.session.status.login_type != 0 || shell.session.status.flags.passw_wait) {
        return;
    }

    shell.session.status.login_type = credentials[0].login_type;
    shell.session.status.flags.passw_wait = 1;
    microrl_set_echo(&shell.mrl, MICRORL_ECHO_OFF);
    shell_output(&shell.mrl, "Password: ");
}
#endif /* MICROSH_CFG_CONSOLE_SESSIONS */

void shell_init(void)
{
    microsh_init(&shell, shell_output);
    shell_commands_register_public(&shell);
#if MICROSH_CFG_CONSOLE_SESSIONS
    microsh_session_init(&shell, credentials, MICROSH_ARRAYSIZE(credentials), shell_hash_password,
                         shell_logged_in_callback);
    microsh_session_set_passwd_changed_cb(&shell, shell_passwd_changed_callback);
#else
    /* No login to gate protected_commands[] behind, so register them too. */
    shell_commands_register_protected(&shell);
#endif /* MICROSH_CFG_CONSOLE_SESSIONS */
}

void shell_poll(void)
{
    uint8_t chunk[16];
    size_t received = uart_nonblocking_read(chunk, sizeof(chunk));

    /* Fed one byte at a time (microrl_processing_input loops over its input
     * this same way internally, so this costs nothing extra) so the
     * logged-out check below runs between lines too, not just once before
     * the whole chunk -- otherwise a lockout reset and the next line typed
     * right after it could land in the same chunk/poll call, and the
     * re-prompt would only show up a whole poll cycle late. */
    for (size_t i = 0; i < received; ++i) {
#if MICROSH_CFG_CONSOLE_SESSIONS
        shell_start_password_prompt_if_logged_out();
#endif /* MICROSH_CFG_CONSOLE_SESSIONS */
        microrl_processing_input(&shell.mrl, &chunk[i], 1);
    }
}

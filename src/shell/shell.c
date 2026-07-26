/**
 * @file shell.c
 * @brief Wires microsh to uart_nonblocking.
 *
 * MICROSH_CFG_CONSOLE_SESSIONS (inc/microsh_user_config.h) controls whether
 * this is a plain debug shell or one gated by login/passwd:
 * - 1 (default): console sessions with hashed-password login, as below.
 *   Demo accounts (debug/admin, both password "demo") exist so this
 *   template runs out of the box. Replace them before using this template
 *   for a real project: generate a fresh salt/hash pair per account with
 *   tools/mkpasswd.c and paste the result into the credentials[] array.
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
    SHELL_LOGIN_TYPE_DEBUG = 1,
    SHELL_LOGIN_TYPE_ADMIN = 2,
} shell_login_type_t;

static microsh_credentials_t credentials[] = {
    {
        .login_type = SHELL_LOGIN_TYPE_DEBUG,
        .username = "debug",
        .salt = { 0xF3, 0x7F, 0x54, 0x2E, 0xCA, 0xC0, 0x98, 0x67, 0xE5, 0x35, 0x4C, 0x03, 0xDC, 0xF0, 0x07, 0x1C },
        .hash = { 0x6A, 0x19, 0xF0, 0xA0, 0x0E, 0x16, 0xDB, 0x06, 0x1D, 0x2F, 0x89, 0xE8, 0xD4, 0xE2, 0x39, 0xCE,
                  0xC9, 0x47, 0xAE, 0x81, 0x46, 0xE5, 0x28, 0xBB, 0xE4, 0xA8, 0xDD, 0xB5, 0x54, 0xD3, 0xD5, 0x11 },
    },
    {
        .login_type = SHELL_LOGIN_TYPE_ADMIN,
        .username = "admin",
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
static microshr_t shell_hash_password(const char *password, size_t password_len, const uint8_t *salt,
                                       size_t salt_len, uint8_t *out_hash)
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
    log_printf("shell: logged in\r\n");
}

static void shell_passwd_changed_callback(microsh_t *msh, uint32_t login_type)
{
    (void)msh;
    log_printf("shell: TODO persist new salt/hash for login_type %u to non-volatile storage\r\n",
               (unsigned)login_type);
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

    if (received > 0U) {
        microrl_processing_input(&shell.mrl, chunk, received);
    }
}

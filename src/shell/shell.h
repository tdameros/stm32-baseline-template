/**
 * @file shell.h
 * @brief Portable interactive command shell (microsh + microrl) over uart_nonblocking.
 */
#ifndef SHELL_H
#define SHELL_H

#ifdef __cplusplus
extern "C" {
#endif

/** @brief One-time init. Call after uart_nonblocking_init(). */
void shell_init(void);

/** @brief Feed any bytes received so far to the shell. Call from the main loop. */
void shell_poll(void);

#ifdef __cplusplus
}
#endif

#endif /* SHELL_H */

/**
 * @file app.h
 * @brief Portable application entry points, called from the board's generated main().
 */
#ifndef APP_H
#define APP_H

#ifdef __cplusplus
extern "C" {
#endif

/** @brief One-time application init. Call after board/clock bring-up. */
void app_init(void);

/** @brief One iteration of the application main loop. Call in an infinite loop. */
void app_run(void);

#ifdef __cplusplus
}
#endif

#endif /* APP_H */

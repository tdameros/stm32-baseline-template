/**
 * @file low_power.h
 * @brief Portable low-power policy used by the application main loop.
 */
#ifndef LOW_POWER_H
#define LOW_POWER_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Enter the idle sleep state until the next interrupt.
 *
 * Call this once per main-loop iteration when there is no pending work.
 */
void low_power_idle(void);

#ifdef __cplusplus
}
#endif

#endif /* LOW_POWER_H */

/**
 * @file temperature_sensor.h
 * @brief Skeleton driver for an I2C temperature sensor.
 *
 * Unlike src/drivers/eeprom, a sensor's register map and scaling are chip-
 * specific, so this can't be made generic in advance. Fill in
 * temperature_sensor.c once a chip is chosen (device address, register map,
 * conversion formula from its datasheet); until then this always returns
 * false.
 */
#ifndef TEMPERATURE_SENSOR_H
#define TEMPERATURE_SENSOR_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Read the current temperature.
 * @param out_centidegrees_celsius Temperature in hundredths of a degree
 *                                 Celsius (e.g. 2350 for 23.50 C). Fixed-point
 *                                 on purpose: keeps this off the float/printf
 *                                 path (see inc/lwprintf_opts.h).
 * @return false on any I2C error, or until this driver is implemented.
 */
bool temperature_sensor_read_centidegrees(int16_t *out_centidegrees_celsius);

#ifdef __cplusplus
}
#endif

#endif /* TEMPERATURE_SENSOR_H */

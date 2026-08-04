#include "temperature_sensor.h"
#include "bsp.h"

/*
 * TODO: replace with the real sensor's 7-bit I2C address (shifted left by
 * one, see bsp_i2c_write()) and register map once a chip is chosen.
 */
#define TEMPERATURE_SENSOR_DEVICE_ADDRESS 0x00U
#define TEMPERATURE_SENSOR_REGISTER_TEMP  0x00U

bool temperature_sensor_read_centidegrees(int16_t *out_centidegrees_celsius)
{
    (void)out_centidegrees_celsius;

    /* TODO:
     *   uint8_t raw[2];
     *   if (bsp_i2c_memory_read(TEMPERATURE_SENSOR_DEVICE_ADDRESS, TEMPERATURE_SENSOR_REGISTER_TEMP,
     *                            BSP_I2C_MEMORY_ADDRESS_SIZE_8BIT, raw, sizeof(raw)) != BSP_I2C_OK) {
     *       return false;
     *   }
     *   *out_centidegrees_celsius = <convert raw per datasheet scaling>;
     *   return true;
     */
    return false;
}

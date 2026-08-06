/**
 * @file eeprom.h
 * @brief Generic driver for I2C serial EEPROMs (24LCxx/24Cxx family and
 * compatible), on top of bsp_i2c_memory_write/read.
 *
 * Works with any chip in that family given its three datasheet parameters
 * below -- no per-chip code needed, unlike src/drivers/temperature_sensor
 * whose register map really does vary chip to chip.
 */
#ifndef EEPROM_H
#define EEPROM_H

#include <stddef.h>
#include <stdint.h>

#include "bsp.h"

#ifdef __cplusplus
extern "C" {
#endif

/** @brief One EEPROM chip's identity and geometry, from its datasheet. */
typedef struct {
    uint8_t device_address;   /**< 8-bit address, see bsp_i2c_write(). */
    uint16_t page_size_bytes; /**< Write page size, e.g. 32 for a 24LC256. */
    bsp_i2c_memory_address_size_t memory_address_size;
} eeprom_device_t;

/**
 * @brief Write bytes at memory_address, splitting the transfer on page
 * boundaries as needed (writes cannot cross a page boundary on these parts).
 * @return false on any I2C error.
 */
bool eeprom_write(const eeprom_device_t *device, uint16_t memory_address, const uint8_t *data, size_t len);

/**
 * @brief Read bytes starting at memory_address.
 * @return false on any I2C error.
 */
bool eeprom_read(const eeprom_device_t *device, uint16_t memory_address, uint8_t *data, size_t len);

#ifdef __cplusplus
}
#endif

#endif /* EEPROM_H */

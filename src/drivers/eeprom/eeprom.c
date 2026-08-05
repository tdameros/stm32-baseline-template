#include "eeprom.h"

/*
 * After a write, the chip is busy internally (write cycle, a few ms) and
 * NAKs any new transaction until done. We don't poll/ack here -- add an
 * ack-polling loop before eeprom_write() returns if a project needs to
 * write-then-immediately-read/write.
 */

bool eeprom_write(const eeprom_device_t *device, uint16_t memory_address, const uint8_t *data, size_t len)
{
    size_t written = 0U;

    while (written < len) {
        uint16_t address = (uint16_t)(memory_address + written);
        uint16_t offset_in_page = (uint16_t)(address % device->page_size_bytes);
        uint16_t remaining_in_page = (uint16_t)(device->page_size_bytes - offset_in_page);
        size_t remaining_total = len - written;
        uint16_t chunk_len = (uint16_t)((remaining_in_page < remaining_total) ? remaining_in_page : remaining_total);

        if (bsp_i2c_memory_write(device->device_address, address, device->memory_address_size, &data[written],
                                  chunk_len)
            != BSP_I2C_OK) {
            return false;
        }
        written += chunk_len;
    }
    return true;
}

bool eeprom_read(const eeprom_device_t *device, uint16_t memory_address, uint8_t *data, size_t len)
{
    return bsp_i2c_memory_read(device->device_address, memory_address, device->memory_address_size, data,
                                (uint16_t)len)
           == BSP_I2C_OK;
}

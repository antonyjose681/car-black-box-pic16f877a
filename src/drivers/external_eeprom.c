/**
 * @file    external_eeprom.c
 * @brief   AT24C02 external I2C EEPROM byte write and random read driver.
 */

#include <xc.h>
#include "config.h"
#include "i2c.h"
#include "external_eeprom.h"

void write_external_eeprom(unsigned char address, unsigned char data)
{
    i2c_start();
    i2c_write(SLAVE_WRITE_E);
    i2c_write(address);
    i2c_write(data);
    i2c_stop();

    /* Deterministic 5 ms write-cycle delay per AT24C02 datasheet (tWR max = 5 ms) */
    __delay_ms(5);
}

unsigned char read_external_eeprom(unsigned char address)
{
    unsigned char data;

    i2c_start();
    i2c_write(SLAVE_WRITE_E);
    i2c_write(address);
    i2c_rep_start();
    i2c_write(SLAVE_READ_E);
    data = i2c_read(I2C_NACK);
    i2c_stop();

    return data;
}

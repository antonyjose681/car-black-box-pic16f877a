/**
 * @file    external_eeprom.h
 * @brief   AT24C02 external I2C EEPROM byte read/write driver interface.
 */

#ifndef EXTERNAL_EEPROM_H
#define EXTERNAL_EEPROM_H

/* AT24C02 I2C Control Bytes (A2=A1=A0=0) */
#define SLAVE_WRITE_E           0xA0U
#define SLAVE_READ_E            0xA1U

/**
 * @brief Write a single byte to the external EEPROM and wait for write cycle (5 ms).
 * @param address EEPROM memory address (0x00 - 0xFF).
 * @param data    Byte value to store.
 */
void write_external_eeprom(unsigned char address, unsigned char data);

/**
 * @brief Read a single byte from the external EEPROM via random-read sequence.
 * @param address EEPROM memory address (0x00 - 0xFF).
 * @return Byte stored at the requested address.
 */
unsigned char read_external_eeprom(unsigned char address);

#endif /* EXTERNAL_EEPROM_H */

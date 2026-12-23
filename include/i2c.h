/**
 * @file    i2c.h
 * @brief   MSSP I2C Master mode driver interface for PIC16F877A.
 */

#ifndef I2C_H
#define I2C_H

#include "config.h"

/* I2C Read Acknowledgement Flags */
#define I2C_NACK        0U      /* Send NACK after byte read (end of transfer) */
#define I2C_ACK         1U      /* Send ACK after byte read (continue reading) */

/**
 * @brief Initialize MSSP module in I2C Master mode at the specified clock frequency.
 * @param baud Desired SCL frequency in Hz (e.g., 100000UL for 100 kHz).
 */
void init_i2c(unsigned long baud);

/**
 * @brief Assert an I2C START condition.
 */
void i2c_start(void);

/**
 * @brief Assert an I2C REPEATED START condition.
 */
void i2c_rep_start(void);

/**
 * @brief Assert an I2C STOP condition.
 */
void i2c_stop(void);

/**
 * @brief Read one byte from the I2C bus and transmit ACK or NACK.
 * @param ack I2C_ACK (1) to acknowledge, I2C_NACK (0) to not acknowledge.
 * @return Byte received from the I2C slave.
 */
unsigned char i2c_read(unsigned char ack);

/**
 * @brief Transmit one byte on the I2C bus and return slave acknowledgement status.
 * @param data Byte to transmit.
 * @return 1 if slave acknowledged (ACK), 0 if not acknowledged (NACK).
 */
int i2c_write(unsigned char data);

#endif /* I2C_H */

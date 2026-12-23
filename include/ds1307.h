/**
 * @file    ds1307.h
 * @brief   DS1307 Real-Time Clock (RTC) I2C driver interface.
 */

#ifndef DS1307_H
#define DS1307_H

/* DS1307 7-bit I2C Address (0x68) Shifted for Write/Read */
#define DS1307_SLAVE_WRITE      0xD0U
#define DS1307_SLAVE_READ       0xD1U

/* Legacy Aliases */
#define SLAVE_WRITE             DS1307_SLAVE_WRITE
#define SLAVE_READ              DS1307_SLAVE_READ

/* Timekeeper Register Addresses */
#define SEC_ADDR                0x00U
#define MIN_ADDR                0x01U
#define HOUR_ADDR               0x02U

/* Shared ASCII Time Buffer ("HH:MM:SS") */
extern char rtc_time[9];

/**
 * @brief Start the DS1307 oscillator (clear CH bit) and ensure 24-hour mode.
 */
void init_ds1307(void);

/**
 * @brief Read a single register byte from the DS1307 over I2C.
 * @param addr Register address (SEC_ADDR, MIN_ADDR, HOUR_ADDR, etc.).
 * @return Register value (BCD encoded for time registers).
 */
unsigned char read_ds1307(unsigned char addr);

/**
 * @brief Write a single register byte to the DS1307 over I2C.
 * @param addr Register address.
 * @param data Byte value to write.
 */
void write_ds1307(unsigned char addr, unsigned char data);

/**
 * @brief Read current [hours, minutes, seconds] BCD registers from the DS1307.
 * @param clock_reg 3-byte output buffer: [0]=HH, [1]=MM, [2]=SS.
 */
void get_time(unsigned char *clock_reg);

/**
 * @brief Format BCD time registers into rtc_time ("HH:MM:SS") and display on CLCD Line 2.
 * @param clock_reg 3-byte BCD time array: [0]=HH, [1]=MM, [2]=SS.
 */
void display_time(const unsigned char *clock_reg);

#endif /* DS1307_H */

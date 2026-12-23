/**
 * @file    config.h
 * @brief   System-wide hardware constants, timing parameters, and EEPROM memory map.
 * @target  Microchip PIC16F877A (20 MHz HS Crystal, XC8 Compiler)
 */

#ifndef CONFIG_H
#define CONFIG_H

/* System Oscillator Frequency (20 MHz) */
#ifndef _XTAL_FREQ
#define _XTAL_FREQ              20000000UL
#endif

#define FOSC                    _XTAL_FREQ

/* Communication Bus Parameters */
#define I2C_BAUD_RATE           100000UL    /* 100 kHz Standard Mode */
#define UART_BAUD_RATE          9600UL      /* 9600 bps, 8N1 */

/* Event Log Circular Buffer Configuration */
#define MAX_LOGS                10U         /* Maximum stored events */
#define LOG_ENTRY_SIZE          10U         /* 6 (HHMMSS) + 2 (EV) + 2 (SP) bytes */

/* Authentication & Security Configuration */
#define PASSWORD_LENGTH         4U
#define DEFAULT_PASSWORD        "1010"
#define MAX_LOGIN_ATTEMPTS      3U
#define LOCKOUT_DURATION_SEC    30U

/* External EEPROM (AT24C02 - 256 Bytes) Memory Map
 *   0x00 - 0x63 : Event log circular buffer (10 entries x 10 bytes = 100 bytes)
 *   0x64        : Next circular write slot index (0..9)
 *   0x65        : Valid stored log count (0..10)
 *   0x66        : Initialization magic byte (0xA5)
 *   0x68 - 0x6B : 4-digit system password (ASCII)
 */
#define EEPROM_LOG_BASE_ADDR    0x00U
#define EEPROM_LOG_IDX_ADDR     0x64U
#define EEPROM_LOG_CNT_ADDR     0x65U
#define EEPROM_MAGIC_ADDR       0x66U
#define EEPROM_MAGIC_VALUE      0xA5U
#define EEPROM_PWD_BASE_ADDR    0x68U

#endif /* CONFIG_H */

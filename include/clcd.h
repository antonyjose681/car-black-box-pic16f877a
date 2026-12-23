/**
 * @file    clcd.h
 * @brief   16x2 Character LCD (HD44780) driver header for 4-bit mode interfacing.
 */

#ifndef CLCD_H
#define CLCD_H

#include "config.h"

/* Hardware Pin Mapping (4-bit data on RD4-RD7, RS on RE2, EN on RE1) */
#define CLCD_DATA_PORT_DDR          TRISD
#define CLCD_RS_DDR                 TRISE2
#define CLCD_EN_DDR                 TRISE1

#define CLCD_DATA_PORT              PORTD
#define CLCD_RS                     RE2
#define CLCD_EN                     RE1

/* Register Select & Control Levels */
#define INST_MODE                   0U
#define DATA_MODE                   1U
#define HI                          1U
#define LOW                         0U

/* DDRAM Cursor Positioning Macros (16x2 display) */
#define LINE1(x)                    ((unsigned char)(0x80U + (x)))
#define LINE2(x)                    ((unsigned char)(0xC0U + (x)))

/* HD44780 Instruction Codes */
#define EIGHT_BIT_MODE              0x33U
#define FOUR_BIT_INIT               0x32U
#define TWO_LINES_5x8_4_BIT_MODE    0x28U
#define CLEAR_DISP_SCREEN           0x01U
#define ENTRY_MODE_INC              0x06U
#define DISP_ON_AND_CURSOR_OFF      0x0CU

/**
 * @brief Configure GPIO directions and initialize the HD44780 LCD in 4-bit mode.
 */
void init_clcd(void);

/**
 * @brief Write a single command or data byte to the CLCD in 4-bit mode.
 * @param byte 8-bit command or ASCII character.
 * @param mode INST_MODE (0) for command, DATA_MODE (1) for character data.
 */
void clcd_write(unsigned char byte, unsigned char mode);

/**
 * @brief Display a single ASCII character at the specified DDRAM address.
 * @param data Character to display.
 * @param addr DDRAM address (use LINE1(col) or LINE2(col)).
 */
void clcd_putch(char data, unsigned char addr);

/**
 * @brief Display a null-terminated string starting at the specified DDRAM address.
 * @param str  Null-terminated string pointer.
 * @param addr Starting DDRAM address (use LINE1(col) or LINE2(col)).
 */
void clcd_print(const char *str, unsigned char addr);

#endif /* CLCD_H */

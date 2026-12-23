/**
 * @file    clcd.c
 * @brief   16x2 Character LCD (HD44780) 4-bit mode driver implementation.
 */

#include <xc.h>
#include "clcd.h"

void clcd_write(unsigned char byte, unsigned char mode)
{
    CLCD_RS = (mode != INST_MODE) ? HI : LOW;

    /* Send upper nibble on RD4-RD7 while preserving lower nibble bits */
    CLCD_DATA_PORT = (unsigned char)((CLCD_DATA_PORT & 0x0FU) | (byte & 0xF0U));
    CLCD_EN = HI;
    __delay_us(100);
    CLCD_EN = LOW;

    /* Send lower nibble shifted into RD4-RD7 */
    CLCD_DATA_PORT = (unsigned char)((CLCD_DATA_PORT & 0x0FU) | ((byte & 0x0FU) << 4));
    CLCD_EN = HI;
    __delay_us(100);
    CLCD_EN = LOW;

    /* Execution settling delay (accommodates clear/home commands and UI timing) */
    __delay_us(4100);
}

static void init_display_controller(void)
{
    /* Wait for HD44780 power-on stabilization (>15 ms) */
    __delay_ms(30);

    /* Standard HD44780 4-bit initialization sequence (0x3, 0x3, 0x3, 0x2) */
    clcd_write(EIGHT_BIT_MODE, INST_MODE);
    __delay_us(4100);
    clcd_write(FOUR_BIT_INIT, INST_MODE);
    __delay_us(100);

    /* Configure 4-bit interface, 2 lines, 5x8 font */
    clcd_write(TWO_LINES_5x8_4_BIT_MODE, INST_MODE);
    __delay_us(100);

    /* Display ON, cursor OFF */
    clcd_write(DISP_ON_AND_CURSOR_OFF, INST_MODE);
    __delay_us(100);

    /* Clear display and reset cursor to home */
    clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
    __delay_us(500);

    /* Auto-increment cursor on write */
    clcd_write(ENTRY_MODE_INC, INST_MODE);
    __delay_us(100);
}

void init_clcd(void)
{
    CLCD_DATA_PORT_DDR = 0x00U;
    CLCD_RS_DDR = 0;
    CLCD_EN_DDR = 0;

    init_display_controller();
}

void clcd_putch(char data, unsigned char addr)
{
    clcd_write(addr, INST_MODE);
    clcd_write((unsigned char)data, DATA_MODE);
}

void clcd_print(const char *str, unsigned char addr)
{
    clcd_write(addr, INST_MODE);

    while (*str != '\0')
    {
        clcd_write((unsigned char)(*str), DATA_MODE);
        str++;
    }
}

/**
 * @file    ds1307.c
 * @brief   DS1307 RTC driver implementation over I2C (24-hour mode).
 */

#include <xc.h>
#include "i2c.h"
#include "clcd.h"
#include "ds1307.h"

char rtc_time[9] = "00:00:00";

void init_ds1307(void)
{
    unsigned char reg;

    /* Clear Clock Halt (CH) bit (bit 7 of seconds register) to enable oscillator */
    reg = read_ds1307(SEC_ADDR);
    write_ds1307(SEC_ADDR, (unsigned char)(reg & 0x7FU));

    /* Ensure 24-hour mode (bit 6 of hours register = 0) */
    reg = read_ds1307(HOUR_ADDR);
    write_ds1307(HOUR_ADDR, (unsigned char)(reg & 0x3FU));
}

unsigned char read_ds1307(unsigned char addr)
{
    unsigned char data;

    i2c_start();
    i2c_write(DS1307_SLAVE_WRITE);
    i2c_write(addr);
    i2c_rep_start();
    i2c_write(DS1307_SLAVE_READ);
    data = i2c_read(I2C_NACK);
    i2c_stop();

    return data;
}

void write_ds1307(unsigned char addr, unsigned char data)
{
    i2c_start();
    i2c_write(DS1307_SLAVE_WRITE);
    i2c_write(addr);
    i2c_write(data);
    i2c_stop();
}

void get_time(unsigned char *clock_reg)
{
    clock_reg[0] = read_ds1307(HOUR_ADDR);
    clock_reg[1] = read_ds1307(MIN_ADDR);
    clock_reg[2] = read_ds1307(SEC_ADDR);
}

void display_time(const unsigned char *clock_reg)
{
    /* Convert BCD Hours (24-hour format) */
    rtc_time[0] = (char)(((clock_reg[0] >> 4) & 0x03U) + '0');
    rtc_time[1] = (char)((clock_reg[0] & 0x0FU) + '0');
    rtc_time[2] = ':';

    /* Convert BCD Minutes */
    rtc_time[3] = (char)(((clock_reg[1] >> 4) & 0x07U) + '0');
    rtc_time[4] = (char)((clock_reg[1] & 0x0FU) + '0');
    rtc_time[5] = ':';

    /* Convert BCD Seconds */
    rtc_time[6] = (char)(((clock_reg[2] >> 4) & 0x07U) + '0');
    rtc_time[7] = (char)((clock_reg[2] & 0x0FU) + '0');
    rtc_time[8] = '\0';

    clcd_print(rtc_time, LINE2(0));
}

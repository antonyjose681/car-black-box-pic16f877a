/**
 * @file    i2c.c
 * @brief   MSSP I2C Master mode driver implementation for PIC16F877A.
 */

#include <xc.h>
#include "i2c.h"

static void i2c_wait_for_idle(void)
{
    while (R_nW || (SSPCON2 & 0x1FU));
}

void init_i2c(unsigned long baud)
{
    /* Configure SCL (RC3) and SDA (RC4) as inputs as required by MSSP */
    TRISC3 = 1;
    TRISC4 = 1;

    /* Enable MSSP in I2C Master mode: SSPEN = 1, SSPM3:0 = 1000 */
    SSPCON = 0x28U;
    SSPCON2 = 0x00U;

    /* Disable slew rate control for 100 kHz standard mode; enable for 400 kHz */
    SSPSTAT = (baud <= 100000UL) ? 0x80U : 0x00U;

    /* Baud Rate Generator: SSPADD = (Fosc / (4 * baud)) - 1 */
    SSPADD = (unsigned char)((FOSC / (4UL * baud)) - 1UL);
}

void i2c_start(void)
{
    i2c_wait_for_idle();
    SEN = 1;
}

void i2c_rep_start(void)
{
    i2c_wait_for_idle();
    RSEN = 1;
}

void i2c_stop(void)
{
    i2c_wait_for_idle();
    PEN = 1;
}

unsigned char i2c_read(unsigned char ack)
{
    unsigned char data;

    i2c_wait_for_idle();
    RCEN = 1;

    i2c_wait_for_idle();
    data = SSPBUF;

    /* ACKDT = 0 sends ACK (continue read); ACKDT = 1 sends NACK (end read) */
    ACKDT = (ack != I2C_NACK) ? 0U : 1U;
    ACKEN = 1;
    i2c_wait_for_idle();

    return data;
}

int i2c_write(unsigned char data)
{
    i2c_wait_for_idle();
    SSPBUF = data;
    i2c_wait_for_idle();

    return !ACKSTAT;
}

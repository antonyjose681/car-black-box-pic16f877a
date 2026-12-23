/**
 * @file    uart.c
 * @brief   AUSART serial transmission driver implementation (9600 bps, 8N1).
 */

#include <xc.h>
#include "config.h"
#include "uart.h"

void init_uart(void)
{
    /* TX -> RC6 (output), RX -> RC7 (input) */
    TRISC6 = 0;
    TRISC7 = 1;

    /* Asynchronous High-Speed Baud Rate Generator:
     *   SPBRG = (Fosc / (16 * Baud)) - 1 = (20,000,000 / 153,600) - 1 = 129
     */
    SYNC = 0;
    BRGH = 1;
    SPBRG = (unsigned char)((FOSC / (16UL * UART_BAUD_RATE)) - 1UL);

    /* Enable 8-bit serial transmission */
    TX9 = 0;
    SPEN = 1;
    TXEN = 1;
}

void uart_tx_char(unsigned char byte)
{
    /* Wait until transmit holding register is empty */
    while (!TXIF);
    TXREG = byte;
}

void uart_tx_string(const char *s)
{
    while (*s != '\0')
    {
        uart_tx_char((unsigned char)(*s));
        s++;
    }
}

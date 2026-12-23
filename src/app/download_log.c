/**
 * @file    download_log.c
 * @brief   Chronological UART serial log exporter (9600 bps, 8N1).
 */

#include "main.h"

void download_log(void)
{
    EventLog entry;
    unsigned char total_log = storage_get_log_count();
    unsigned char i;

    clcd_write(CLEAR_DISP_SCREEN, INST_MODE);

    if (total_log == 0U)
    {
        uart_tx_string("------- NO DATA LOGS FOUND -------\r\n");
        clcd_print(" No Logs Found! ", LINE1(0));
        __delay_ms(1500);
        clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
        return;
    }

    clcd_print(" Downloading... ", LINE1(0));

    uart_tx_string("----------- DATA LOG -----------\r\n");
    uart_tx_string("NO.  TIME      EVENT  SPEED\r\n");
    uart_tx_string("--------------------------------\r\n");

    for (i = 0U; i < total_log; i++)
    {
        unsigned char num = (unsigned char)(i + 1U);

        if (!storage_read_event(i, &entry))
        {
            continue;
        }

        /* Two-digit serial number ("01." .. "10.") */
        uart_tx_char((unsigned char)((num / 10U) + '0'));
        uart_tx_char((unsigned char)((num % 10U) + '0'));
        uart_tx_string(".  ");

        uart_tx_string(entry.time);
        uart_tx_string("  ");
        uart_tx_string(entry.event);
        uart_tx_string("     ");
        uart_tx_string(entry.speed);
        uart_tx_string("\r\n");
    }

    uart_tx_string("--------------------------------\r\n");

    clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
    clcd_print("Logs Downloaded!", LINE1(0));
    __delay_ms(2000);
    clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
}

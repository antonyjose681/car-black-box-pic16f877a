/**
 * @file    uart.h
 * @brief   AUSART serial transmission driver interface (9600 bps, 8N1, TX on RC6).
 */

#ifndef UART_H
#define UART_H

/**
 * @brief Configure PIC16F877A AUSART for asynchronous 9600 baud 8N1 transmission.
 */
void init_uart(void);

/**
 * @brief Transmit a single byte over UART (blocking until TX buffer is ready).
 * @param byte Character/byte to send.
 */
void uart_tx_char(unsigned char byte);

/**
 * @brief Transmit a null-terminated string over UART.
 * @param s Pointer to null-terminated string.
 */
void uart_tx_string(const char *s);

#endif /* UART_H */

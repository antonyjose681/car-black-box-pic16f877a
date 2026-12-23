/**
 * @file    adc.c
 * @brief   10-bit ADC driver implementation for Microchip PIC16F877A.
 */

#include <xc.h>
#include "config.h"
#include "adc.h"

void init_adc(void)
{
    /* Configure AN0 (RA0) as analog input */
    TRISA0 = 1;

    /* ADCON1 = 0xC2:
     *   ADFM  = 1 (Right justified 10-bit result)
     *   ADCS2 = 1 (Combined with ADCS1:0 = 10 -> Fosc/64, Tad = 3.2 us at 20 MHz)
     *   PCFG  = 0010 (AN0-AN4 analog; RE0-RE2 digital so CLCD control pins are unaffected)
     */
    ADCON1 = 0xC2U;

    /* ADCON0 = 0x81:
     *   ADCS1:0 = 10 (Fosc/64)
     *   CHS2:0  = 000 (Channel 0)
     *   ADON    = 1 (Enable ADC module)
     */
    ADCON0 = 0x81U;
}

unsigned short read_adc(unsigned char channel)
{
    /* Select requested analog channel without altering clock or ADON bits */
    ADCON0 = (unsigned char)((ADCON0 & 0xC7U) | ((channel & 0x07U) << 3));

    /* Wait required sample-and-hold acquisition time (~20 us for PIC16F877A) */
    __delay_us(20);

    /* Start conversion and poll until complete */
    GO = 1;
    while (nDONE);

    /* Combine 10-bit right-justified result */
    return (unsigned short)(((unsigned short)ADRESH << 8) | ADRESL);
}

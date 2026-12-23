/**
 * @file    adc.h
 * @brief   10-bit ADC peripheral driver interface for PIC16F877A.
 */

#ifndef ADC_H
#define ADC_H

/* ADC Input Channel Definitions */
#define CHANNEL0        0x00U   /* AN0 (RA0) - Speed Potentiometer */
#define CHANNEL1        0x01U   /* AN1 (RA1) */
#define CHANNEL2        0x02U   /* AN2 (RA2) */
#define CHANNEL3        0x03U   /* AN3 (RA3) */

/**
 * @brief Initialize ADC peripheral (right-justified, Fosc/64, AN0-AN4 analog, PORTE digital).
 */
void init_adc(void);

/**
 * @brief Select an ADC channel, wait acquisition time, and return 10-bit result (0-1023).
 * @param channel ADC channel number (CHANNEL0..CHANNEL3).
 * @return 10-bit digital conversion value (0-1023).
 */
unsigned short read_adc(unsigned char channel);

#endif /* ADC_H */

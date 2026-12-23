/**
 * @file    digital_keypad.h
 * @brief   6-key active-low digital keypad driver with level and debounced edge detection.
 */

#ifndef DIGITAL_KEYPAD_H
#define DIGITAL_KEYPAD_H

/* Detection Modes */
#define LEVEL_DETECTION         0U
#define LEVEL                   LEVEL_DETECTION
#define STATE_DETECTION         1U
#define STATE                   STATE_DETECTION

/* Hardware Port Mapping (RB0 - RB5, active-low with pull-ups) */
#define KEYPAD_PORT             PORTB
#define KEYPAD_PORT_DDR         TRISB

/* Switch Bitmasks */
#define INPUT_LINES             0x3FU
#define SW1                     0x3EU   /* RB0 */
#define SW2                     0x3DU   /* RB1 */
#define SW3                     0x3BU   /* RB2 */
#define SW4                     0x37U   /* RB3 */
#define SW5                     0x2FU   /* RB4 */
#define SW6                     0x1FU   /* RB5 */
#define ALL_RELEASED            INPUT_LINES

/**
 * @brief Configure RB0-RB5 pins as digital inputs.
 */
void init_digital_keypad(void);

/**
 * @brief Read switch state in either LEVEL or debounced STATE (falling-edge) mode.
 * @param mode LEVEL_DETECTION (0) or STATE_DETECTION (1).
 * @return Active switch mask (SW1..SW6) or ALL_RELEASED if no key triggered.
 */
unsigned char read_digital_keypad(unsigned char mode);

#endif /* DIGITAL_KEYPAD_H */

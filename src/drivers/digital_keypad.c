/**
 * @file    digital_keypad.c
 * @brief   Digital keypad driver with level and software-debounced edge detection.
 */

#include <xc.h>
#include "config.h"
#include "digital_keypad.h"

void init_digital_keypad(void)
{
    KEYPAD_PORT_DDR |= INPUT_LINES;
}

unsigned char read_digital_keypad(unsigned char mode)
{
    static unsigned char once = 1U;
    unsigned char key = KEYPAD_PORT & INPUT_LINES;

    if (mode == LEVEL_DETECTION)
    {
        return key;
    }

    /* STATE_DETECTION: trigger once per press with 20 ms switch debounce */
    if ((key != ALL_RELEASED) && once)
    {
        __delay_ms(20);
        key = KEYPAD_PORT & INPUT_LINES;
        if (key != ALL_RELEASED)
        {
            once = 0U;
            return key;
        }
    }
    else if (key == ALL_RELEASED)
    {
        once = 1U;
    }

    return ALL_RELEASED;
}

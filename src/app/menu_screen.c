/**
 * @file    menu_screen.c
 * @brief   Scrollable 16x2 CLCD menu interface for authorized Car Black Box functions.
 */

#include "main.h"

#define TOTAL_MENU_ITEMS    6U

static const char * const menu_items[TOTAL_MENU_ITEMS] = {
    "View Log",
    "Clear Log",
    "Download Log",
    "Set Time",
    "Change Pwd",
    "Exit"
};

MenuOption menu_screen(void)
{
    unsigned char key;
    unsigned char index = 0U;
    unsigned char start = 0U;
    unsigned char prev_start = 0xFFU;

    clcd_write(CLEAR_DISP_SCREEN, INST_MODE);

    while (1)
    {
        /* Redraw menu labels only when scroll window shifts */
        if (start != prev_start)
        {
            clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
            clcd_print(menu_items[start], LINE1(2));
            clcd_print(menu_items[start + 1U], LINE2(2));
            prev_start = start;
        }

        /* Update selection pointer ('*') */
        if (index == start)
        {
            clcd_putch('*', LINE1(0));
            clcd_putch(' ', LINE2(0));
        }
        else
        {
            clcd_putch(' ', LINE1(0));
            clcd_putch('*', LINE2(0));
        }

        key = read_digital_keypad(STATE);

        if (key == SW1)         /* Scroll Up */
        {
            if (index > 0U)
            {
                index--;
                if (index < start)
                {
                    start--;
                }
            }
        }
        else if (key == SW2)    /* Scroll Down */
        {
            if (index < (TOTAL_MENU_ITEMS - 1U))
            {
                index++;
                if (index > (start + 1U))
                {
                    start++;
                }
            }
        }
        else if (key == SW4)    /* Select Highlighted Item */
        {
            clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
            return (MenuOption)(index + 1U);
        }
        else if (key == SW5)    /* Shortcut: Exit to Dashboard */
        {
            clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
            return MENU_EXIT;
        }
    }
}

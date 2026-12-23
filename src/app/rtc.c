/**
 * @file    rtc.c
 * @brief   Interactive DS1307 RTC time-configuration screen (HH:MM:SS, 24-hour).
 */

#include "main.h"

#define DEC_TO_BCD(x)   ((unsigned char)((((x) / 10U) << 4) | ((x) % 10U)))
#define BCD_TO_DEC(x)   ((unsigned char)((((x) >> 4) * 10U) + ((x) & 0x0FU)))

void set_rtc_time(void)
{
    unsigned char clock_reg[3];
    unsigned char hh, mm, ss;
    unsigned char field = 0U;   /* 0: Hours, 1: Minutes, 2: Seconds */
    unsigned char key;
    unsigned short blink = 0U;

    /* Load current DS1307 time and mask control bits before BCD conversion */
    get_time(clock_reg);
    hh = BCD_TO_DEC(clock_reg[0] & 0x3FU);
    mm = BCD_TO_DEC(clock_reg[1] & 0x7FU);
    ss = BCD_TO_DEC(clock_reg[2] & 0x7FU);

    if (hh >= 24U) hh = 0U;
    if (mm >= 60U) mm = 0U;
    if (ss >= 60U) ss = 0U;

    clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
    clcd_print("    HH:MM:SS    ", LINE1(0));

    while (1)
    {
        key = read_digital_keypad(STATE);

        if (key == SW1)         /* Increment selected field */
        {
            if (field == 0U)      hh = (unsigned char)((hh + 1U) % 24U);
            else if (field == 1U) mm = (unsigned char)((mm + 1U) % 60U);
            else                  ss = (unsigned char)((ss + 1U) % 60U);
            blink = 5U;         /* Keep newly incremented value immediately visible */
        }
        else if (key == SW2)    /* Switch field: HH -> MM -> SS */
        {
            field = (unsigned char)((field + 1U) % 3U);
            blink = 0U;
        }
        else if (key == SW4)    /* Save time to DS1307 (24-hour mode, CH = 0) */
        {
            write_ds1307(HOUR_ADDR, (unsigned char)(DEC_TO_BCD(hh) & 0x3FU));
            write_ds1307(MIN_ADDR,  (unsigned char)(DEC_TO_BCD(mm) & 0x7FU));
            write_ds1307(SEC_ADDR,  (unsigned char)(DEC_TO_BCD(ss) & 0x7FU));

            clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
            clcd_print("  Time Saved!   ", LINE1(0));
            __delay_ms(1500);
            break;
        }
        else if (key == SW5)    /* Discard edits and return to menu */
        {
            clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
            clcd_print("   Cancelled    ", LINE1(0));
            __delay_ms(1500);
            clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
            return;
        }

        if (++blink >= 10U)
        {
            blink = 0U;
        }

        /* Render HH */
        if ((field == 0U) && (blink < 5U))
        {
            clcd_print("  ", LINE2(4));
        }
        else
        {
            clcd_putch((char)((hh / 10U) + '0'), LINE2(4));
            clcd_putch((char)((hh % 10U) + '0'), LINE2(5));
        }
        clcd_putch(':', LINE2(6));

        /* Render MM */
        if ((field == 1U) && (blink < 5U))
        {
            clcd_print("  ", LINE2(7));
        }
        else
        {
            clcd_putch((char)((mm / 10U) + '0'), LINE2(7));
            clcd_putch((char)((mm % 10U) + '0'), LINE2(8));
        }
        clcd_putch(':', LINE2(9));

        /* Render SS */
        if ((field == 2U) && (blink < 5U))
        {
            clcd_print("  ", LINE2(10));
        }
        else
        {
            clcd_putch((char)((ss / 10U) + '0'), LINE2(10));
            clcd_putch((char)((ss % 10U) + '0'), LINE2(11));
        }
    }

    clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
}

/**
 * @file    view_log.c
 * @brief   Chronological EEPROM event log viewer and log-clear routines.
 */

#include "main.h"

/* Format an EventLog into a 16-char CLCD row: "I HH:MM:SS EV SP" */
static void format_log_line(unsigned char index, const EventLog *log, char *out)
{
    unsigned char i;

    out[0] = (char)('0' + index);   /* 0-based index: '0'..'9' */
    out[1] = ' ';

    for (i = 0U; i < 8U; i++)
    {
        out[2U + i] = log->time[i];
    }

    out[10] = ' ';
    out[11] = log->event[0];
    out[12] = log->event[1];
    out[13] = ' ';
    out[14] = log->speed[0];
    out[15] = log->speed[1];
    out[16] = '\0';
}

void view_log(void)
{
    char line1[17];
    char line2[17];
    EventLog entry;
    unsigned char total_log = storage_get_log_count();
    unsigned char log_index = 0U;
    unsigned char prev_index = 0xFFU;
    unsigned char key;

    clcd_write(CLEAR_DISP_SCREEN, INST_MODE);

    if (total_log == 0U)
    {
        clcd_print(" No Logs Found! ", LINE1(0));
        __delay_ms(1500);
        clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
        return;
    }

    while (1)
    {
        if (log_index != prev_index)
        {
            if (storage_read_event(log_index, &entry))
            {
                format_log_line(log_index, &entry, line1);
            }

            if ((log_index + 1U) < total_log)
            {
                storage_read_event((unsigned char)(log_index + 1U), &entry);
                format_log_line((unsigned char)(log_index + 1U), &entry, line2);
            }
            else
            {
                unsigned char i;
                for (i = 0U; i < 16U; i++)
                {
                    line2[i] = ' ';
                }
                line2[16] = '\0';
            }

            clcd_print(line1, LINE1(0));
            clcd_print(line2, LINE2(0));
            prev_index = log_index;
        }

        key = read_digital_keypad(STATE);

        if ((key == SW1) && (log_index > 0U))
        {
            log_index--;
        }
        else if ((key == SW2) && ((log_index + 1U) < total_log))
        {
            log_index++;
        }
        else if (key == SW5)
        {
            clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
            return;
        }
    }
}

void clear_log(void)
{
    storage_clear_logs();

    clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
    clcd_print("  Logs Cleared! ", LINE1(0));
    __delay_ms(1500);
    clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
}

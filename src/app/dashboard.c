/**
 * @file    dashboard.c
 * @brief   Real-time dashboard rendering, event capture, and password authentication.
 */

#include "main.h"

/* External System Password */
extern char system_password[PASSWORD_LENGTH + 1];

/* Event Signatures:
 *   0: Power ON, 1: Neutral, 2-5: Gears 1-4, 6: Reverse, 7: Collision
 */
static const char * const event_labels[] = {
    "ON", "GN", "G1", "G2", "G3", "G4", "GR", "C "
};

/* Dashboard State */
static unsigned char clock_reg[3];
static char speed_str[3] = "00";
static unsigned char event_pos = 0U;
static unsigned char prev_event_pos = 0U;
static unsigned char power_on_logged = 0U;

/* Authentication & Lockout State */
static char user_pass[PASSWORD_LENGTH + 1];
static unsigned char login_index = 0U;
static unsigned char login_delay = 0U;
static unsigned char attempts_left = MAX_LOGIN_ATTEMPTS;
static unsigned char lock_flag = 0U;
static unsigned char lock_remaining = 0U;

int my_strcmp(const char *str1, const char *str2)
{
    while ((*str1 != '\0') && (*str2 != '\0'))
    {
        if (*str1 != *str2)
        {
            return (int)((unsigned char)(*str1) - (unsigned char)(*str2));
        }
        str1++;
        str2++;
    }

    return (int)((unsigned char)(*str1) - (unsigned char)(*str2));
}

void reset_login_state(void)
{
    /* Reset partial entry state while preserving active lockout / attempt limits */
    login_index = 0U;
    login_delay = 0U;
}

void dashboard(unsigned char key)
{
    unsigned int speed_val;

    /* Render Dashboard Header */
    clcd_print(" TIME     EV  SP", LINE1(0));

    /* Read and Display Current RTC Time */
    get_time(clock_reg);
    display_time(clock_reg);

    /* Process Gear & Collision Event Inputs */
    if (key == SW1)
    {
        event_pos = 7U;     /* Collision ("C ") */
    }
    else if (key == SW2)
    {
        /* Shift Up; recovering from Collision returns to Neutral ("GN") */
        if (event_pos == 7U)
        {
            event_pos = 1U;
        }
        else if (event_pos < 6U)
        {
            event_pos++;
        }
    }
    else if (key == SW3)
    {
        /* Shift Down; recovering from Collision returns to Neutral ("GN") */
        if (event_pos == 7U)
        {
            event_pos = 1U;
        }
        else if (event_pos > 1U)
        {
            event_pos--;
        }
    }

    clcd_print(event_labels[event_pos], LINE2(10));

    /* Exact Integer Scaling: 10-bit ADC (0-1023) -> Speed (00-99) */
    speed_val = (unsigned int)(((unsigned long)read_adc(CHANNEL0) * 99UL) / 1023UL);
    speed_str[0] = (char)((speed_val / 10U) + '0');
    speed_str[1] = (char)((speed_val % 10U) + '0');
    speed_str[2] = '\0';
    clcd_print(speed_str, LINE2(14));

    /* Log initial Power-ON event once, then log on every gear/collision change */
    if (!power_on_logged)
    {
        storage_store_event(rtc_time, event_labels[event_pos], speed_str);
        power_on_logged = 1U;
        prev_event_pos = event_pos;
    }
    else if (prev_event_pos != event_pos)
    {
        storage_store_event(rtc_time, event_labels[event_pos], speed_str);
        prev_event_pos = event_pos;
    }
}

void login_screen(unsigned char key, SystemState *state)
{
    /* Active Brute-Force Lockout Countdown */
    if (lock_flag)
    {
        char wait_msg[17] = "  Wait 00 Sec   ";

        wait_msg[7] = (char)((lock_remaining / 10U) + '0');
        wait_msg[8] = (char)((lock_remaining % 10U) + '0');

        clcd_print("  User Blocked  ", LINE1(0));
        clcd_print(wait_msg, LINE2(0));
        __delay_ms(1000);

        if (lock_remaining > 1U)
        {
            lock_remaining--;
        }
        else
        {
            lock_flag = 0U;
            lock_remaining = 0U;
            attempts_left = MAX_LOGIN_ATTEMPTS;
            login_index = 0U;
            login_delay = 0U;
            clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
        }
        return;
    }

    /* SW5 cancels login and returns to Dashboard */
    if (key == SW5)
    {
        reset_login_state();
        clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
        *state = STATE_DASHBOARD;
        return;
    }

    clcd_print(" Enter Password ", LINE1(0));

    if (login_index < PASSWORD_LENGTH)
    {
        /* Blinking Cursor Indicator */
        if (login_delay < 5U)
        {
            clcd_putch('_', LINE2(login_index + 6U));
        }
        else if (login_delay < 10U)
        {
            clcd_putch(' ', LINE2(login_index + 6U));
        }
        else
        {
            login_delay = 0U;
        }
        login_delay++;

        /* Binary Password Entry: SW1 = '0', SW2 = '1' */
        if ((key == SW1) || (key == SW2))
        {
            user_pass[login_index] = (key == SW1) ? '0' : '1';
            clcd_putch('*', LINE2(login_index + 6U));
            login_index++;
            login_delay = 0U;
        }
    }

    /* Validate Immediately Once 4th Digit Is Entered */
    if (login_index >= PASSWORD_LENGTH)
    {
        __delay_ms(200);
        user_pass[PASSWORD_LENGTH] = '\0';

        if (my_strcmp(user_pass, system_password) == 0)
        {
            /* Reset authentication state before entering menu */
            login_index = 0U;
            login_delay = 0U;
            attempts_left = MAX_LOGIN_ATTEMPTS;

            clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
            clcd_print(" Login Success! ", LINE1(0));
            __delay_ms(1000);
            clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
            *state = STATE_MENU;
        }
        else
        {
            char attempt_msg[17] = "Attempts left: 0";

            if (attempts_left > 0U)
            {
                attempts_left--;
            }
            attempt_msg[15] = (char)(attempts_left + '0');

            clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
            clcd_print(" Wrong Password ", LINE1(0));
            clcd_print(attempt_msg, LINE2(0));
            __delay_ms(1000);

            if (attempts_left == 0U)
            {
                lock_flag = 1U;
                lock_remaining = LOCKOUT_DURATION_SEC;
            }

            login_index = 0U;
            login_delay = 0U;
            clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
        }
    }
}

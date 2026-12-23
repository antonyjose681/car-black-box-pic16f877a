/**
 * @file    main.c
 * @brief   Entry point and top-level state machine for the PIC16F877A Car Black Box.
 */

/* PIC16F877A Configuration Bits */
#pragma config FOSC  = HS       /* High-Speed Crystal Oscillator (20 MHz) */
#pragma config WDTE  = OFF      /* Watchdog Timer Disabled */
#pragma config PWRTE = ON       /* Power-up Timer Enabled */
#pragma config BOREN = ON       /* Brown-out Reset Enabled */
#pragma config LVP   = OFF      /* Low-Voltage ICSP Disabled (frees RB3 for SW4) */
#pragma config CPD   = OFF      /* Data EEPROM Code Protection Off */
#pragma config WRT   = OFF      /* Flash Program Memory Write Protection Off */
#pragma config CP    = OFF      /* Flash Program Memory Code Protection Off */

#include "main.h"

/* System Password (loaded from external EEPROM on boot) */
char system_password[PASSWORD_LENGTH + 1] = DEFAULT_PASSWORD;

static void init_config(void)
{
    /* Initialize ADC first so ADCON1 configures PORTE (RE1/RE2) as digital I/O
     * before the CLCD driver toggles RS and EN pins.
     */
    init_adc();
    init_clcd();
    init_digital_keypad();
    init_i2c(I2C_BAUD_RATE);
    init_ds1307();
    init_uart();
    storage_init(system_password);
}

void main(void)
{
    SystemState state = STATE_DASHBOARD;
    unsigned char key;
    MenuOption menu_option;

    init_config();

    while (1)
    {
        switch (state)
        {
            case STATE_DASHBOARD:
                key = read_digital_keypad(STATE);
                if (key == SW4)
                {
                    reset_login_state();
                    state = STATE_LOGIN;
                    clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
                }
                else
                {
                    dashboard(key);
                }
                break;

            case STATE_LOGIN:
                key = read_digital_keypad(STATE);
                login_screen(key, &state);
                break;

            case STATE_MENU:
                menu_option = menu_screen();
                switch (menu_option)
                {
                    case MENU_VIEW_LOG:
                        view_log();
                        break;

                    case MENU_CLEAR_LOG:
                        clear_log();
                        break;

                    case MENU_DOWNLOAD_LOG:
                        download_log();
                        break;

                    case MENU_SET_TIME:
                        set_rtc_time();
                        break;

                    case MENU_CHANGE_PWD:
                        change_password(system_password);
                        break;

                    case MENU_EXIT:
                    default:
                        state = STATE_DASHBOARD;
                        clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
                        break;
                }
                break;

            default:
                state = STATE_DASHBOARD;
                break;
        }
    }
}

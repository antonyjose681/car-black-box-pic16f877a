/**
 * @file    change_password.c
 * @brief   Two-step password update UI with persistent EEPROM storage.
 */

#include "main.h"

void change_password(char *main_pwd)
{
    char new_pwd[PASSWORD_LENGTH + 1] = "____";
    char confirm_pwd[PASSWORD_LENGTH + 1] = "____";
    unsigned char field = 0U;
    unsigned char stage = 0U;   /* 0: Enter new password, 1: Confirm password */
    unsigned char key, i;
    unsigned short blink = 0U;

    clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
    clcd_print("  NEW PASSWORD  ", LINE1(0));

    while (1)
    {
        key = read_digital_keypad(STATE);

        /* Cancel and return to menu without saving */
        if ((key == SW5) || (key == SW4))
        {
            clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
            return;
        }

        if (++blink >= 10U)
        {
            blink = 0U;
        }

        /* Input Handling: SW1 = '0', SW2 = '1' */
        if ((key == SW1) || (key == SW2))
        {
            char bit = (key == SW1) ? '0' : '1';

            if (stage == 0U)
            {
                new_pwd[field] = bit;
            }
            else
            {
                confirm_pwd[field] = bit;
            }

            clcd_putch('*', LINE2(6U + field));
            field++;

            if (field >= PASSWORD_LENGTH)
            {
                __delay_ms(200);
                if (stage == 0U)
                {
                    /* Advance to confirmation entry */
                    stage = 1U;
                    field = 0U;
                    clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
                    clcd_print("  RE-ENTER PWD  ", LINE1(0));
                }
                else
                {
                    new_pwd[PASSWORD_LENGTH] = '\0';
                    confirm_pwd[PASSWORD_LENGTH] = '\0';

                    if (my_strcmp(new_pwd, confirm_pwd) == 0)
                    {
                        for (i = 0U; i < PASSWORD_LENGTH; i++)
                        {
                            main_pwd[i] = new_pwd[i];
                        }
                        main_pwd[PASSWORD_LENGTH] = '\0';

                        /* Persist updated password across power cycles */
                        storage_save_password(main_pwd);

                        clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
                        clcd_print(" Password Saved ", LINE1(0));
                        __delay_ms(2000);
                        clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
                        return;
                    }
                    else
                    {
                        clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
                        clcd_print("   MISMATCH!    ", LINE1(0));
                        clcd_print("   Try Again    ", LINE2(0));
                        __delay_ms(2000);

                        for (i = 0U; i < PASSWORD_LENGTH; i++)
                        {
                            new_pwd[i] = '_';
                            confirm_pwd[i] = '_';
                        }
                        field = 0U;
                        stage = 0U;
                        clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
                        clcd_print("  NEW PASSWORD  ", LINE1(0));
                    }
                }
            }
        }

        /* Render masked password digits and blinking active cursor */
        {
            unsigned char cursor = (field < PASSWORD_LENGTH) ? field : (PASSWORD_LENGTH - 1U);
            for (i = 0U; i < PASSWORD_LENGTH; i++)
            {
                char ch = (stage == 0U) ? new_pwd[i] : confirm_pwd[i];

                if ((i == cursor) && (blink < 5U))
                {
                    clcd_putch(' ', LINE2(6U + i));
                }
                else
                {
                    clcd_putch((ch == '_') ? '_' : '*', LINE2(6U + i));
                }
            }
        }
    }
}

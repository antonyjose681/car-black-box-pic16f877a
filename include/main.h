/**
 * @file    main.h
 * @brief   Main application header integrating peripheral drivers and UI state machine.
 */

#ifndef MAIN_H
#define MAIN_H

#include <xc.h>
#include "config.h"
#include "adc.h"
#include "digital_keypad.h"
#include "clcd.h"
#include "i2c.h"
#include "ds1307.h"
#include "external_eeprom.h"
#include "uart.h"
#include "storage.h"

/* Top-Level System Operating Modes */
typedef enum {
    STATE_DASHBOARD = 0,
    STATE_LOGIN     = 1,
    STATE_MENU      = 2
} SystemState;

/* Authorized Menu Option IDs */
typedef enum {
    MENU_VIEW_LOG     = 1,
    MENU_CLEAR_LOG    = 2,
    MENU_DOWNLOAD_LOG = 3,
    MENU_SET_TIME     = 4,
    MENU_CHANGE_PWD   = 5,
    MENU_EXIT         = 6
} MenuOption;

/* Application Navigation & Authentication */
void dashboard(unsigned char key);
void login_screen(unsigned char key, SystemState *state);
void reset_login_state(void);
MenuOption menu_screen(void);

/* Log Management */
void view_log(void);
void clear_log(void);
void download_log(void);

/* System Configuration */
void set_rtc_time(void);
void change_password(char *main_pwd);

/* Utility */
int my_strcmp(const char *str1, const char *str2);

#endif /* MAIN_H */

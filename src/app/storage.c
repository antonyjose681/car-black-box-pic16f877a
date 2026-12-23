/**
 * @file    storage.c
 * @brief   Persistent AT24C02 EEPROM manager for FIFO event logs and system password.
 */

#include "external_eeprom.h"
#include "storage.h"

static unsigned char log_write_idx = 0U;
static unsigned char log_count = 0U;

void storage_init(char *pwd_out)
{
    unsigned char i;
    unsigned char magic = read_external_eeprom(EEPROM_MAGIC_ADDR);

    if (magic != EEPROM_MAGIC_VALUE)
    {
        /* First boot or uninitialized EEPROM: initialize metadata and default password */
        log_write_idx = 0U;
        log_count = 0U;
        write_external_eeprom(EEPROM_LOG_IDX_ADDR, log_write_idx);
        write_external_eeprom(EEPROM_LOG_CNT_ADDR, log_count);

        for (i = 0U; i < PASSWORD_LENGTH; i++)
        {
            pwd_out[i] = DEFAULT_PASSWORD[i];
            write_external_eeprom((unsigned char)(EEPROM_PWD_BASE_ADDR + i),
                                  (unsigned char)pwd_out[i]);
        }
        pwd_out[PASSWORD_LENGTH] = '\0';

        /* Commit magic signature last so interrupted initialization recovers cleanly */
        write_external_eeprom(EEPROM_MAGIC_ADDR, EEPROM_MAGIC_VALUE);
    }
    else
    {
        unsigned char pwd_valid = 1U;

        log_write_idx = read_external_eeprom(EEPROM_LOG_IDX_ADDR);
        log_count = read_external_eeprom(EEPROM_LOG_CNT_ADDR);

        /* Defensive sanity check on persisted indices */
        if ((log_write_idx >= MAX_LOGS) || (log_count > MAX_LOGS))
        {
            log_write_idx = 0U;
            log_count = 0U;
            write_external_eeprom(EEPROM_LOG_IDX_ADDR, log_write_idx);
            write_external_eeprom(EEPROM_LOG_CNT_ADDR, log_count);
        }

        /* Load persisted 4-digit password and validate characters ('0' or '1') */
        for (i = 0U; i < PASSWORD_LENGTH; i++)
        {
            char ch = (char)read_external_eeprom((unsigned char)(EEPROM_PWD_BASE_ADDR + i));
            if ((ch != '0') && (ch != '1'))
            {
                pwd_valid = 0U;
            }
            pwd_out[i] = ch;
        }
        pwd_out[PASSWORD_LENGTH] = '\0';

        if (!pwd_valid)
        {
            for (i = 0U; i < PASSWORD_LENGTH; i++)
            {
                pwd_out[i] = DEFAULT_PASSWORD[i];
            }
            storage_save_password(pwd_out);
        }
    }
}

void storage_store_event(const char *time_str, const char *event_str, const char *speed_str)
{
    unsigned char addr = (unsigned char)(EEPROM_LOG_BASE_ADDR + (log_write_idx * LOG_ENTRY_SIZE));
    unsigned char i;

    /* Write HHMMSS (6 bytes, skipping colons at indices 2 and 5) */
    for (i = 0U; i < 8U; i++)
    {
        if ((i != 2U) && (i != 5U))
        {
            write_external_eeprom(addr++, (unsigned char)time_str[i]);
        }
    }

    /* Write 2-byte event signature */
    write_external_eeprom(addr++, (unsigned char)event_str[0]);
    write_external_eeprom(addr++, (unsigned char)event_str[1]);

    /* Write 2-byte ASCII speed */
    write_external_eeprom(addr++, (unsigned char)speed_str[0]);
    write_external_eeprom(addr++, (unsigned char)speed_str[1]);

    /* Advance circular buffer pointer while preserving valid count */
    log_write_idx = (unsigned char)((log_write_idx + 1U) % MAX_LOGS);
    if (log_count < MAX_LOGS)
    {
        log_count++;
    }

    write_external_eeprom(EEPROM_LOG_IDX_ADDR, log_write_idx);
    write_external_eeprom(EEPROM_LOG_CNT_ADDR, log_count);
}

unsigned char storage_get_log_count(void)
{
    return log_count;
}

unsigned char storage_read_event(unsigned char chronological_index, EventLog *entry)
{
    unsigned char oldest_slot;
    unsigned char physical_slot;
    unsigned char addr;

    if (chronological_index >= log_count)
    {
        return 0U;
    }

    /* Locate oldest entry in FIFO ring buffer */
    oldest_slot = (log_count < MAX_LOGS) ? 0U : log_write_idx;
    physical_slot = (unsigned char)((oldest_slot + chronological_index) % MAX_LOGS);
    addr = (unsigned char)(EEPROM_LOG_BASE_ADDR + (physical_slot * LOG_ENTRY_SIZE));

    /* Read timestamp HH:MM:SS */
    entry->time[0] = (char)read_external_eeprom(addr++);
    entry->time[1] = (char)read_external_eeprom(addr++);
    entry->time[2] = ':';
    entry->time[3] = (char)read_external_eeprom(addr++);
    entry->time[4] = (char)read_external_eeprom(addr++);
    entry->time[5] = ':';
    entry->time[6] = (char)read_external_eeprom(addr++);
    entry->time[7] = (char)read_external_eeprom(addr++);
    entry->time[8] = '\0';

    /* Read 2-char event code */
    entry->event[0] = (char)read_external_eeprom(addr++);
    entry->event[1] = (char)read_external_eeprom(addr++);
    entry->event[2] = '\0';

    /* Read 2-digit speed */
    entry->speed[0] = (char)read_external_eeprom(addr++);
    entry->speed[1] = (char)read_external_eeprom(addr++);
    entry->speed[2] = '\0';

    return 1U;
}

void storage_clear_logs(void)
{
    log_write_idx = 0U;
    log_count = 0U;
    write_external_eeprom(EEPROM_LOG_IDX_ADDR, log_write_idx);
    write_external_eeprom(EEPROM_LOG_CNT_ADDR, log_count);
}

void storage_save_password(const char *new_pwd)
{
    unsigned char i;

    for (i = 0U; i < PASSWORD_LENGTH; i++)
    {
        write_external_eeprom((unsigned char)(EEPROM_PWD_BASE_ADDR + i),
                              (unsigned char)new_pwd[i]);
    }
}

/**
 * @file    storage.h
 * @brief   Persistent EEPROM circular event-log and password storage manager.
 */

#ifndef STORAGE_H
#define STORAGE_H

#include "config.h"

/**
 * @brief Decoded event log record returned by storage_read_event().
 */
typedef struct {
    char time[9];   /* "HH:MM:SS\0" */
    char event[3];  /* 2-char event code, e.g. "ON", "G1", "C \0" */
    char speed[3];  /* 2-digit speed string, e.g. "45\0" */
} EventLog;

/**
 * @brief Initialize EEPROM metadata on first boot or load existing state & password.
 * @param pwd_out 5-byte buffer to receive the persisted 4-digit null-terminated password.
 */
void storage_init(char *pwd_out);

/**
 * @brief Append an event record to the 10-entry FIFO circular buffer in external EEPROM.
 * @param time_str  "HH:MM:SS" timestamp string.
 * @param event_str 2-character event signature (e.g., "ON", "G1", "C ").
 * @param speed_str 2-digit ASCII speed string ("00" - "99").
 */
void storage_store_event(const char *time_str, const char *event_str, const char *speed_str);

/**
 * @brief Return the number of valid events currently stored (0 .. MAX_LOGS).
 */
unsigned char storage_get_log_count(void);

/**
 * @brief Read a chronological event log entry (0 = oldest, count-1 = newest).
 * @param chronological_index Index in [0, storage_get_log_count() - 1].
 * @param entry               Output struct populated with formatted fields.
 * @return 1 on success, 0 if index is out of range.
 */
unsigned char storage_read_event(unsigned char chronological_index, EventLog *entry);

/**
 * @brief Clear all logged events by resetting circular buffer metadata in EEPROM.
 */
void storage_clear_logs(void);

/**
 * @brief Persist a new 4-digit system password to external EEPROM.
 * @param new_pwd Null-terminated 4-character password string.
 */
void storage_save_password(const char *new_pwd);

#endif /* STORAGE_H */

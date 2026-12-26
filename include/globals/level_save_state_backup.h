#ifndef GLOBALS_LEVEL_SAVE_STATE_BACKUP_H
#define GLOBALS_LEVEL_SAVE_STATE_BACKUP_H
#include "common.h"

/* The record of g_level_l01_save_state, g_level_save_state_backup: collected array. */
typedef struct LevelSaveStateBackup {
    /* 0x000 */ u8 pad_000[0x464];
    /* 0x464 */ u8 locked[1];
} LevelSaveStateBackup;

#endif

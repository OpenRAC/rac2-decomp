#ifndef GLOBALS_LOCK_UPDATE_PAUSE_MENU_STATE_H
#define GLOBALS_LOCK_UPDATE_PAUSE_MENU_STATE_H
#include "common.h"

/* The record of g_lock_update_pause_menu_state. */
typedef struct LockUpdatePauseMenuState {
    /* 0x000 */ u8 pad_000[0x14];
    /* 0x014 */ char *object;
    /* 0x018 */ s32 unk_018;
    /* 0x01C */ u8 pad_01C[0xC8];
    /* 0x0E4 */ s32 clear;
} LockUpdatePauseMenuState;

#endif

#ifndef GLOBALS_PATH_SHOOTER_STATE_H
#define GLOBALS_PATH_SHOOTER_STATE_H
#include "common.h"

/* The record of g_path_shooter_state: fields compared. */
typedef struct PathShooterState {
    /* 0x000 */ u8 pad_000[0x24];
    /* 0x024 */ s32 unk_024;
    /* 0x028 */ u8 pad_028[0x40];
    /* 0x068 */ s32 unk_068;
    /* 0x06C */ s16 f6_c;
    /* 0x06E */ u8 pad_06E[0x4];
    /* 0x072 */ s16 unk_072;
} PathShooterState;

#endif

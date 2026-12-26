#ifndef GLOBALS_SCENE_MUSIC_STATE_H
#define GLOBALS_SCENE_MUSIC_STATE_H
#include "common.h"

/* The record of g_scene_music_state. */
typedef struct SceneMusicState {
    /* 0x000 */ u8 pad_000[0x4];
    /* 0x004 */ s16 mode;
    /* 0x006 */ u8 pad_006[0x1E];
    /* 0x024 */ s32 pending;
    /* 0x028 */ s32 count;
    /* 0x02C */ u8 pad_02C[0x3C];
    /* 0x068 */ s32 busy;
    /* 0x06C */ s16 progress;
    /* 0x06E */ u8 pad_06E[0x4];
    /* 0x072 */ u16 state;
} SceneMusicState;

#endif

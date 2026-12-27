#ifndef GLOBALS_GORN_STAGE_STATE_H
#define GLOBALS_GORN_STAGE_STATE_H
#include "common.h"

/* The record of g_scene_playback_state_l15: count objects frame busy. */
typedef struct GornStageState {
    /* 0x000 */ u8 pad_000[0x30];
    /* 0x030 */ s32 busy;
    /* 0x034 */ s32 frame;
    /* 0x038 */ u8 pad_038[0xC];
    /* 0x044 */ s16 count;
    /* 0x046 */ u8 pad_046[0x146];
    /* 0x18C */ char *objects[4];
} GornStageState;

#endif

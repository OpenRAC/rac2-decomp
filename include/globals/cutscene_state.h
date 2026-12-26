#ifndef GLOBALS_CUTSCENE_STATE_H
#define GLOBALS_CUTSCENE_STATE_H
#include "common.h"

/* The record of g_cutscene_l19_state: count items state frame. */
typedef struct CutsceneState {
    /* 0x000 */ u8 pad_000[0x30];
    /* 0x030 */ s32 state;
    /* 0x034 */ s32 frame;
    /* 0x038 */ u8 pad_038[0xC];
    /* 0x044 */ s16 count;
    /* 0x046 */ u8 pad_046[0x146];
    /* 0x18C */ char *items[1];
} CutsceneState;

#endif

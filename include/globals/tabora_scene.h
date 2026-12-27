#ifndef GLOBALS_TABORA_SCENE_H
#define GLOBALS_TABORA_SCENE_H
#include "common.h"

/* The record of g_scene_playback_state_l08: TaboraScene struct. */
typedef struct TaboraScene {
    /* 0x000 */ u8 pad_000[0x30];
    /* 0x030 */ s32 phase;
    /* 0x034 */ s32 frame;
    /* 0x038 */ u8 pad_038[0xC];
    /* 0x044 */ s16 count;
    /* 0x046 */ u8 pad_046[0x146];
    /* 0x18C */ s32 items[8];
} TaboraScene;

#endif

#ifndef GLOBALS_CUTSCENE_STATE_DATA_H
#define GLOBALS_CUTSCENE_STATE_DATA_H
#include "common.h"

/* The record of g_scene_playback_state_l17: phase frame actor. */
typedef struct CutsceneStateData {
    /* 0x000 */ u8 pad_000[0x30];
    /* 0x030 */ s32 phase;
    /* 0x034 */ s32 frame;
    /* 0x038 */ u8 pad_038[0x15C];
    /* 0x194 */ char *actor;
} CutsceneStateData;

#endif

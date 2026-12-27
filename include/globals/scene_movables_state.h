#ifndef GLOBALS_SCENE_MOVABLES_STATE_H
#define GLOBALS_SCENE_MOVABLES_STATE_H
#include "common.h"

/* The record of g_scene_playback_state_l18: Scene18 count objects mode timer. */
typedef struct SceneMovablesState {
    /* 0x000 */ u8 pad_000[0x30];
    /* 0x030 */ s32 mode;
    /* 0x034 */ s32 timer;
    /* 0x038 */ u8 pad_038[0xC];
    /* 0x044 */ s16 count;
    /* 0x046 */ u8 pad_046[0x146];
    /* 0x18C */ u8 *objects[256];
} SceneMovablesState;

#endif

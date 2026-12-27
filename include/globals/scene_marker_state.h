#ifndef GLOBALS_SCENE_MARKER_STATE_H
#define GLOBALS_SCENE_MARKER_STATE_H
#include "common.h"

/* The record of g_scene_playback_state_l10: Scene mode, frame, count. */
typedef struct SceneMarkerState {
    /* 0x000 */ u8 pad_000[0x30];
    /* 0x030 */ s32 mode;
    /* 0x034 */ s32 frame;
    /* 0x038 */ u8 pad_038[0xC];
    /* 0x044 */ s16 count;
    /* 0x046 */ u8 pad_046[0xA];
    /* 0x050 */ u8 *target;
    /* 0x054 */ u8 pad_054[0x138];
    /* 0x18C */ char *objects[3];
} SceneMarkerState;

#endif

#ifndef GLOBALS_SHIP_TRAIL_STATE_H
#define GLOBALS_SHIP_TRAIL_STATE_H
#include "common.h"

/* The record of g_scene_playback_state_l01: mode entries. */
typedef struct ShipTrailState {
    /* 0x000 */ u8 pad_000[0x30];
    /* 0x030 */ s32 mode;
    /* 0x034 */ s32 frame;
    /* 0x038 */ u8 pad_038[0xC];
    /* 0x044 */ s16 count;
    /* 0x046 */ u8 pad_046[0xA];
    /* 0x050 */ s32 mesh;
    /* 0x054 */ u8 pad_054[0x138];
    /* 0x18C */ s32 *entries[4];
} ShipTrailState;

#endif

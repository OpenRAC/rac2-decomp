#ifndef GLOBALS_FOLLOWED_POINTS_STATE_H
#define GLOBALS_FOLLOWED_POINTS_STATE_H
#include "common.h"

/* The record of g_scene_playback_state_l07: type obj slot fields. */
typedef struct FollowedPointsState {
    /* 0x000 */ u8 pad_000[0x30];
    /* 0x030 */ s32 type;
    /* 0x034 */ s32 timer;
    /* 0x038 */ u8 pad_038[0x18];
    /* 0x050 */ void *matrix;
    /* 0x054 */ u8 pad_054[0x138];
    /* 0x18C */ s32 colors[4];
    /* 0x19C */ void *obj;
} FollowedPointsState;

#endif

#ifndef GLOBALS_TRAIL_SLICE_STATE_H
#define GLOBALS_TRAIL_SLICE_STATE_H
#include "common.h"

/* The record of g_scene_playback_state_l12: mesh state. */
typedef struct TrailSliceState {
    /* 0x000 */ s8 unk_000[48];
    /* 0x030 */ s32 mode;
    /* 0x034 */ s32 event;
    /* 0x038 */ s8 unk_038[12];
    /* 0x044 */ s16 count;
    /* 0x046 */ s8 unk_046[326];
    /* 0x18C */ char *objects[5];
    /* 0x1A0 */ char *emitters[2];
} TrailSliceState;

#endif

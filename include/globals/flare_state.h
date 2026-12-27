#ifndef GLOBALS_FLARE_STATE_H
#define GLOBALS_FLARE_STATE_H
#include "common.h"

/* The record of g_lens_flare_state_l00: FlareState active intensity texture. */
typedef struct FlareState {
    /* 0x000 */ void *target;
    /* 0x004 */ s32 active;
    /* 0x008 */ f32 intensity;
    /* 0x00C */ u8 pad_00C[0x4];
    /* 0x010 */ s16 alpha[16];
    /* 0x030 */ s16 texture[16];
    /* 0x050 */ u32 color[16];
    /* 0x090 */ f32 offset[16];
    /* 0x0D0 */ f32 scale[16];
} FlareState;

#endif

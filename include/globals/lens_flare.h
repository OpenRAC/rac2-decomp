#ifndef GLOBALS_LENS_FLARE_H
#define GLOBALS_LENS_FLARE_H
#include "common.h"

/* The record of g_lens_flare: lens flare state struct (was gLensFlare). */
typedef struct LensFlare {
    /* 0x000 */ void *object;
    /* 0x004 */ s32 state;
    /* 0x008 */ f32 intensity;
    /* 0x00C */ u8 pad_00C[0x4];
    /* 0x010 */ s16 alpha[16];
    /* 0x030 */ s16 tex[16];
    /* 0x050 */ s32 color[16];
    /* 0x090 */ f32 dist[16];
    /* 0x0D0 */ f32 scale[16];
} LensFlare;

#endif

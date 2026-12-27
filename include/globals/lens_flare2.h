#ifndef GLOBALS_LENS_FLARE2_H
#define GLOBALS_LENS_FLARE2_H
#include "common.h"

/* The record of g_lens_flare_state_l08: LensFlare struct. */
typedef struct LensFlare2 {
    /* 0x000 */ void *moby;
    /* 0x004 */ s32 state;
    /* 0x008 */ u8 unk_008[8];
    /* 0x010 */ s16 alpha[16];
    /* 0x030 */ s16 tex[16];
    /* 0x050 */ s32 color[16];
    /* 0x090 */ f32 dist[16];
    /* 0x0D0 */ f32 scale[16];
} LensFlare2;

#endif

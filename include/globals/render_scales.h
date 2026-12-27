#ifndef GLOBALS_RENDER_SCALES_H
#define GLOBALS_RENDER_SCALES_H
#include "common.h"

/* The record of g_view_params_l01: scale0 scale1. */
typedef struct RenderScales {
    /* 0x000 */ u8 pad_000[0xB0];
    /* 0x0B0 */ f32 unk_0B0;
    /* 0x0B4 */ u8 pad_0B4[0x174];
    /* 0x228 */ f32 scale0;
    /* 0x22C */ f32 scale1;
} RenderScales;

#endif

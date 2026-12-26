#ifndef GLOBALS_HUD_FLOAT_PARAMS_H
#define GLOBALS_HUD_FLOAT_PARAMS_H
#include "common.h"

/* The record of g_hud_float_params: float array index 44 scale. */
typedef struct HudFloatParams {
    /* 0x000 */ u8 pad_000[0xB0];
    /* 0x0B0 */ f32 scale;
    /* 0x0B4 */ u8 pad_0B4[0x164];
    /* 0x218 */ f32 fog_near;
    /* 0x21C */ f32 fog_far;
    /* 0x220 */ u8 pad_220[0x8];
    /* 0x228 */ f32 fog_near_intensity;
    /* 0x22C */ f32 fog_far_intensity;
    /* 0x230 */ s32 fog_color_r;
    /* 0x234 */ s32 fog_color_g;
    /* 0x238 */ s32 fog_color_b;
    /* 0x23C */ s32 background_r;
    /* 0x240 */ s32 background_g;
    /* 0x244 */ s32 background_b;
} HudFloatParams;

#endif

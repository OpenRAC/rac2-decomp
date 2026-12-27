#ifndef GLOBALS_FOG_COLOR_H
#define GLOBALS_FOG_COLOR_H
#include "common.h"

/* The record of g_display_config, g_fog_color_red: FogPresetView with rgb written. */
typedef struct FogColor {
    /* 0x000 */ u8 r;
    /* 0x001 */ u8 g;
    /* 0x002 */ u8 b;
    /* 0x003 */ u8 pad_003[0x1];
    /* 0x004 */ f32 near;
    /* 0x008 */ f32 far;
    /* 0x00C */ f32 near_value;
    /* 0x010 */ f32 far_value;
} FogColor;

#endif

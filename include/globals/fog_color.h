#ifndef GLOBALS_FOG_COLOR_H
#define GLOBALS_FOG_COLOR_H
#include "common.h"

/* The record of g_display_config, g_fog_color: FogPresetView with rgb written. */
typedef struct FogColor {
    /* 0x000 */ u8 unk_000;
    /* 0x001 */ u8 unk_001;
    /* 0x002 */ u8 unk_002;
    /* 0x003 */ u8 pad_003[0x1];
    /* 0x004 */ f32 unk_004;
    /* 0x008 */ f32 unk_008;
    /* 0x00C */ f32 unk_00C;
    /* 0x010 */ f32 unk_010;
} FogColor;

#endif

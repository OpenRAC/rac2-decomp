#ifndef STRUCTS_RENDER_GFX_DRAW_THRUSTER_GLOW_H
#define STRUCTS_RENDER_GFX_DRAW_THRUSTER_GLOW_H

#include "common.h"

/* The private data of the object, as far as this file uses it. */
typedef struct GfxDraw18Vars {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ u8 pad_3C[0x1C];
    /* 0x58 */ s32 texture;
    /* 0x5C */ u8 pad_5C[0x4];
    /* 0x60 */ f32 angle_60;
    /* 0x64 */ f32 angle_64;
    /* 0x68 */ f32 angle_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ u8 pad_70[0x30];
    /* 0xA0 */ s32 timer;
} GfxDraw18Vars;

#endif

#ifndef PVARS_COLOR_H
#define PVARS_COLOR_H

#include "common.h"

/*
 * Class 3305.
 * Its update: color_l00_fade_update.
 */
typedef struct ColorVars {
    /* 0x00 */ s32 group;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 angle;
    /* 0x10 */ s32 red;
    /* 0x14 */ s32 target_14;
    /* 0x18 */ s32 target_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21;
    /* 0x22 */ u8 unk_22;
    /* 0x23 */ u8 unk_23;
    /* 0x24 */ u8 unk_24;
    /* 0x25 */ u8 unk_25;
    /* 0x26 */ u8 unk_26;
    /* 0x27 */ u8 unk_27;
    /* 0x28 */ u8 unk_28;
    /* 0x29 */ u8 unk_29;
    /* 0x2A */ u8 unk_2A;
    /* 0x2B */ u8 unk_2B;
    /* 0x2C */ u8 unk_2C;
    /* 0x2D */ u8 unk_2D;
    /* 0x2E */ u8 pad_2E[0x2];
    /* 0x30 */ s32 color_a;
    /* 0x34 */ s32 color_b;
    /* 0x38 */ u8 pad_38[0x8];
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ u8 pad_4C[0x18];
    /* 0x64 */ s32 cuboid_index;
    /* 0x68 */ s32 stamp;
    /* 0x6C */ s32 unk_6C;
} ColorVars;

typedef char ColorVarsSizeCheck[(sizeof(ColorVars) == 0x70) ? 1 : -1];

#endif /* PVARS_COLOR_H */

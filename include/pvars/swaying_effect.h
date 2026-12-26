#ifndef PVARS_SWAYING_EFFECT_H
#define PVARS_SWAYING_EFFECT_H

#include "common.h"

/*
 * Class 4535.
 * Its update: swaying_effect_update.
 */
typedef struct SwayingEffectVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ s32 timer;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 height;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ u8 unk_4C;
    /* 0x4D */ u8 unk_4D;
    /* 0x4E */ u8 unk_4E;
    /* 0x4F */ u8 unk_4F;
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ u32 unk_58;
} SwayingEffectVars;

#endif /* PVARS_SWAYING_EFFECT_H */

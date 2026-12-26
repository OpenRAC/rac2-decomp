#ifndef PVARS_SPINNING_EFFECT_H
#define PVARS_SPINNING_EFFECT_H

#include "common.h"

/*
 * Class 3642.
 * Its update: spinning_effect_update.
 */
typedef struct SpinningEffectVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 axis[3];
    /* 0x1C */ f32 angle_1C;
    /* 0x20 */ u32 owner;
    /* 0x24 */ u8 pad_24[0x6];
    /* 0x2A */ s16 staggered;
    /* 0x2C */ f32 dist;
    /* 0x30 */ u8 pad_30[0x10];
    /* 0x40 */ u16 unk_40[4];
    /* 0x48 */ u8 pad_48[0x4];
    /* 0x4C */ f32 angle;
} SpinningEffectVars;

#endif /* PVARS_SPINNING_EFFECT_H */

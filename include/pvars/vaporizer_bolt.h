#ifndef PVARS_VAPORIZER_BOLT_H
#define PVARS_VAPORIZER_BOLT_H

#include "common.h"

/*
 * Class 3319.
 * Its update: vaporizer_bolt_update.
 */
typedef struct VaporizerBoltVars {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ s16 unk_18;
    /* 0x1A */ s16 unk_1A;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ s16 unk_20;
    /* 0x22 */ u8 pad_22[0x6];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ u8 pad_2C[0x4];
    /* 0x30 */ f32 unk_30[4];
    /* 0x40 */ f32 unk_40[4];
} VaporizerBoltVars;

#endif /* PVARS_VAPORIZER_BOLT_H */

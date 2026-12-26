#ifndef PVARS_BOLT_CRANK_H
#define PVARS_BOLT_CRANK_H

#include "common.h"

/*
 * Class 2903.
 * Its update: UpdateBoltCrank.
 */
typedef struct BoltCrankVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ u8 pad_04[0x10];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ f32 unk_3C;
} BoltCrankVars;

typedef char BoltCrankVarsSizeCheck[(sizeof(BoltCrankVars) == 0x40) ? 1 : -1];

#endif /* PVARS_BOLT_CRANK_H */

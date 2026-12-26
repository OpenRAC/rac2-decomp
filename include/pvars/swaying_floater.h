#ifndef PVARS_SWAYING_FLOATER_H
#define PVARS_SWAYING_FLOATER_H

#include "common.h"

/*
 * Class 2851.
 * Its update: swaying_floater_update.
 */
typedef struct SwayingFloaterVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 pad_34[0x4];
    /* 0x38 */ f32 accel;
    /* 0x3C */ f32 max_speed;
} SwayingFloaterVars;

typedef char SwayingFloaterVarsSizeCheck[(sizeof(SwayingFloaterVars) == 0x40) ? 1 : -1];

#endif /* PVARS_SWAYING_FLOATER_H */

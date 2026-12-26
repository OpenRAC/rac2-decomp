#ifndef PVARS_SPINNING_OBJECT_H
#define PVARS_SPINNING_OBJECT_H

#include "common.h"

/*
 * Class 280.
 * Its update: follow_player_update.
 */
typedef struct SpinningObjectVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 ground;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ u8 pad_54[0x4];
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ u8 pad_5C[0x4];
} SpinningObjectVars;

typedef char SpinningObjectVarsSizeCheck[(sizeof(SpinningObjectVars) == 0x60) ? 1 : -1];

#endif /* PVARS_SPINNING_OBJECT_H */

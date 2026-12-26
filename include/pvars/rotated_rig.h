#ifndef PVARS_ROTATED_RIG_H
#define PVARS_ROTATED_RIG_H

#include "common.h"

/*
 * Class 4596.
 * Its update: rotated_rig_update.
 */
typedef struct RotatedRigVars {
    /* 0x000 */ s32 tie_group;
    /* 0x004 */ s32 moby_group;
    /* 0x008 */ s32 shrub_group;
    /* 0x00C */ s32 unk_00C;
    /* 0x010 */ f32 unk_010;
    /* 0x014 */ f32 unk_014;
    /* 0x018 */ f32 unk_018;
    /* 0x01C */ f32 unk_01C;
    /* 0x020 */ f32 unk_020;
    /* 0x024 */ f32 unk_024;
    /* 0x028 */ u8 pad_028[0x52];
    /* 0x07A */ u8 unk_07A;
    /* 0x07B */ u8 pad_07B[0x2];
    /* 0x07D */ u8 unk_07D;
    /* 0x07E */ u8 pad_07E[0xF52];
} RotatedRigVars;

typedef char RotatedRigVarsSizeCheck[(sizeof(RotatedRigVars) == 0xFD0) ? 1 : -1];

#endif /* PVARS_ROTATED_RIG_H */

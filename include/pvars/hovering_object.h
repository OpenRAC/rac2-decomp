#ifndef PVARS_HOVERING_OBJECT_H
#define PVARS_HOVERING_OBJECT_H

#include "common.h"

/*
 * Class 4697.
 * Its update: hovering_object_update.
 */
typedef struct HoveringObjectVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 origin[4];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ u8 pad_38[0x4];
    /* 0x3C */ s16 unk_3C;
    /* 0x3E */ s16 unk_3E;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s16 unk_48;
    /* 0x4A */ s16 timer;
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ u8 pad_54[0xC];
} HoveringObjectVars;

typedef char HoveringObjectVarsSizeCheck[(sizeof(HoveringObjectVars) == 0x60) ? 1 : -1];

#endif /* PVARS_HOVERING_OBJECT_H */

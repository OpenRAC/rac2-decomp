#ifndef PVARS_LINKED_H
#define PVARS_LINKED_H

#include "common.h"

/*
 * Class 4694.
 * Its update: UpdateLinkedMobyController.
 */
typedef struct LinkedVars {
    /* 0x00 */ f32 width;
    /* 0x04 */ f32 height;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u16 unk_14;
    /* 0x16 */ s8 unk_16;
    /* 0x17 */ s8 unk_17;
    /* 0x18 */ u8 pad_18[0x28];
    /* 0x40 */ s32 timer;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ f32 damage;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 pad_58[0x8];
} LinkedVars;

typedef char LinkedVarsSizeCheck[(sizeof(LinkedVars) == 0x60) ? 1 : -1];

#endif /* PVARS_LINKED_H */

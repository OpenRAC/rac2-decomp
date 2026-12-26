#ifndef PVARS_FALLING_OBJECT2852_H
#define PVARS_FALLING_OBJECT2852_H

#include "common.h"

/*
 * Class 2852.
 * Its update: falling_l01_object_update.
 */
typedef struct FallingObject2852Vars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 pad_14[0x4];
    /* 0x18 */ f32 blast;
} FallingObject2852Vars;

#endif /* PVARS_FALLING_OBJECT2852_H */

#ifndef PVARS_FALLING_OBJECT2852_H
#define PVARS_FALLING_OBJECT2852_H

#include "common.h"

/*
 * Class 2852.
 * Its update: falling_object_update_l01.
 */
typedef struct FallingObject2852Vars {
    /* 0x00 */ f32 velocity_x;
    /* 0x04 */ f32 velocity_y;
    /* 0x08 */ s32 velocity_z;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ s32 owner;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ f32 blast;
    /* 0x1C */ s32 unk_1C;
} FallingObject2852Vars;

#endif /* PVARS_FALLING_OBJECT2852_H */

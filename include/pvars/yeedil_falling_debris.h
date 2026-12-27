#ifndef PVARS_YEEDIL_FALLING_DEBRIS_H
#define PVARS_YEEDIL_FALLING_DEBRIS_H

#include "common.h"

/*
 * Class 4525.
 * Its update: falling_debris_update_l20.
 */
typedef struct YeedilFallingDebrisVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 fall_speed;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 drag;
    /* 0x14 */ f32 gravity;
    /* 0x18 */ f32 damage;
    /* 0x1C */ s32 frames_left;
} YeedilFallingDebrisVars;

#endif /* PVARS_YEEDIL_FALLING_DEBRIS_H */

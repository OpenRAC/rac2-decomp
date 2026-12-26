#ifndef PVARS_FLYING_SHOT_H
#define PVARS_FLYING_SHOT_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 4656.
 * Its update: flying_l23_shot_update.
 */
typedef struct FlyingShotVars {
    /* 0x00 */ f32 dir[4];
    /* 0x10 */ struct Moby *parent;
    /* 0x14 */ f32 radius;
    /* 0x18 */ u8 pad_18[0x8];
    /* 0x20 */ f32 size;
    /* 0x24 */ s32 frames;
    /* 0x28 */ u8 pad_28[0x8];
    /* 0x30 */ f32 vel_30;
    /* 0x34 */ f32 vel_34;
    /* 0x38 */ f32 vel_38;
    /* 0x3C */ f32 vel_3C;
} FlyingShotVars;

#endif /* PVARS_FLYING_SHOT_H */

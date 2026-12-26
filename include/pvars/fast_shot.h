#ifndef PVARS_FAST_SHOT_H
#define PVARS_FAST_SHOT_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 4663.
 * Its update: fast_shot_update.
 */
typedef struct FastShotVars {
    /* 0x00 */ f32 velocity[4];
    /* 0x10 */ struct Moby *parent;
    /* 0x14 */ f32 radius;
    /* 0x18 */ u8 pad_18[0x8];
    /* 0x20 */ f32 size;
    /* 0x24 */ s32 frames;
    /* 0x28 */ u8 pad_28[0x4];
    /* 0x2C */ s32 counter;
} FastShotVars;

#endif /* PVARS_FAST_SHOT_H */

#ifndef PVARS_RANDOMIZED_OBJECT_H
#define PVARS_RANDOMIZED_OBJECT_H

#include "common.h"

struct Moby;

/*
 * A piece that flies away, turning, and falls.
 * Its function: InitializeRandomizedObjectMotion.
 */
typedef struct RandomizedObjectVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 health;
    /* 0x24 */ s16 max_health;
    /* 0x26 */ u8 pad_26[0x8];
    /* 0x2E */ u8 targetable;
    /* 0x2F */ u8 pad_2F[0x271];
    /* 0x2A0 */ f32 velocity[4];
    /* 0x2B0 */ u8 pad_2B0[0x24];
    /* 0x2D4 */ f32 spin_rate;
    /* 0x2D8 */ u8 pad_2D8[0x8];
    /* 0x2E0 */ f32 limit;
    /* 0x2E4 */ s32 frames;
    /* 0x2E8 */ u8 pad_2E8[0x4];
    /* 0x2EC */ s16 bounces;
} RandomizedObjectVars;

#endif /* PVARS_RANDOMIZED_OBJECT_H */

#ifndef PVARS_BOUNCING_EXPLOSIVE_H
#define PVARS_BOUNCING_EXPLOSIVE_H

#include "common.h"

/*
 * Class 3315.
 * Its update: UpdateBouncingExplosive.
 */
typedef struct BouncingExplosiveVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 velocity[4];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 owner;
    /* 0x28 */ s16 timer;
    /* 0x2A */ s16 bounces;
    /* 0x2C */ f32 fade_step;
} BouncingExplosiveVars;

#endif /* PVARS_BOUNCING_EXPLOSIVE_H */

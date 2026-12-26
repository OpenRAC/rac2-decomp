#ifndef PVARS_SPARK_TRAIL_H
#define PVARS_SPARK_TRAIL_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 3422.
 * Its update: spark_trail_update.
 */
typedef struct SparkTrailVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 velocity[4];
    /* 0x30 */ u8 pad_30[0x4];
    /* 0x34 */ struct Moby *owner;
    /* 0x38 */ s32 life;
    /* 0x3C */ f32 life_step;
    /* 0x40 */ u8 pad_40[0x10];
    /* 0x50 */ f32 position[4];
} SparkTrailVars;

#endif /* PVARS_SPARK_TRAIL_H */

#ifndef PVARS_LARGE_SPARK_TRAIL_H
#define PVARS_LARGE_SPARK_TRAIL_H

#include "common.h"

/*
 * Class 3484.
 * Its update: large_spark_trail_update.
 */
typedef struct LargeSparkTrailVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 velocity[4];
    /* 0x30 */ u8 pad_30[0x4];
    /* 0x34 */ s32 owner;
    /* 0x38 */ s32 lifetime;
    /* 0x3C */ f32 life_step;
    /* 0x40 */ u8 pad_40[0x10];
    /* 0x50 */ f32 position[4];
} LargeSparkTrailVars;

#endif /* PVARS_LARGE_SPARK_TRAIL_H */

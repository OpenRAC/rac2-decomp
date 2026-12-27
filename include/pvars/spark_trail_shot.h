#ifndef PVARS_SPARK_TRAIL_SHOT_H
#define PVARS_SPARK_TRAIL_SHOT_H

#include "common.h"

/*
 * Its update: spark_trail_shot_update.
 */
typedef struct SparkTrailShotVars {
    /* 0x00 */ f32 position[4];
    /* 0x10 */ f32 direction[4];
    /* 0x20 */ u8 *attachment;
    /* 0x24 */ f32 growth;
    /* 0x28 */ f32 strength;
    /* 0x2C */ f32 phase;
    /* 0x30 */ f32 phase_step;
} SparkTrailShotVars;

#endif /* PVARS_SPARK_TRAIL_SHOT_H */

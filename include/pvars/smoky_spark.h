#ifndef PVARS_SMOKY_SPARK_H
#define PVARS_SMOKY_SPARK_H

#include "common.h"

struct Moby;

/*
 * A spark with smoke.
 * Its function: smoky_spark_effect_update.
 */
typedef struct SmokySparkVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ f32 scroll;
    /* 0x18 */ f32 speed;
} SmokySparkVars;

#endif /* PVARS_SMOKY_SPARK_H */

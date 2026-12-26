#ifndef PVARS_SPARK_SHOT_H
#define PVARS_SPARK_SHOT_H

#include "common.h"

/*
 * Class 2674.
 * Its update: spark_l03_shot_update.
 */
typedef struct SparkShotVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s16 timer;
    /* 0x12 */ s16 life;
    /* 0x14 */ s32 owner;
    /* 0x18 */ s32 damage;
} SparkShotVars;

#endif /* PVARS_SPARK_SHOT_H */

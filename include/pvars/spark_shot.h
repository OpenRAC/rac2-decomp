#ifndef PVARS_SPARK_SHOT_H
#define PVARS_SPARK_SHOT_H

#include "common.h"

/*
 * Class 2674.
 * Its update: spark_l03_shot_update.
 */
typedef struct SparkShotVars {
    /* 0x00 */ u8 pad_00[0x12];
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
} SparkShotVars;

#endif /* PVARS_SPARK_SHOT_H */

#ifndef PVARS_CLOUD_SPARKLE_H
#define PVARS_CLOUD_SPARKLE_H

#include "common.h"

/*
 * Class 4537.
 * Its update: cloud_sparkle_field_update.
 */
typedef struct CloudSparkleVars {
    /* 0x00 */ s32 sparkle_list;
    /* 0x04 */ f32 phase;
    /* 0x08 */ f32 phase_speed;
    /* 0x0C */ u8 pad_0C[0x4];
} CloudSparkleVars;

typedef char CloudSparkleVarsSizeCheck[(sizeof(CloudSparkleVars) == 0x10) ? 1 : -1];

#endif /* PVARS_CLOUD_SPARKLE_H */

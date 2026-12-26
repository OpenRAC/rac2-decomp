#ifndef PVARS_SPARK_LANE_H
#define PVARS_SPARK_LANE_H

#include "common.h"

/*
 * Class 2489.
 * Its update: spark_lane_update.
 */
typedef struct SparkLaneVars {
    /* 0x00 */ f32 lane_speed;
    /* 0x04 */ f32 phase;
    /* 0x08 */ u8 pad_08[0x8];
    /* 0x10 */ f32 radii[4];
    /* 0x20 */ f32 offsets[4];
    /* 0x30 */ f32 rates[4];
} SparkLaneVars;

typedef char SparkLaneVarsSizeCheck[(sizeof(SparkLaneVars) == 0x40) ? 1 : -1];

#endif /* PVARS_SPARK_LANE_H */

#ifndef PVARS_SPARK_LANE_H
#define PVARS_SPARK_LANE_H

#include "common.h"

/*
 * Class 2489.
 * Its update: spark_lane_update.
 */
typedef struct SparkLaneVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ u8 pad_08[0x38];
} SparkLaneVars;

typedef char SparkLaneVarsSizeCheck[(sizeof(SparkLaneVars) == 0x40) ? 1 : -1];

#endif /* PVARS_SPARK_LANE_H */

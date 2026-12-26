#ifndef PVARS_SPARK_BURST_ON_H
#define PVARS_SPARK_BURST_ON_H

#include "common.h"

/*
 * Class 2322.
 * Its update: spark_burst_on_hit_update.
 */
typedef struct SparkBurstOnVars {
    /* 0x00 */ s32 has_exploded;
    /* 0x04 */ s32 hit_moby;
    /* 0x08 */ u8 pad_08[0x8];
} SparkBurstOnVars;

typedef char SparkBurstOnVarsSizeCheck[(sizeof(SparkBurstOnVars) == 0x10) ? 1 : -1];

#endif /* PVARS_SPARK_BURST_ON_H */

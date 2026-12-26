#ifndef PVARS_SPARK_BURST_H
#define PVARS_SPARK_BURST_H

#include "common.h"

/*
 * Class 4346.
 * Its update: spark_l01_burst_update.
 */
typedef struct SparkBurstVars {
    /* 0x00 */ s32 unbreakable;
    /* 0x04 */ u8 pad_04[0xC];
} SparkBurstVars;

typedef char SparkBurstVarsSizeCheck[(sizeof(SparkBurstVars) == 0x10) ? 1 : -1];

#endif /* PVARS_SPARK_BURST_H */

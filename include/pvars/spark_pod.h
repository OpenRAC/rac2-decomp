#ifndef PVARS_SPARK_POD_H
#define PVARS_SPARK_POD_H

#include "common.h"

/*
 * Class 3731.
 * Its update: spark_pod_update.
 */
typedef struct SparkPodVars {
    /* 0x00 */ s32 unbreakable;
    /* 0x04 */ u8 pad_04[0xC];
} SparkPodVars;

typedef char SparkPodVarsSizeCheck[(sizeof(SparkPodVars) == 0x10) ? 1 : -1];

#endif /* PVARS_SPARK_POD_H */

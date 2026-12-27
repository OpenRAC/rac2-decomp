#ifndef PVARS_SPARK_BURST4874_H
#define PVARS_SPARK_BURST4874_H

#include "common.h"

/*
 * Class 4874.
 * Its update: spark_burst_update_l13.
 */
typedef struct SparkBurst4874Vars {
    /* 0x00 */ s32 unbreakable;
    /* 0x04 */ u8 pad_04[0xC];
} SparkBurst4874Vars;

typedef char SparkBurst4874VarsSizeCheck[(sizeof(SparkBurst4874Vars) == 0x10) ? 1 : -1];

#endif /* PVARS_SPARK_BURST4874_H */

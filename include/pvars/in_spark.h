#ifndef PVARS_IN_SPARK_H
#define PVARS_IN_SPARK_H

#include "common.h"

/*
 * Class 4879.
 * Its update: fade_in_spark_update.
 */
typedef struct InSparkVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 pad_04[0xC];
} InSparkVars;

typedef char InSparkVarsSizeCheck[(sizeof(InSparkVars) == 0x10) ? 1 : -1];

#endif /* PVARS_IN_SPARK_H */

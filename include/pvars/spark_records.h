#ifndef PVARS_SPARK_RECORDS_H
#define PVARS_SPARK_RECORDS_H

#include "common.h"

/*
 * Class 5022.
 * Its update: spark_l00_effect_update.
 */
typedef struct SparkRecordsVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ void *unk_08;
} SparkRecordsVars;

#endif /* PVARS_SPARK_RECORDS_H */

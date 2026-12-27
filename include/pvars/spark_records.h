#ifndef PVARS_SPARK_RECORDS_H
#define PVARS_SPARK_RECORDS_H

#include "common.h"

/*
 * Class 5022.
 * Its update: spark_effect_update_l00.
 */
typedef struct SparkRecordsVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 is_started;
    /* 0x08 */ void *parent_moby;
} SparkRecordsVars;

#endif /* PVARS_SPARK_RECORDS_H */

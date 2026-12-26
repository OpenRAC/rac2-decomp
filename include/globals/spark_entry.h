#ifndef GLOBALS_SPARK_ENTRY_H
#define GLOBALS_SPARK_ENTRY_H
#include "common.h"

/* One entry of g_spark_records: 100 x 0x40 spark records (was gSparkRecords_0022B0A0). */
typedef struct SparkEntry {
    /* 0x000 */ u8 pad_000[0x34];
    /* 0x034 */ s32 owner;
    /* 0x038 */ u8 pad_038[0x8];
} SparkEntry;

#endif

#ifndef GLOBALS_TARGET_SPARK_SLOTS_H
#define GLOBALS_TARGET_SPARK_SLOTS_H
#include "common.h"

/* One entry of g_target_spark_slots. */
typedef struct TargetSparkSlots {
    /* 0x000 */ s8 unk_000[24];
    /* 0x018 */ char *target;
    /* 0x01C */ s8 end[20];
} TargetSparkSlots;

#endif

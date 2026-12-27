#ifndef PVARS_SPARK_EFFECT_H
#define PVARS_SPARK_EFFECT_H

#include "common.h"

/*
 * Class 4529.
 * Its update: spark_effect_update_l06.
 */
typedef struct SparkEffectVars {
    /* 0x00 */ s32 stays_on;
    /* 0x04 */ u8 pad_04[0xC];
} SparkEffectVars;

typedef char SparkEffectVarsSizeCheck[(sizeof(SparkEffectVars) == 0x10) ? 1 : -1];

#endif /* PVARS_SPARK_EFFECT_H */

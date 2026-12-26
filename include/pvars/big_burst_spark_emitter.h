#ifndef PVARS_BIG_BURST_SPARK_EMITTER_H
#define PVARS_BIG_BURST_SPARK_EMITTER_H

#include "common.h"

/*
 * Class 4402.
 * Its update: big_burst_spark_emitter_update.
 */
typedef struct BigBurstSparkEmitterVars {
    /* 0x00 */ s32 delay;
    /* 0x04 */ s32 burst_delay;
} BigBurstSparkEmitterVars;

#endif /* PVARS_BIG_BURST_SPARK_EMITTER_H */

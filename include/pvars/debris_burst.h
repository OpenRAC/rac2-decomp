#ifndef PVARS_DEBRIS_BURST_H
#define PVARS_DEBRIS_BURST_H

#include "common.h"

/*
 * Class 4409.
 * Its update: debris_burst_update.
 */
typedef struct DebrisBurstVars {
    /* 0x00 */ s32 delay;
    /* 0x04 */ s32 burst_delay;
} DebrisBurstVars;

#endif /* PVARS_DEBRIS_BURST_H */

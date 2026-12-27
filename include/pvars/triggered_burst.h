#ifndef PVARS_TRIGGERED_BURST_H
#define PVARS_TRIGGERED_BURST_H

#include "common.h"

/*
 * Class 4890.
 * Its update: triggered_burst_update_l20.
 */
typedef struct TriggeredBurstVars {
    /* 0x00 */ s32 is_loop;
    /* 0x04 */ s32 start_delay;
    /* 0x08 */ u32 burst_delay;
    /* 0x0C */ u8 pad_0C[0x4];
} TriggeredBurstVars;

typedef char TriggeredBurstVarsSizeCheck[(sizeof(TriggeredBurstVars) == 0x10) ? 1 : -1];

#endif /* PVARS_TRIGGERED_BURST_H */

#ifndef PVARS_TRIGGERED_BURST_H
#define PVARS_TRIGGERED_BURST_H

#include "common.h"

/*
 * Class 4890.
 * Its update: triggered_l20_burst_update.
 */
typedef struct TriggeredBurstVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
} TriggeredBurstVars;

typedef char TriggeredBurstVarsSizeCheck[(sizeof(TriggeredBurstVars) == 0x10) ? 1 : -1];

#endif /* PVARS_TRIGGERED_BURST_H */

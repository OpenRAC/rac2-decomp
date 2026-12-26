#ifndef PVARS_BARLOW_EFFECT_BURST_H
#define PVARS_BARLOW_EFFECT_BURST_H

#include "common.h"

/*
 * Class 3937.
 * Its update: barlow_effect_burst_update.
 */
typedef struct BarlowEffectBurstVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 light_list;
    /* 0x08 */ u8 pad_08[0x8];
} BarlowEffectBurstVars;

typedef char BarlowEffectBurstVarsSizeCheck[(sizeof(BarlowEffectBurstVars) == 0x10) ? 1 : -1];

#endif /* PVARS_BARLOW_EFFECT_BURST_H */

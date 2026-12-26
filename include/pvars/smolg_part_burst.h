#ifndef PVARS_SMOLG_PART_BURST_H
#define PVARS_SMOLG_PART_BURST_H

#include "common.h"

/*
 * Class 702.
 * Its update: part_burst_update.
 */
typedef struct SmolgPartBurstVars {
    /* 0x00 */ f32 speed;
    /* 0x04 */ s32 first_delay;
    /* 0x08 */ s32 second_delay;
    /* 0x0C */ s32 timer;
    /* 0x10 */ s32 next_group;
    /* 0x14 */ s32 third_delay;
    /* 0x18 */ u8 pad_18[0x8];
} SmolgPartBurstVars;

typedef char SmolgPartBurstVarsSizeCheck[(sizeof(SmolgPartBurstVars) == 0x20) ? 1 : -1];

#endif /* PVARS_SMOLG_PART_BURST_H */

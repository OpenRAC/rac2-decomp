#ifndef PVARS_SMOLG_PART_BURST_H
#define PVARS_SMOLG_PART_BURST_H

#include "common.h"

/*
 * Class 702.
 * Its update: part_burst_update.
 */
typedef struct SmolgPartBurstVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 timer;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 pad_18[0x8];
} SmolgPartBurstVars;

typedef char SmolgPartBurstVarsSizeCheck[(sizeof(SmolgPartBurstVars) == 0x20) ? 1 : -1];

#endif /* PVARS_SMOLG_PART_BURST_H */

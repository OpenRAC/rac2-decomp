#ifndef PVARS_SLIDING_PART_H
#define PVARS_SLIDING_PART_H

#include "common.h"

/*
 * Class 3378.
 * Its update: sliding_part_update.
 */
typedef struct SlidingPartVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ s32 linked_moby;
    /* 0x0C */ f32 wave_phase;
    /* 0x10 */ f32 phase;
    /* 0x14 */ s32 sound;
    /* 0x18 */ u8 pad_18[0x8];
    /* 0x20 */ f32 home[4];
} SlidingPartVars;

typedef char SlidingPartVarsSizeCheck[(sizeof(SlidingPartVars) == 0x30) ? 1 : -1];

#endif /* PVARS_SLIDING_PART_H */

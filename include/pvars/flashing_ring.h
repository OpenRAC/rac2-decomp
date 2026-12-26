#ifndef PVARS_FLASHING_RING_H
#define PVARS_FLASHING_RING_H

#include "common.h"

/*
 * Class 3253.
 * Its update: flashing_ring_update.
 */
typedef struct FlashingRingVars {
    /* 0x00 */ s32 is_active;
    /* 0x04 */ s32 delay;
    /* 0x08 */ u8 pad_08[0x4];
    /* 0x0C */ s32 timer_0C;
    /* 0x10 */ s32 timer_10;
    /* 0x14 */ f32 base_pitch;
    /* 0x18 */ u8 pad_18[0x38];
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ u8 pad_54[0x1C];
} FlashingRingVars;

typedef char FlashingRingVarsSizeCheck[(sizeof(FlashingRingVars) == 0x70) ? 1 : -1];

#endif /* PVARS_FLASHING_RING_H */

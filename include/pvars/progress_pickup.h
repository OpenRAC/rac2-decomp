#ifndef PVARS_PROGRESS_PICKUP_H
#define PVARS_PROGRESS_PICKUP_H

#include "common.h"

/*
 * Class 2657.
 * Its update: progress_pickup_update.
 */
typedef struct ProgressPickupVars {
    /* 0x00 */ s32 target_moby;
    /* 0x04 */ s32 switch_moby_a;
    /* 0x08 */ s32 switch_moby_b;
    /* 0x0C */ u8 pad_0C[0x8];
    /* 0x14 */ s32 extra_moby;
    /* 0x18 */ f32 pulse_phase;
    /* 0x1C */ f32 bob_phase;
    /* 0x20 */ f32 fade;
    /* 0x24 */ u8 pad_24[0x4];
    /* 0x28 */ s32 color_a;
    /* 0x2C */ s32 color_b;
    /* 0x30 */ s32 alpha;
    /* 0x34 */ u8 pad_34[0x4];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 count;
    /* 0x44 */ s32 message_a;
    /* 0x48 */ s32 message_b;
} ProgressPickupVars;

#endif /* PVARS_PROGRESS_PICKUP_H */

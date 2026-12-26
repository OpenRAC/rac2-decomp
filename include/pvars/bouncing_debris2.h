#ifndef PVARS_BOUNCING_DEBRIS2_H
#define PVARS_BOUNCING_DEBRIS2_H

#include "common.h"

/*
 * Class 2688.
 * Its update: bouncing_l16_debris_update.
 */
typedef struct BouncingDebris2Vars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 pitch_speed;
    /* 0x14 */ f32 roll_speed;
    /* 0x18 */ s32 timer_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ f32 bounce;
    /* 0x24 */ s32 timer_24;
} BouncingDebris2Vars;

#endif /* PVARS_BOUNCING_DEBRIS2_H */

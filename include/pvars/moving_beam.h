#ifndef PVARS_MOVING_BEAM_H
#define PVARS_MOVING_BEAM_H

#include "common.h"

/*
 * Class 1494.
 * Its update: moving_beam_update.
 */
typedef struct MovingBeamVars {
    /* 0x00 */ f32 unk_00[4];
    /* 0x10 */ u8 pad_10[0x2];
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ u8 pad_14[0x6];
    /* 0x1A */ s16 unk_1A;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ f32 unk_30[4];
} MovingBeamVars;

#endif /* PVARS_MOVING_BEAM_H */

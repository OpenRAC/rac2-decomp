#ifndef PVARS_LEVITATOR_PAD_H
#define PVARS_LEVITATOR_PAD_H

#include "common.h"

/*
 * Class 2274 (MOBY_CLASS_LEVITATOR_PAD).
 * Its update: levitator_pad_update_l11, levitator_pad_update_l13.
 */
typedef struct LevitatorPadVars {
    /* 0x00 */ s32 cam_lock;
    /* 0x04 */ f32 pulse;
    /* 0x08 */ s32 level;
    /* 0x0C */ f32 turn;
    /* 0x10 */ u8 pad_10[0x30];
} LevitatorPadVars;

typedef char LevitatorPadVarsSizeCheck[(sizeof(LevitatorPadVars) == 0x40) ? 1 : -1];

#endif /* PVARS_LEVITATOR_PAD_H */

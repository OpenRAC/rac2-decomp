#ifndef PVARS_RANDOM_TURNER_H
#define PVARS_RANDOM_TURNER_H

#include "common.h"

/*
 * Class 2760.
 * Its update: random_turner_update.
 */
typedef struct RandomTurnerVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 turn_limit;
    /* 0x0C */ s32 timer;
    /* 0x10 */ u8 pad_10[0x10];
} RandomTurnerVars;

typedef char RandomTurnerVarsSizeCheck[(sizeof(RandomTurnerVars) == 0x20) ? 1 : -1];

#endif /* PVARS_RANDOM_TURNER_H */

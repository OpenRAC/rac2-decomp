#ifndef PVARS_EXPLODING_BARRIER_H
#define PVARS_EXPLODING_BARRIER_H

#include "common.h"

/*
 * Class 4342.
 * Its update: endako_exploding_barrier_update.
 */
typedef struct ExplodingBarrierVars {
    /* 0x00 */ s32 is_exploded;
    /* 0x04 */ s32 timer;
    /* 0x08 */ u8 pad_08[0x8];
} ExplodingBarrierVars;

typedef char ExplodingBarrierVarsSizeCheck[(sizeof(ExplodingBarrierVars) == 0x10) ? 1 : -1];

#endif /* PVARS_EXPLODING_BARRIER_H */

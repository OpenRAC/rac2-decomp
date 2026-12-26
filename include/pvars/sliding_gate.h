#ifndef PVARS_SLIDING_GATE_H
#define PVARS_SLIDING_GATE_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 3199.
 * Its update: sliding_l11_gate_update.
 */
typedef struct SlidingGateVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ struct Moby *child_10;
    /* 0x14 */ struct Moby *child_14;
    /* 0x18 */ struct Moby *child_18;
    /* 0x1C */ struct Moby *child_1C;
    /* 0x20 */ s16 timer_20;
    /* 0x22 */ s16 timer_22;
    /* 0x24 */ u8 pad_24[0xC];
} SlidingGateVars;

typedef char SlidingGateVarsSizeCheck[(sizeof(SlidingGateVars) == 0x30) ? 1 : -1];

#endif /* PVARS_SLIDING_GATE_H */

#ifndef PVARS_GATE_H
#define PVARS_GATE_H

#include "common.h"

/*
 * Class 3429.
 * Its update: gate_l13_update.
 */
typedef struct GateVars {
    /* 0x00 */ s32 starts_open;
    /* 0x04 */ s32 is_silent;
    /* 0x08 */ s32 cuboid_index;
    /* 0x0C */ void *watched_moby;
} GateVars;

typedef char GateVarsSizeCheck[(sizeof(GateVars) == 0x10) ? 1 : -1];

#endif /* PVARS_GATE_H */

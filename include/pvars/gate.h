#ifndef PVARS_GATE_H
#define PVARS_GATE_H

#include "common.h"

/*
 * Class 3429.
 * Its update: gate_l13_update.
 */
typedef struct GateVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 cuboid_index;
    /* 0x0C */ void *unk_0C;
} GateVars;

typedef char GateVarsSizeCheck[(sizeof(GateVars) == 0x10) ? 1 : -1];

#endif /* PVARS_GATE_H */

#ifndef PVARS_BURST4372_H
#define PVARS_BURST4372_H

#include "common.h"

/*
 * Class 4372.
 * Its update: hit_l12_burst_update.
 */
typedef struct Burst4372Vars {
    /* 0x00 */ s32 unbreakable;
    /* 0x04 */ u8 pad_04[0xC];
} Burst4372Vars;

typedef char Burst4372VarsSizeCheck[(sizeof(Burst4372Vars) == 0x10) ? 1 : -1];

#endif /* PVARS_BURST4372_H */

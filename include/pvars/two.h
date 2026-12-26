#ifndef PVARS_TWO_H
#define PVARS_TWO_H

#include "common.h"

/*
 * Class 3124.
 * Its update: two_step_hero_trigger_update.
 */
typedef struct TwoVars {
    /* 0x00 */ u32 cuboid_index_00;
    /* 0x04 */ u32 cuboid_index_04;
    /* 0x08 */ u32 substate;
    /* 0x0C */ u16 unk_0C;
    /* 0x0E */ u16 timer;
} TwoVars;

typedef char TwoVarsSizeCheck[(sizeof(TwoVars) == 0x10) ? 1 : -1];

#endif /* PVARS_TWO_H */

#ifndef PVARS_BREAKABLE_DEBRIS3890_H
#define PVARS_BREAKABLE_DEBRIS3890_H

#include "common.h"

/*
 * Class 3890.
 * Its update: breakable_l01_debris_update_2.
 */
typedef struct BreakableDebris3890Vars {
    /* 0x00 */ s32 unbreakable;
    /* 0x04 */ u8 pad_04[0x4];
    /* 0x08 */ s32 timer;
    /* 0x0C */ u8 pad_0C[0x4];
} BreakableDebris3890Vars;

typedef char BreakableDebris3890VarsSizeCheck[(sizeof(BreakableDebris3890Vars) == 0x10) ? 1 : -1];

#endif /* PVARS_BREAKABLE_DEBRIS3890_H */

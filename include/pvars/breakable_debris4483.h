#ifndef PVARS_BREAKABLE_DEBRIS4483_H
#define PVARS_BREAKABLE_DEBRIS4483_H

#include "common.h"

/*
 * Class 4483.
 * Its update: breakable_debris_update_l06.
 */
typedef struct BreakableDebris4483Vars {
    /* 0x00 */ s32 unbreakable;
    /* 0x04 */ u8 pad_04[0xC];
} BreakableDebris4483Vars;

typedef char BreakableDebris4483VarsSizeCheck[(sizeof(BreakableDebris4483Vars) == 0x10) ? 1 : -1];

#endif /* PVARS_BREAKABLE_DEBRIS4483_H */

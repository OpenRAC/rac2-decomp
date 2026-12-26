#ifndef PVARS_BREAKABLE_DEBRIS4486_H
#define PVARS_BREAKABLE_DEBRIS4486_H

#include "common.h"

/*
 * Class 4486.
 * Its update: breakable_l18_debris_update.
 */
typedef struct BreakableDebris4486Vars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 pad_04[0xC];
} BreakableDebris4486Vars;

typedef char BreakableDebris4486VarsSizeCheck[(sizeof(BreakableDebris4486Vars) == 0x10) ? 1 : -1];

#endif /* PVARS_BREAKABLE_DEBRIS4486_H */

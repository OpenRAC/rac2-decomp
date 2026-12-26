#ifndef PVARS_BREAKABLE_OBJECT_H
#define PVARS_BREAKABLE_OBJECT_H

#include "common.h"

/*
 * Class 3848.
 * Its update: breakable_object_update_basic.
 */
typedef struct BreakableObjectVars {
    /* 0x00 */ s32 unbreakable;
    /* 0x04 */ s32 timer;
    /* 0x08 */ u8 pad_08[0x8];
} BreakableObjectVars;

typedef char BreakableObjectVarsSizeCheck[(sizeof(BreakableObjectVars) == 0x10) ? 1 : -1];

#endif /* PVARS_BREAKABLE_OBJECT_H */

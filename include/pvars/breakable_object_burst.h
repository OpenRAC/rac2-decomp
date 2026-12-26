#ifndef PVARS_BREAKABLE_OBJECT_BURST_H
#define PVARS_BREAKABLE_OBJECT_BURST_H

#include "common.h"

/*
 * Class 3886.
 * Its update: breakable_object_update_burst.
 */
typedef struct BreakableObjectBurstVars {
    /* 0x00 */ s32 unbreakable;
    /* 0x04 */ s32 burst_delay;
    /* 0x08 */ u8 pad_08[0x8];
} BreakableObjectBurstVars;

typedef char BreakableObjectBurstVarsSizeCheck[(sizeof(BreakableObjectBurstVars) == 0x10) ? 1 : -1];

#endif /* PVARS_BREAKABLE_OBJECT_BURST_H */

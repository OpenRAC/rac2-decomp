#ifndef PVARS_BREAKABLE_OBJECT_TIMED_H
#define PVARS_BREAKABLE_OBJECT_TIMED_H

#include "common.h"

/*
 * Class 3842.
 * Its update: breakable_object_update_timed.
 */
typedef struct BreakableObjectTimedVars {
    /* 0x00 */ s32 unbreakable;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad_08[0x8];
} BreakableObjectTimedVars;

typedef char BreakableObjectTimedVarsSizeCheck[(sizeof(BreakableObjectTimedVars) == 0x10) ? 1 : -1];

#endif /* PVARS_BREAKABLE_OBJECT_TIMED_H */

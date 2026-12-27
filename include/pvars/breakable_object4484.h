#ifndef PVARS_BREAKABLE_OBJECT4484_H
#define PVARS_BREAKABLE_OBJECT4484_H

#include "common.h"

/*
 * Class 4484.
 * Its update: breakable_object_update_l18.
 */
typedef struct BreakableObject4484Vars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 timer;
    /* 0x08 */ u8 pad_08[0x8];
} BreakableObject4484Vars;

typedef char BreakableObject4484VarsSizeCheck[(sizeof(BreakableObject4484Vars) == 0x10) ? 1 : -1];

#endif /* PVARS_BREAKABLE_OBJECT4484_H */

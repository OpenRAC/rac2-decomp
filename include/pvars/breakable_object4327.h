#ifndef PVARS_BREAKABLE_OBJECT4327_H
#define PVARS_BREAKABLE_OBJECT4327_H

#include "common.h"

/*
 * Class 4327.
 * Its update: breakable_l09_object_update.
 */
typedef struct BreakableObject4327Vars {
    /* 0x00 */ s32 unbreakable;
    /* 0x04 */ u8 pad_04[0xC];
} BreakableObject4327Vars;

typedef char BreakableObject4327VarsSizeCheck[(sizeof(BreakableObject4327Vars) == 0x10) ? 1 : -1];

#endif /* PVARS_BREAKABLE_OBJECT4327_H */

#ifndef PVARS_BREAKABLE_OBJECT4050_H
#define PVARS_BREAKABLE_OBJECT4050_H

#include "common.h"

/*
 * Class 4050.
 * Its update: breakable_l06_object_update.
 */
typedef struct BreakableObject4050Vars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 pad_04[0xC];
} BreakableObject4050Vars;

typedef char BreakableObject4050VarsSizeCheck[(sizeof(BreakableObject4050Vars) == 0x10) ? 1 : -1];

#endif /* PVARS_BREAKABLE_OBJECT4050_H */

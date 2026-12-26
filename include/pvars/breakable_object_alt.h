#ifndef PVARS_BREAKABLE_OBJECT_ALT_H
#define PVARS_BREAKABLE_OBJECT_ALT_H

#include "common.h"

/*
 * Class 4052.
 * Its update: breakable_object_alt_update.
 */
typedef struct BreakableObjectAltVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 pad_04[0xC];
} BreakableObjectAltVars;

typedef char BreakableObjectAltVarsSizeCheck[(sizeof(BreakableObjectAltVars) == 0x10) ? 1 : -1];

#endif /* PVARS_BREAKABLE_OBJECT_ALT_H */

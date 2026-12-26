#ifndef PVARS_ENDAKO_BREAKABLE_H
#define PVARS_ENDAKO_BREAKABLE_H

#include "common.h"

/*
 * Class 3895.
 * Its update: endako_breakable_update.
 */
typedef struct EndakoBreakableVars {
    /* 0x00 */ s32 unbreakable;
    /* 0x04 */ u8 pad_04[0xC];
} EndakoBreakableVars;

typedef char EndakoBreakableVarsSizeCheck[(sizeof(EndakoBreakableVars) == 0x10) ? 1 : -1];

#endif /* PVARS_ENDAKO_BREAKABLE_H */

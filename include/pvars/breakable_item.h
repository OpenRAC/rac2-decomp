#ifndef PVARS_BREAKABLE_ITEM_H
#define PVARS_BREAKABLE_ITEM_H

#include "common.h"

/*
 * Class 4774.
 * Its update: breakable_item_update.
 */
typedef struct BreakableItemVars {
    /* 0x00 */ s32 unbreakable;
    /* 0x04 */ u8 pad_04[0xC];
} BreakableItemVars;

typedef char BreakableItemVarsSizeCheck[(sizeof(BreakableItemVars) == 0x10) ? 1 : -1];

#endif /* PVARS_BREAKABLE_ITEM_H */

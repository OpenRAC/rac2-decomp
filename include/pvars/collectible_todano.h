#ifndef PVARS_COLLECTIBLE_TODANO_H
#define PVARS_COLLECTIBLE_TODANO_H

#include "common.h"

/*
 * Class 3690.
 * Its update: collectible_update_todano.
 */
typedef struct CollectibleTodanoVars {
    /* 0x00 */ s32 linked_moby;
    /* 0x04 */ u8 pad_04[0xC];
} CollectibleTodanoVars;

typedef char CollectibleTodanoVarsSizeCheck[(sizeof(CollectibleTodanoVars) == 0x10) ? 1 : -1];

#endif /* PVARS_COLLECTIBLE_TODANO_H */

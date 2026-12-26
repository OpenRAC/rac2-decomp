#ifndef PVARS_WANDERING_CREATURE_H
#define PVARS_WANDERING_CREATURE_H

#include "common.h"

/*
 * Class 3734.
 * Its update: wandering_l02_creature_update.
 */
typedef struct WanderingCreatureVars {
    /* 0x00 */ s32 linked_moby;
    /* 0x04 */ u8 pad_04[0xC];
} WanderingCreatureVars;

typedef char WanderingCreatureVarsSizeCheck[(sizeof(WanderingCreatureVars) == 0x10) ? 1 : -1];

#endif /* PVARS_WANDERING_CREATURE_H */

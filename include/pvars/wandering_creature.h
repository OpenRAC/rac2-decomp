#ifndef PVARS_WANDERING_CREATURE_H
#define PVARS_WANDERING_CREATURE_H

#include "common.h"

/* Moby.state */
enum WanderingCreatureState {
    MAKTAR_CREATURE_STANDS = 1,
    MAKTAR_CREATURE_CHEERS = 2,
    MAKTAR_CREATURE_SLEEPS = 3
};

/*
 * Class 3734.
 * Its update: wandering_creature_update_l02.
 */
typedef struct WanderingCreatureVars {
    /* 0x00 */ s32 linked_moby;
    /* 0x04 */ u8 pad_04[0xC];
} WanderingCreatureVars;

typedef char WanderingCreatureVarsSizeCheck[(sizeof(WanderingCreatureVars) == 0x10) ? 1 : -1];

#endif /* PVARS_WANDERING_CREATURE_H */

#ifndef PVARS_WAKE_ACTORS_H
#define PVARS_WAKE_ACTORS_H

#include "common.h"

/*
 * Class 4060.
 * Its update: wake_actors_trigger_update.
 */
typedef struct WakeActorsVars {
    /* 0x00 */ s32 first_group;
    /* 0x04 */ s32 second_group;
    /* 0x08 */ u8 pad_08[0x8];
} WakeActorsVars;

typedef char WakeActorsVarsSizeCheck[(sizeof(WakeActorsVars) == 0x10) ? 1 : -1];

#endif /* PVARS_WAKE_ACTORS_H */

#ifndef PVARS_DESTRUCTIBLE_BURST_H
#define PVARS_DESTRUCTIBLE_BURST_H

#include "common.h"

/*
 * Class 4336.
 * Its update: destructible_burst_update.
 */
typedef struct DestructibleBurstVars {
    /* 0x00 */ s32 unbreakable;
    /* 0x04 */ s32 timer;
    /* 0x08 */ u8 pad_08[0x8];
} DestructibleBurstVars;

typedef char DestructibleBurstVarsSizeCheck[(sizeof(DestructibleBurstVars) == 0x10) ? 1 : -1];

#endif /* PVARS_DESTRUCTIBLE_BURST_H */

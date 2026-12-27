#ifndef PVARS_DESTRUCTIBLE_SMOKE_BURST_H
#define PVARS_DESTRUCTIBLE_SMOKE_BURST_H

#include "common.h"

struct Particle;

/*
 * Class 4337.
 * Its update: destructible_smoke_burst_update.
 */
typedef struct DestructibleSmokeBurstVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ struct Particle *child;
    /* 0x08 */ s32 burst_delay;
    /* 0x0C */ u8 pad_0C[0x4];
} DestructibleSmokeBurstVars;

typedef char DestructibleSmokeBurstVarsSizeCheck[(sizeof(DestructibleSmokeBurstVars) == 0x10) ? 1 : -1];

#endif /* PVARS_DESTRUCTIBLE_SMOKE_BURST_H */

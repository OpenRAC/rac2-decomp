#ifndef PVARS_PARTICLE_BURST_H
#define PVARS_PARTICLE_BURST_H

#include "common.h"

/*
 * Class 4808.
 * Its update: particle_burst_update.
 */
typedef struct ParticleBurstVars {
    /* 0x00 */ s32 unbreakable;
    /* 0x04 */ u8 pad_04[0xC];
} ParticleBurstVars;

typedef char ParticleBurstVarsSizeCheck[(sizeof(ParticleBurstVars) == 0x10) ? 1 : -1];

#endif /* PVARS_PARTICLE_BURST_H */

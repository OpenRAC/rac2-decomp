#ifndef PVARS_PARTICLE_BURST_EMITTER_H
#define PVARS_PARTICLE_BURST_EMITTER_H

#include "common.h"

/*
 * Class 3164.
 * Its update: particle_burst_emitter_update.
 */
typedef struct ParticleBurstEmitterVars {
    /* 0x00 */ s32 burst_delay;
    /* 0x04 */ s32 spark_delay;
    /* 0x08 */ u8 pad_08[0x8];
} ParticleBurstEmitterVars;

typedef char ParticleBurstEmitterVarsSizeCheck[(sizeof(ParticleBurstEmitterVars) == 0x10) ? 1 : -1];

#endif /* PVARS_PARTICLE_BURST_EMITTER_H */

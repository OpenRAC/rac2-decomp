#ifndef PVARS_PARTICLE_EMITTER4075_H
#define PVARS_PARTICLE_EMITTER4075_H

#include "common.h"

/*
 * Class 4075.
 * Its update: particle_emitter_update_l06.
 */
typedef struct ParticleEmitter4075Vars {
    /* 0x00 */ s32 burst_delay;
    /* 0x04 */ s32 spark_delay;
    /* 0x08 */ s32 voice_index;
    /* 0x0C */ u8 pad_0C[0x4];
} ParticleEmitter4075Vars;

typedef char ParticleEmitter4075VarsSizeCheck[(sizeof(ParticleEmitter4075Vars) == 0x10) ? 1 : -1];

#endif /* PVARS_PARTICLE_EMITTER4075_H */

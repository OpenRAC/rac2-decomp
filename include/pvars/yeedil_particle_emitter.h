#ifndef PVARS_YEEDIL_PARTICLE_EMITTER_H
#define PVARS_YEEDIL_PARTICLE_EMITTER_H

#include "common.h"

/*
 * Class 4802.
 * Its update: UpdateYeedilParticleEmitter.
 */
typedef struct YeedilParticleEmitterVars {
    /* 0x00 */ f32 start_z;
    /* 0x04 */ s32 burst_delay;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ f32 spread;
} YeedilParticleEmitterVars;

#endif /* PVARS_YEEDIL_PARTICLE_EMITTER_H */

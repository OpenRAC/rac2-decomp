#ifndef PVARS_INTERPOLATED_PARTICLE_EMITTER_H
#define PVARS_INTERPOLATED_PARTICLE_EMITTER_H

#include "common.h"

/*
 * Class 2527.
 * Its update: UpdateInterpolatedParticleEmitter.
 */
typedef struct InterpolatedParticleEmitterVars {
    /* 0x00 */ f32 offset_start[4];
    /* 0x10 */ f32 offset_end[4];
    /* 0x20 */ f32 progress; /* 0 to 1, also the length of the beam */
    /* 0x24 */ f32 progress_step;
    /* 0x28 */ s32 timer; /* frames that it stays on */
    /* 0x2C */ f32 scroll_a; /* these two: of the beam's texture (assumed) */
    /* 0x30 */ f32 scroll_b;
    /* 0x34 */ f32 strength; /* 0 to 1 */
    /* 0x38 */ s32 damage; /* (assumed) */
    /* 0x3C */ s32 sound; /* its slot, -1: none */
    /* 0x40 */ struct Moby *parent; /* may be 0 */
} InterpolatedParticleEmitterVars;

#endif /* PVARS_INTERPOLATED_PARTICLE_EMITTER_H */

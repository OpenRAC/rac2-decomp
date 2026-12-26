#ifndef PVARS_TIMED_PARTICLE_EMITTER_H
#define PVARS_TIMED_PARTICLE_EMITTER_H

#include "common.h"

/*
 * Class 3406.
 * Its update: UpdateTimedParticleEmitter.
 */
typedef struct TimedParticleEmitterVars {
    /* 0x00 */ f32 angles;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 height;
    /* 0x1C */ s16 first_time;
    /* 0x1E */ s16 second_time;
    /* 0x20 */ f32 first_rate;
    /* 0x24 */ f32 second_rate;
    /* 0x28 */ s16 first_rest;
    /* 0x2A */ s16 second_rest;
    /* 0x2C */ f32 first_rest_rate;
    /* 0x30 */ f32 second_rest_rate;
    /* 0x34 */ s16 near_time;
    /* 0x36 */ s16 seen_time;
    /* 0x38 */ f32 seen_rate;
    /* 0x3C */ f32 near_rate;
    /* 0x40 */ s32 shake_time;
    /* 0x44 */ f32 shake_rate;
} TimedParticleEmitterVars;

#endif /* PVARS_TIMED_PARTICLE_EMITTER_H */

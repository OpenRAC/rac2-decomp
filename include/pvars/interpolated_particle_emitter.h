#ifndef PVARS_INTERPOLATED_PARTICLE_EMITTER_H
#define PVARS_INTERPOLATED_PARTICLE_EMITTER_H

#include "common.h"

/*
 * Class 2527.
 * Its update: UpdateInterpolatedParticleEmitter.
 */
typedef struct InterpolatedParticleEmitterVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ u8 pad_28[0x4];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 sound_slot;
    /* 0x40 */ void *unk_40;
} InterpolatedParticleEmitterVars;

#endif /* PVARS_INTERPOLATED_PARTICLE_EMITTER_H */

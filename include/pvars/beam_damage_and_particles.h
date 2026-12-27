#ifndef PVARS_BEAM_DAMAGE_AND_PARTICLES_H
#define PVARS_BEAM_DAMAGE_AND_PARTICLES_H

#include "common.h"

struct Moby;

/*
 * Its update: UpdateBeamDamageAndParticles.
 */
typedef struct BeamDamageAndParticlesVars {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ struct Moby *target;
    /* 0x10 */ s32 timer;
    /* 0x14 */ u8 pad_14[0x4];
    /* 0x18 */ s32 effect;
    /* 0x1C */ s32 enabled;
    /* 0x20 */ u8 pad_20[0x10];
    /* 0x30 */ f32 end[4];
    /* 0x40 */ f32 aim[4];
    /* 0x50 */ f32 dir[4];
    /* 0x60 */ f32 left[4];
    /* 0x70 */ f32 right[4];
} BeamDamageAndParticlesVars;

#endif /* PVARS_BEAM_DAMAGE_AND_PARTICLES_H */

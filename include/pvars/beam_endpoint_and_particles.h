#ifndef PVARS_BEAM_ENDPOINT_AND_PARTICLES_H
#define PVARS_BEAM_ENDPOINT_AND_PARTICLES_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 3336.
 * Its update: UpdateBeamEndpointAndParticles.
 */
typedef struct BeamEndpointAndParticlesVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 half_size;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ f32 start[4];
    /* 0x30 */ f32 angle;
    /* 0x34 */ u8 pad_34[0xC];
    /* 0x40 */ f32 velocity[4];
    /* 0x50 */ struct Moby *owner;
    /* 0x54 */ u8 pad_54[0x4];
    /* 0x58 */ s32 timer;
    /* 0x5C */ f32 step;
    /* 0x60 */ f32 progress;
    /* 0x64 */ f32 speed;
} BeamEndpointAndParticlesVars;

#endif /* PVARS_BEAM_ENDPOINT_AND_PARTICLES_H */

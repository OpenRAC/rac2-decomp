#ifndef STRUCTS_PARTICLES_SMOKE_WISP_H
#define STRUCTS_PARTICLES_SMOKE_WISP_H

#include "common.h"

/* Particle.data of PARTICLE_SMOKE_WISP: a bubble that rises to the surface and sways. */
typedef struct {
    /* 0x00 */ f32 velocity[3];
    /* 0x0C */ f32 max_size;
    /* 0x10 */ f32 surface_z;
    /* 0x14 */ f32 angle; /* of its swaying */
    /* 0x18 */ f32 turn_speed; /* of that angle */
    /* 0x1C */ f32 sway; /* how far to the side, in units */
} Bubble;

#endif /* STRUCTS_PARTICLES_SMOKE_WISP_H */

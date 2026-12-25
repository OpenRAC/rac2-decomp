#ifndef STRUCTS_PARTICLES_ATTACHED_ROTATING_H
#define STRUCTS_PARTICLES_ATTACHED_ROTATING_H

#include "structs/moby.h"

/* Particle.data of PARTICLE_ATTACHED_ROTATING. */
typedef struct {
    /* 0x00 */ f32 velocity[4];
    /* 0x10 */ f32 inv_life; /* 1 / its life */
    /* 0x14 */ s16 max_alpha;
    /* 0x16 */ s16 mode; /* FLICKER_* */
    /* 0x18 */ s32 rgb;
    /* 0x1C */ Moby *owner;
} Flicker;

/* Flicker.mode: where it is. 1 to 3 are places in the pvars of the owner. */
#define FLICKER_FLIES 0
#define FLICKER_AT_PVARS_C0 1
#define FLICKER_AT_PVARS_1E0 2
#define FLICKER_AT_PVARS_D0 3
#define FLICKER_OVER_OWNER 4

#endif /* STRUCTS_PARTICLES_ATTACHED_ROTATING_H */

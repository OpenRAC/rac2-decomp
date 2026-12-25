#ifndef STRUCTS_PARTICLES_OWNER_ORBITING_H
#define STRUCTS_PARTICLES_OWNER_ORBITING_H

#include "structs/moby.h"

/* Particle.data of PARTICLE_OWNER_ORBITING. */
typedef struct {
    f32 end_size;
    f32 start_size;
    s16 life; /* what the timer started with */
    u8 spin_speed;
    u8 max_alpha;
    f32 velocity[3];
    Moby *owner; /* 0: it only drifts */
    f32 unk_1C; /* of the owner; the update does not read it */
} OwnerOrbit;

#endif /* STRUCTS_PARTICLES_OWNER_ORBITING_H */

#ifndef STRUCTS_PARTICLES_FOLLOWING_MOBY_H
#define STRUCTS_PARTICLES_FOLLOWING_MOBY_H

#include "structs/moby.h"

typedef struct {
    Moby *target;
    s32 joint; /* of the target, 0: its position */
    s32 oclass; /* the target's; another moby may have taken its slot */
    f32 width;
} MobyFollow;

/* Particle.data of PARTICLE_FOLLOWING_MOBY: it is a line from its position to `end`. */
typedef struct {
    f32 end[4]; /* end[3]: the width there (assumed) */
    MobyFollow follow;
} FollowingMoby;

#endif /* STRUCTS_PARTICLES_FOLLOWING_MOBY_H */

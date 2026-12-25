#ifndef STRUCTS_PARTICLES_MOBY_ATTACHED_H
#define STRUCTS_PARTICLES_MOBY_ATTACHED_H

#include "structs/moby.h"

/* Particle.data of PARTICLE_MOBY_ATTACHED. */
typedef struct {
    Moby *moby; /* 0: offset is a place in the level */
    s32 joint; /* below 0: the moby's position */
    f32 to_camera; /* how far it is drawn towards the camera */
    s16 fades_by_facing; /* it fades as it turns away from the camera */
    s16 spins_with_view;
    f32 offset[4];
} Attachment;

#endif /* STRUCTS_PARTICLES_MOBY_ATTACHED_H */

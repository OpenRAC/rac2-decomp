#ifndef STRUCTS_PARTICLES_FADING_DRIFT_ALT_H
#define STRUCTS_PARTICLES_FADING_DRIFT_ALT_H

#include "structs/particle.h"

/* Particle.data of PARTICLE_FADING_DRIFT_ALT, PARTICLE_SIZE_CHANGING and PARTICLE_DISPATCHED. */
typedef struct {
    f32 velocity[3];
    f32 gravity;
    f32 size_rate; /* added to the size each frame */
    u8 alpha_rate; /* added to the alpha each frame; it wraps, so it can also take away */
    u8 spin_speed;
    s32 unk_18;
    void (*update)(Particle *particle);
} FadingFall;

#endif /* STRUCTS_PARTICLES_FADING_DRIFT_ALT_H */

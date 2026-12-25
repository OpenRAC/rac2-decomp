#ifndef STRUCTS_PARTICLES_FADING_PUFF_H
#define STRUCTS_PARTICLES_FADING_PUFF_H

#include "common.h"

/* FadingPuff.state */
enum {
    PUFF_FADES_IN = 0, /* for 10 frames, then PUFF_FADES_OUT */
    PUFF_FADES_OUT = 1, /* for 20 frames */
    PUFF_FADES_OUT_FROM_MAX = 2, /* from max_alpha, over max_timer */
    PUFF_FADES_IN_TO_MAX = 3 /* up to max_alpha, then PUFF_FADES_OUT_FROM_MAX */
};

/* The own data of PARTICLE_FADING_PUFF, at Particle.data. */
typedef struct {
    s32 color; /* without alpha */
    s32 state;
    u8 spin_speed;
    u8 unk_09;
    u8 max_alpha;
    u8 max_timer;
    f32 size_factor; /* each frame */
    f32 velocity[3];
    f32 fade_in_time; /* frames, for PUFF_FADES_IN_TO_MAX */
} FadingPuff;

#endif /* STRUCTS_PARTICLES_FADING_PUFF_H */

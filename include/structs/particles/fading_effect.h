#ifndef STRUCTS_PARTICLES_FADING_EFFECT_H
#define STRUCTS_PARTICLES_FADING_EFFECT_H

#include "structs/particle.h"

/* Particle.data of PARTICLE_FADING_EFFECT. */
typedef struct {
    s32 velocity_start; /* packed in bytes (vec_decode_byte_color) */
    s32 velocity_end; /* of the last phase */
    s32 color_start;
    s32 color_end;
    s16 in_frames; /* length of the first phase, 0 when it is over */
    s16 mid_frames; /* the same for the second one */
    s16 out_frames;
    s16 size_start; /* in thousands */
    s16 size_end;
} ThreePhase;

#endif /* STRUCTS_PARTICLES_FADING_EFFECT_H */

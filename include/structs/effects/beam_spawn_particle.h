#ifndef STRUCTS_EFFECTS_BEAM_SPAWN_PARTICLE_H
#define STRUCTS_EFFECTS_BEAM_SPAWN_PARTICLE_H

#include "common.h"
#include "structs/vector.h"

/* The pool's measured stride is 112 bytes, including both nine-float arrays. */
typedef struct {
    VecQuad position;
    short duration, active;
    float angle, spin, scale, reciprocal, drift;
    float phase[9], speed[9];
} BeamParticle;

#endif

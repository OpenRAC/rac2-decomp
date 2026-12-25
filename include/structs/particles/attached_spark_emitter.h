#ifndef STRUCTS_PARTICLES_ATTACHED_SPARK_EMITTER_H
#define STRUCTS_PARTICLES_ATTACHED_SPARK_EMITTER_H

#include "structs/moby.h"

/* Particle.data of PARTICLE_ATTACHED_SPARK_EMITTER: a light that goes around a moby, or a piece of its tail. */
typedef struct {
    /* 0x00 */ f32 offset[3]; /* of a tail piece: times number, its place from the owner */
    /* 0x0C */ Moby *owner; /* a tail piece may have none */
    /* 0x10 */ f32 yaw; /* of the orbit, around the x axis of the owner */
    /* 0x14 */ f32 angle; /* in the small circle around its place on the orbit */
    /* 0x18 */ s16 number; /* of the tail piece */
    /* 0x1A */ s16 alpha_step; /* a tail piece loses this much each frame */
    /* 0x1C */ s16 kind; /* ORBIT_SPARK_* */
} OrbitSpark;

/* OrbitSpark.kind. Another value leaves a tail, but does not move. */
#define ORBIT_SPARK_TAIL 0
#define ORBIT_SPARK_HEAD 1

#endif /* STRUCTS_PARTICLES_ATTACHED_SPARK_EMITTER_H */

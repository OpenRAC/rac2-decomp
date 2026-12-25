#ifndef STRUCTS_PARTICLES_SPLITTING_SPARK_H
#define STRUCTS_PARTICLES_SPLITTING_SPARK_H

#include "structs/moby.h"

/*
 * Particle.data of PARTICLE_SPLITTING_SPARK, PARTICLE_FADING_SPLIT_SPARK and
 * PARTICLE_SPLIT_SPARK_LOW_GRAVITY: a puff of fire or smoke that grows, splits once into two that
 * die soon, and dies at what it hits.
 */
typedef struct {
    /* 0x00 */ f32 velocity[4];
    /* 0x10 */ f32 turn; /* 1 is a whole turn */
    /* 0x14 */ s16 age; /* nothing counts it up, so it stays 0 */
    /* 0x16 */ s16 dying_time; /* frames since SPLIT_DIES was set */
    /* 0x18 */ u8 flags; /* SPLIT_* */
    /* 0x19 */ u8 scale; /* only of PARTICLE_SPLITTING_SPARK */
    /* 0x1A */ u8 unk_1A[2];
    /* 0x1C */ Moby *owner; /* the moby it does not hit */
} SplittingSpark;

/* SplittingSpark.flags. */
#define SPLIT_TURNS_FORWARD 0x01 /* else it turns the other way */
#define SPLIT_DIES 0x08
#define SPLIT_HITS_NOTHING 0x10
#define SPLIT_PUSHES_NOTHING 0x40 /* its hits have no direction */
#define SPLIT_HAS_SPLIT 0x80

#endif /* STRUCTS_PARTICLES_SPLITTING_SPARK_H */

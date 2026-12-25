#ifndef STRUCTS_PARTICLES_KEYFRAMES_H
#define STRUCTS_PARTICLES_KEYFRAMES_H

#include "common.h"

/*
 * What many PARTICLE_KEYFRAMED particles share: a colour and a size at each of a number of times.
 * enemy_spawn_record makes a particle from it.
 */
typedef struct {
    /* 0x00 */ s32 *colors;
    /* 0x04 */ s16 *sizes; /* in thousands */
    /* 0x08 */ s16 *times; /* in frames */
    /* 0x0C */ s16 last_index;
    /* 0x0E */ s16 unk_0E;
    /* 0x10 */ s16 life; /* in frames */
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ f32 velocity_scale; /* each frame */
} ParticleKeyframes;

/* Spawns one of these particles. adds: it makes what is behind it brighter, else it mixes with it. */
extern void *enemy_spawn_record(void *position, void *velocity, void *keyframes, void *adds, int spin_speed);

#endif /* STRUCTS_PARTICLES_KEYFRAMES_H */

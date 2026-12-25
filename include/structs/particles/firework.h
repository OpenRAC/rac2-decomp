#ifndef STRUCTS_PARTICLES_FIREWORK_H
#define STRUCTS_PARTICLES_FIREWORK_H

#include "structs/particle.h"

/* Particle.data of PARTICLE_FIREWORK. */
typedef struct {
    f32 velocity[3];
    f32 burst_speed;
    s32 color; /* it goes from this one to end_color */
    s32 end_color;
    u8 style; /* only passed on to its sparks */
    u8 flags; /* FIREWORK_* */
    u8 generation; /* one more than the shell it came from; from 2 on it does not split */
    u8 life; /* what the timer started with */
    f32 size;
} Firework;

/* Firework.flags. */
#define FIREWORK_FADES 1 /* the last part of its life */
#define FIREWORK_WHITE_FIRST 2 /* starts nearly white and slows down faster */
#define FIREWORK_RISES 4 /* after FIREWORK_WHITE_FIRST; it does not split */
#define FIREWORK_FADES_LONG 8

#endif /* STRUCTS_PARTICLES_FIREWORK_H */

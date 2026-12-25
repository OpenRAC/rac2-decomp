#ifndef STRUCTS_PARTICLES_DELAYED_SIZE_ALPHA_H
#define STRUCTS_PARTICLES_DELAYED_SIZE_ALPHA_H

#include "common.h"

/* Particle.data of PARTICLE_DELAYED_SIZE_ALPHA: it begins like SizeAlphaTween. */
typedef struct {
    /* 0x00 */ f32 end_size;
    /* 0x04 */ f32 start_size;
    /* 0x08 */ s16 life; /* what the timer started with */
    /* 0x0A */ u8 spin_speed;
    /* 0x0B */ u8 max_alpha;
    /* 0x0C */ f32 velocity[3];
    /* 0x18 */ s32 delay; /* frames before it starts */
    /* 0x1C */ u8 unk_1C[2];
    /* 0x1E */ s16 first_part; /* frames */
} DelayedSizeAlpha;

#endif /* STRUCTS_PARTICLES_DELAYED_SIZE_ALPHA_H */

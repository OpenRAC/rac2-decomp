#ifndef STRUCTS_PARTICLES_BURST_EMBER_H
#define STRUCTS_PARTICLES_BURST_EMBER_H

#include "structs/particle.h"

/* Particle.data of PARTICLE_BURST_EMBER. */
typedef struct {
    f32 velocity[4];
    s16 burst_frames; /* how long it throws pieces */
    u8 mode; /* enum EmberMode */
    u8 piece_count; /* thrown each frame */
    u8 phase; /* enum EmberMode */
    u8 piece_life;
    u8 alpha; /* of a piece, at the start */
    u8 hit_frame; /* added to the game time, so that not all of them hit in the same frame */
    s32 hit_kind; /* only passed on to its pieces */
    f32 hit_strength; /* the same */
} BurstEmber;

enum EmberMode {
    EMBER_THROWS = 0,
    EMBER_IS_PIECE = 1
};

#endif /* STRUCTS_PARTICLES_BURST_EMBER_H */

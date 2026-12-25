#ifndef STRUCTS_PARTICLES_BURST_EFFECT_H
#define STRUCTS_PARTICLES_BURST_EFFECT_H

#include "structs/particle.h"

/* Particle.data of PARTICLE_BURST_EFFECT. */
typedef struct {
    f32 velocity[4];
    u8 mode; /* enum BurstMode */
    u8 flash_frames;
    u8 burst_frames; /* how long it throws pieces */
    u8 piece_count; /* thrown each frame */
    u8 phase; /* enum BurstPhase */
    u8 piece_life;
    u8 alpha; /* of a piece, at the start */
    u8 unk_17;
    s32 hit_kind; /* passed to part_queue_impact_effect */
    f32 hit_strength;
} BurstEffect;

enum BurstMode {
    BURST_FLASHES_THEN_THROWS = 0,
    BURST_ONLY_FLASHES = 1,
    BURST_IS_PIECE = 2
};

enum BurstPhase {
    BURST_FLASH = 0,
    BURST_THROW = 1,
    BURST_PIECE = 2
};

#endif /* STRUCTS_PARTICLES_BURST_EFFECT_H */

#ifndef STRUCTS_PARTICLE_H
#define STRUCTS_PARTICLE_H

#include "common.h"

/*
 * A particle: 64 bytes. The first half is the same for every type. The second half is the type's
 * own data; each update function reads it through its own struct. The shape and most names are
 * rac1-decomp's (include/structs/particle.h, GPL-3.0); every named offset is read by RAC2's own
 * particle code (docs/research/shared-with-rac1.md).
 */
typedef struct Particle {
    /* 0x00 */ u8 type;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 texture; /* from the type's texture table */
    /* 0x03 */ u8 blend; /* how it mixes with what is behind it (assumed) */
    /* 0x04 */ s32 color; /* RGBA, alpha in the top byte */
    /* 0x08 */ u8 spin; /* rotation, 256 to a turn */
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ s16 timer; /* frames left; a few types count up */
    /* 0x0C */ f32 size;
    /* 0x10 */ f32 position[4];
    /* 0x20 */ u8 data[32];
} Particle;

#define PARTICLE_RGB 0xFFFFFF /* Particle.color without its alpha */

/* Counts a frame off the timer; true when it has run out. */
extern int FastDecTimer(void *timer);
/* Frees the particle. */
extern void part_kill(void *particle);

#endif /* STRUCTS_PARTICLE_H */

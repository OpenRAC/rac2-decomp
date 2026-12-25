#ifndef STRUCTS_ANCHOR_RING_H
#define STRUCTS_ANCHOR_RING_H

#include "structs/particle.h"

#define ANCHOR_COUNT 8

/* The own data of a moby with eight lights that circle around it. */
typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 axis[3]; /* the lights turn around it (assumed) */
    /* 0x1C */ f32 angle;
    /* 0x20 */ u8 unk_20[0x40];
    /* 0x60 */ Particle *lights[ANCHOR_COUNT]; /* 0: not made yet */
} AnchorRing;

/* Particle.data of a light. */
typedef struct {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ struct Moby *owner; /* a trail piece follows this moby (assumed) */
    /* 0x08 */ f32 radius;
    /* 0x0C */ f32 angle; /* for the change of the radius */
    /* 0x10 */ f32 offset[3]; /* from the owner */
} AnchorLight;

#define ANCHOR_LIGHT(particle) ((AnchorLight *)(particle)->data)

#endif /* STRUCTS_ANCHOR_RING_H */

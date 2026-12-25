#ifndef STRUCTS_GLOW_RINGS_H
#define STRUCTS_GLOW_RINGS_H

#include "common.h"

#define GLOW_RING_COUNT 4

/* Four glows in a line before the camera, which turn and pulse. */
typedef struct {
    /* 0x00 */ f32 spin[GLOW_RING_COUNT]; /* 255 is a whole turn */
    /* 0x10 */ f32 spin_speed[GLOW_RING_COUNT];
    /* 0x20 */ s32 timer[GLOW_RING_COUNT]; /* from GLOW_RING_PERIOD down, for the pulse */
    /* 0x30 */ f32 size[GLOW_RING_COUNT];
} GlowRings;

#define GLOW_RING_TURN 255.0f
#define GLOW_RING_PERIOD 255

#endif /* STRUCTS_GLOW_RINGS_H */

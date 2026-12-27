#ifndef STRUCTS_EFFECT_RECORD_H
#define STRUCTS_EFFECT_RECORD_H

#include "common.h"

struct Moby;

/* A small sprite of the shared effect table: it drifts, spins and fades. */
typedef struct {
    /* 0x00 */ f32 position[4];
    /* 0x10 */ f32 velocity[4];
    /* 0x20 */ f32 turn; /* added to the angle each frame */
    /* 0x24 */ f32 angle;
    /* 0x28 */ f32 size;
    /* 0x2C */ s32 start_color; /* it fades from this to dark grey */
    /* 0x30 */ s32 color;
    /* 0x34 */ s32 max_alpha;
    /* 0x38 */ s32 alpha;
    /* 0x3C */ s32 flags; /* not 0: it grows; the bits from 1 up choose how it blends (assumed) */
    /* 0x40 */ s32 timer; /* frames left */
    /* 0x44 */ s32 life; /* what timer started with */
    /* 0x48 */ struct Moby *owner; /* 0: the record is free */
    /* 0x4C */ s32 texture;
} EffectRecord;

#define EFFECT_RECORD_COUNT 512

#endif /* STRUCTS_EFFECT_RECORD_H */

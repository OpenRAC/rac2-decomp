#ifndef STRUCTS_LIGHTNING_BOLT_H
#define STRUCTS_LIGHTNING_BOLT_H

#include "common.h"

struct Moby;

/* One lightning bolt: a curve from start to tip. */
typedef struct {
    /* 0x00 */ f32 start_bend[4]; /* the curve's control point, from start */
    /* 0x10 */ f32 tip_bend[4]; /* the same, from tip */
    /* 0x20 */ f32 start[4];
    /* 0x30 */ f32 tip[4]; /* goes from start to target */
    /* 0x40 */ f32 target[4];
    /* 0x50 */ f32 start_angles[3];
    /* 0x5C */ f32 start_turns[3]; /* added to the angles each frame, times 50 or 100 */
    /* 0x68 */ f32 start_radii[3];
    /* 0x74 */ f32 tip_angles[3];
    /* 0x80 */ f32 tip_turns[3];
    /* 0x8C */ f32 tip_radii[3];
    /* 0x98 */ s32 hold_timer; /* frames left once the tip is at the target */
    /* 0x9C */ struct Moby *owner; /* 0: the slot is free */
    /* 0xA0 */ s32 travel_timer; /* frames until the tip is at the target */
    /* 0xA4 */ s32 travel_time; /* what travel_timer started with */
    /* 0xA8 */ s32 has_arrived;
    /* 0xAC */ u8 unk_AC[4];
} LightningBolt;

#define LIGHTNING_BOLT_COUNT 12

extern LightningBolt g_lightning_bolts[];

#endif /* STRUCTS_LIGHTNING_BOLT_H */

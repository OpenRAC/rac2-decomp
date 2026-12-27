#ifndef STRUCTS_TRAIL_NODE_H
#define STRUCTS_TRAIL_NODE_H

#include "structs/moby.h"

/* One node of a trail. */
typedef struct {
    /* 0x00 */ f32 position[4];
    /* 0x10 */ f32 velocity[4];
    /* 0x20 */ f32 size;
    /* 0x24 */ f32 second_size; /* of its second sprite */
    /* 0x28 */ f32 turn_speed;
    /* 0x2C */ f32 angle;
    /* 0x30 */ s32 max_alpha;
    /* 0x34 */ s32 alpha;
    /* 0x38 */ s32 second_color;
    /* 0x3C */ s32 timer; /* frames left */
    /* 0x40 */ s32 life; /* what timer started with */
    /* 0x44 */ Moby *owner; /* 0: the node is free */
    /* 0x48 */ u8 unk_48[8];
} TrailNode;

#define TRAIL_NODE_COUNT 128

extern TrailNode g_trail_nodes[];

typedef struct {
    char pad0[0x18];
    short index;        /* 0x18 */
    short id;           /* 0x1A */
} TrailSource;

#endif /* STRUCTS_TRAIL_NODE_H */

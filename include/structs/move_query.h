#ifndef STRUCTS_MOVE_QUERY_H
#define STRUCTS_MOVE_QUERY_H

#include "structs/moby.h"
#include "structs/vector.h"

/* A ball that moves for one frame and bounces off what it hits. */
typedef struct MoveQuery {
    /* 0x00 */ Vec4 start;
    /* 0x10 */ Vec4 end;
    /* 0x20 */ Vec4 velocity;
    /* 0x30 */ Moby *moby; /* that moves; it can't hit itself */
    /* 0x34 */ void *ignored; /* mobys that it can't hit */
    /* 0x38 */ s32 ignored_count;
    /* 0x3C */ f32 radius;
    /* 0x40 */ f32 friction;
    /* 0x44 */ f32 bounce;
    /* 0x48 */ s32 flags;
    /* 0x4C */ s32 mask;
    /* 0x50 */ s32 response;
    /* 0x54 */ s32 surface;
    /* 0x58 */ s32 gravity;
    /* 0x5C */ f32 max_turn;
} MoveQuery;

#endif /* STRUCTS_MOVE_QUERY_H */

#ifndef STRUCTS_TUMBLING_PIECE_H
#define STRUCTS_TUMBLING_PIECE_H

#include "structs/moby.h"

/*
 * A piece that tumbles from one place to another and can hurt what it reaches.
 * tumbling_piece_spawn fills it, tumbling_pieces_update moves it.
 */
typedef struct TumblingPiece {
    /* 0x00 */ f32 target_wobble[4]; /* added to the path, from the angles below */
    /* 0x10 */ f32 start_wobble[4];
    /* 0x20 */ f32 start[4]; /* in the world */
    /* 0x30 */ f32 position[4];
    /* 0x40 */ f32 start_offset[4]; /* from start_moby */
    /* 0x50 */ f32 target_offset[4]; /* from target */
    /* 0x60 */ f32 angle_a[3];
    /* 0x6C */ f32 turn_a[3]; /* added each frame, 100 times faster in flight */
    /* 0x78 */ f32 radius_a[3];
    /* 0x84 */ f32 angle_b[3];
    /* 0x90 */ f32 turn_b[3];
    /* 0x9C */ f32 radius_b[3];
    /* 0xA8 */ s32 linger; /* frames that it stays after it arrives */
    /* 0xAC */ Moby *owner; /* 0: the slot is free */
    /* 0xB0 */ Moby *target;
    /* 0xB4 */ Moby *start_moby;
    /* 0xB8 */ s32 time_left;
    /* 0xBC */ s32 flight_time;
    /* 0xC0 */ s32 has_hit;
    /* 0xC4 */ s32 can_hit;
    /* 0xC8 */ f32 damage;
    /* 0xCC */ Moby *shooter;
} TumblingPiece;

#define TUMBLING_PIECE_COUNT 48

#endif /* STRUCTS_TUMBLING_PIECE_H */

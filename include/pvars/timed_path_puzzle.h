#ifndef PVARS_TIMED_PATH_PUZZLE_H
#define PVARS_TIMED_PATH_PUZZLE_H

#include "common.h"

/*
 * Class 2856 (MOBY_CLASS_INFILTRATOR_BALL).
 * Its update: UpdateTimedPathPuzzle, infiltrator_ball_update.
 */
typedef struct TimedPathPuzzleVars {
    /* 0x00 */ u8 order[16]; /* the nodes walked, by path length */
    /* 0x10 */ u8 visited[16];
    /* 0x20 */ u8 path[16]; /* the way to go (path_puzzle_generate_route) */
    /* 0x30 */ u8 facing[16]; /* by path length, the neighbour turned to the front (ComputePathPuzzleTurn) */
    /* 0x40 */ u8 choices[8]; /* the neighbours that can be taken next, ends with 255 */
    /* 0x48 */ f32 blend_accel;
    /* 0x4C */ f32 blend_speed;
    /* 0x50 */ s16 node;
    /* 0x52 */ s16 next_node;
    /* 0x54 */ s16 unk_54;
    /* 0x56 */ s16 has_turned;
    /* 0x58 */ f32 scroll; /* of the texture on the links */
    /* 0x5C */ s16 last_node; /* taking it again is a step back */
    /* 0x5E */ s16 length;
    /* 0x60 */ s16 max_length;
    /* 0x62 */ s16 cursor; /* how much of the path is walked */
    /* 0x64 */ s16 depth; /* steps away from the path */
    /* 0x66 */ s16 pending_node;
    /* 0x68 */ s16 time_left;
    /* 0x6A */ s16 is_active;
    /* 0x6C */ s16 seed;
    /* 0x6E */ u8 pad_6E[0xA];
    /* 0x78 */ f32 blend;
    /* 0x7C */ s32 sound;
} TimedPathPuzzleVars;

#endif /* PVARS_TIMED_PATH_PUZZLE_H */

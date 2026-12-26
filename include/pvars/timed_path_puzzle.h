#ifndef PVARS_TIMED_PATH_PUZZLE_H
#define PVARS_TIMED_PATH_PUZZLE_H

#include "common.h"

/*
 * Class 2856 (MOBY_CLASS_INFILTRATOR_BALL).
 * Its update: UpdateTimedPathPuzzle, infiltrator_ball_update.
 */
typedef struct TimedPathPuzzleVars {
    /* 0x00 */ u8 pad_00[0x40];
    /* 0x40 */ u8 choices;
    /* 0x41 */ u8 pad_41[0x7];
    /* 0x48 */ f32 blend_accel;
    /* 0x4C */ f32 blend_speed;
    /* 0x50 */ s16 start_index;
    /* 0x52 */ s16 selected;
    /* 0x54 */ u8 pad_54[0x2];
    /* 0x56 */ s16 unk_56;
    /* 0x58 */ f32 charge;
    /* 0x5C */ s16 goal_index;
    /* 0x5E */ u16 max_length;
    /* 0x60 */ u8 pad_60[0x2];
    /* 0x62 */ s16 unk_62;
    /* 0x64 */ s16 unk_64;
    /* 0x66 */ u16 next_index;
    /* 0x68 */ s16 is_solved;
    /* 0x6A */ s16 is_locked;
    /* 0x6C */ u8 pad_6C[0xC];
    /* 0x78 */ f32 blend;
    /* 0x7C */ s32 sound;
} TimedPathPuzzleVars;

#endif /* PVARS_TIMED_PATH_PUZZLE_H */

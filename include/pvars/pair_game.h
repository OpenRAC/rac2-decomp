#ifndef PVARS_PAIR_GAME_H
#define PVARS_PAIR_GAME_H

#include "structs/vector.h"
#include "common.h"

/*
 * Class 2189.
 * Its update: pair_game_update.
 */
typedef struct PairGameVars {
    /* 0x00 */ void *children[2];
    /* 0x08 */ u8 reserved08[8];
    /* 0x10 */ Vec4 positions[2];
    /* 0x30 */ Vec4 velocities[2];
    /* 0x50 */ u8 reserved50[8];
    /* 0x58 */ s32 scores[2];
    /* 0x60 */ s32 is_counting;
    /* 0x64 */ s32 frames;
    /* 0x68 */ s32 delay;
} PairGameVars;

#endif /* PVARS_PAIR_GAME_H */

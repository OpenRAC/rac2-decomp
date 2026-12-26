#ifndef PVARS_PAIR_GAME_H
#define PVARS_PAIR_GAME_H

#include "common.h"

/*
 * Class 2189.
 * Its update: pair_game_update.
 */
typedef struct PairGameVars {
    /* 0x00 */ u8 pad_00[0x60];
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ s32 unk_68;
} PairGameVars;

#endif /* PVARS_PAIR_GAME_H */

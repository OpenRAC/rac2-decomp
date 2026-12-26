#ifndef PVARS_MAKTAR_PATH_FOLLOWER_H
#define PVARS_MAKTAR_PATH_FOLLOWER_H

#include "common.h"

/*
 * Class 2803.
 * Its update: path_l02_follower_update.
 */
typedef struct MaktarPathFollowerVars {
    /* 0x000 */ s32 unk_000;
    /* 0x004 */ f32 unk_004;
    /* 0x008 */ f32 unk_008;
    /* 0x00C */ u8 pad_00C[0x14];
    /* 0x020 */ f32 unk_020[4];
    /* 0x030 */ s32 from_index;
    /* 0x034 */ s32 unk_034;
    /* 0x038 */ f32 unk_038;
    /* 0x03C */ s32 unk_03C;
    /* 0x040 */ s32 unk_040;
    /* 0x044 */ f32 unk_044;
    /* 0x048 */ u8 pad_048[0x1C8];
} MaktarPathFollowerVars;

typedef char MaktarPathFollowerVarsSizeCheck[(sizeof(MaktarPathFollowerVars) == 0x210) ? 1 : -1];

#endif /* PVARS_MAKTAR_PATH_FOLLOWER_H */

#ifndef PVARS_PATH_FOLLOWER_H
#define PVARS_PATH_FOLLOWER_H

#include "common.h"

/*
 * Class 2591.
 * Its update: path_l11_follower_update.
 */
typedef struct PathFollowerVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 acceleration;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ s32 unk_1C;
} PathFollowerVars;

typedef char PathFollowerVarsSizeCheck[(sizeof(PathFollowerVars) == 0x20) ? 1 : -1];

#endif /* PVARS_PATH_FOLLOWER_H */

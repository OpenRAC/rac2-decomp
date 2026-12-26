#ifndef PVARS_MOBY4070_H
#define PVARS_MOBY4070_H

#include "structs/moby_blocks.h"

/*
 * Class 4070.
 * Its update: UpdateMoby4070.
 */
typedef struct Moby4070Vars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ u8 pad_050[0x70];
    /* 0x0C0 */ f32 unk_0C0[4];
    /* 0x0D0 */ f32 unk_0D0[4];
    /* 0x0E0 */ f32 unk_0E0[4];
    /* 0x0F0 */ f32 unk_0F0[4];
    /* 0x100 */ s32 path_idx_a;
    /* 0x104 */ s32 cuboid_index;
    /* 0x108 */ s32 anchor_idx;
    /* 0x10C */ u8 pad_10C[0xC];
    /* 0x118 */ void *path;
    /* 0x11C */ void *unk_11C;
    /* 0x120 */ f32 height;
    /* 0x124 */ s32 timer;
    /* 0x128 */ f32 unk_128;
    /* 0x12C */ f32 target_heading;
    /* 0x130 */ f32 unk_130;
    /* 0x134 */ s32 path_idx_b;
    /* 0x138 */ void *path_b;
    /* 0x13C */ f32 unk_13C;
    /* 0x140 */ f32 node[4];
    /* 0x150 */ u8 pad_150[0x30];
} Moby4070Vars;

typedef char Moby4070VarsSizeCheck[(sizeof(Moby4070Vars) == 0x180) ? 1 : -1];

#endif /* PVARS_MOBY4070_H */

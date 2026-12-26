#ifndef PVARS_SWAY_PATH_H
#define PVARS_SWAY_PATH_H

#include "structs/moby_blocks.h"

/*
 * Class 2934.
 * Its update: sway_path_update.
 */
typedef struct SwayPathVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ HitReaction reaction;
    /* 0x100 */ s32 unk_100;
    /* 0x104 */ s32 cuboid_index;
    /* 0x108 */ u8 pad_108[0x8];
    /* 0x110 */ s32 group;
    /* 0x114 */ u8 pad_114[0x8];
    /* 0x11C */ f32 unk_11C;
    /* 0x120 */ f32 unk_120[4];
    /* 0x130 */ f32 unk_130[4];
    /* 0x140 */ f32 phase_140;
    /* 0x144 */ f32 phase_144;
    /* 0x148 */ f32 phase_148;
    /* 0x14C */ f32 unk_14C;
    /* 0x150 */ s32 unk_150;
    /* 0x154 */ f32 unk_154;
    /* 0x158 */ f32 acceleration;
    /* 0x15C */ f32 unk_15C;
    /* 0x160 */ f32 unk_160;
    /* 0x164 */ void *path;
    /* 0x168 */ s32 timer;
    /* 0x16C */ s32 sound;
} SwayPathVars;

typedef char SwayPathVarsSizeCheck[(sizeof(SwayPathVars) == 0x170) ? 1 : -1];

#endif /* PVARS_SWAY_PATH_H */

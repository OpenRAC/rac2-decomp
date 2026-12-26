#ifndef PVARS_SPACE_ENEMY_H
#define PVARS_SPACE_ENEMY_H

#include "structs/moby_blocks.h"

/*
 * Class 2428.
 * Its update: space_enemy_aim_and_fire.
 */
typedef struct SpaceEnemyVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ u8 pad_020[0x160];
    /* 0x180 */ TargetInfo info;
    /* 0x1B0 */ HitReaction reaction;
    /* 0x260 */ s32 unk_260;
    /* 0x264 */ s32 unk_264;
    /* 0x268 */ s32 timer;
    /* 0x26C */ s32 unk_26C;
    /* 0x270 */ u8 pad_270[0x10];
    /* 0x280 */ f32 unk_280[4];
    /* 0x290 */ u8 pad_290[0x30];
    /* 0x2C0 */ f32 unk_2C0[4];
    /* 0x2D0 */ u8 pad_2D0[0x20];
    /* 0x2F0 */ s32 sound_2F0;
    /* 0x2F4 */ s32 sound_2F4;
    /* 0x2F8 */ u8 pad_2F8[0x8];
} SpaceEnemyVars;

typedef char SpaceEnemyVarsSizeCheck[(sizeof(SpaceEnemyVars) == 0x300) ? 1 : -1];

#endif /* PVARS_SPACE_ENEMY_H */

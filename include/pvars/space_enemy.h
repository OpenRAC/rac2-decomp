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
    /* 0x260 */ s32 target_index;
    /* 0x264 */ s32 can_fire;
    /* 0x268 */ s32 timer;
    /* 0x26C */ s32 unk_26C;
    /* 0x270 */ Manipulator joint2_part;
    /* 0x2B0 */ Manipulator joint3_part;
    /* 0x2F0 */ s32 sound_2F0;
    /* 0x2F4 */ s32 sound_2F4;
    /* 0x2F8 */ u8 pad_2F8[0x8];
} SpaceEnemyVars;

typedef char SpaceEnemyVarsSizeCheck[(sizeof(SpaceEnemyVars) == 0x300) ? 1 : -1];

#endif /* PVARS_SPACE_ENEMY_H */

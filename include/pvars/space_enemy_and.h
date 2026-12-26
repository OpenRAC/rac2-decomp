#ifndef PVARS_SPACE_ENEMY_AND_H
#define PVARS_SPACE_ENEMY_AND_H

#include "structs/moby_blocks.h"

/*
 * Class 2391.
 * Its update: space_enemy_move_and_fire.
 */
typedef struct SpaceEnemyAndVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ u8 pad_020[0x160];
    /* 0x180 */ TargetInfo info;
    /* 0x1B0 */ s32 target;
    /* 0x1B4 */ s32 has_callback;
    /* 0x1B8 */ s32 fire_delay;
    /* 0x1BC */ s32 loop_sound;
    /* 0x1C0 */ s32 near_sound;
    /* 0x1C4 */ u8 pad_1C4[0xC];
} SpaceEnemyAndVars;

typedef char SpaceEnemyAndVarsSizeCheck[(sizeof(SpaceEnemyAndVars) == 0x1D0) ? 1 : -1];

#endif /* PVARS_SPACE_ENEMY_AND_H */

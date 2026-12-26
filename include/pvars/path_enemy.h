#ifndef PVARS_PATH_ENEMY_H
#define PVARS_PATH_ENEMY_H

#include "structs/moby_blocks.h"

/*
 * Class 4076.
 * Its update: path_shooter_update.
 */
typedef struct PathEnemyVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ ColorFade fade;
    /* 0x060 */ HitReaction reaction;
    /* 0x110 */ s32 zone;
    /* 0x114 */ s32 group_id;
    /* 0x118 */ u8 pad_118[0x4];
    /* 0x11C */ s32 slot;
    /* 0x120 */ MoveController move;
    /* 0x210 */ f32 last_position[4];
    /* 0x220 */ s32 stop_point;
    /* 0x224 */ s32 cursor;
    /* 0x228 */ f32 back_heading;
    /* 0x22C */ s32 attack_delay;
    /* 0x230 */ u8 pad_230[0x28];
    /* 0x258 */ s32 anim_index;
    /* 0x25C */ s32 fall_delay;
} PathEnemyVars;

typedef char PathEnemyVarsSizeCheck[(sizeof(PathEnemyVars) == 0x260) ? 1 : -1];

#endif /* PVARS_PATH_ENEMY_H */

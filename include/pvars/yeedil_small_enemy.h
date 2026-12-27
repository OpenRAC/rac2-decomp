#ifndef PVARS_YEEDIL_SMALL_ENEMY_H
#define PVARS_YEEDIL_SMALL_ENEMY_H

#include "structs/moby_blocks.h"

/* Moby.behavior */
enum YeedilSmallEnemyBehavior {
    YEEDIL_SMALL_ENEMY_FIGHTS = 1,
    YEEDIL_SMALL_ENEMY_WAS_HIT = 2
};

/* Moby.state */
enum YeedilSmallEnemyState {
    YEEDIL_SMALL_ENEMY_LANDS = 1,
    YEEDIL_SMALL_ENEMY_CHASES = 2,
    YEEDIL_SMALL_ENEMY_STEPS_BACK = 3,
    YEEDIL_SMALL_ENEMY_HITS = 4,
    YEEDIL_SMALL_ENEMY_IS_THROWN = 7
};

/*
 * Class 4510.
 * Its update: yeedil_small_enemy_update.
 */
typedef struct YeedilSmallEnemyVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ MoveController move;
    /* 0x140 */ HitReaction reaction;
    /* 0x1F0 */ AimTarget aim;
    /* 0x210 */ f32 push_velocity[4];
    /* 0x220 */ u8 pad_220[0x10];
    /* 0x230 */ f32 eye_offset[4];
    /* 0x240 */ u8 pad_240[0x30];
    /* 0x270 */ s32 aim_target;
    /* 0x274 */ u8 pad_274[0xC];
    /* 0x280 */ s32 unk_280;
    /* 0x284 */ s32 turns_left;
    /* 0x288 */ f32 turn_speed;
    /* 0x28C */ u8 pad_28C[0x24];
    /* 0x2B0 */ JointTurn head_turn;
} YeedilSmallEnemyVars;

typedef char YeedilSmallEnemyVarsSizeCheck[(sizeof(YeedilSmallEnemyVars) == 0x330) ? 1 : -1];

#endif /* PVARS_YEEDIL_SMALL_ENEMY_H */

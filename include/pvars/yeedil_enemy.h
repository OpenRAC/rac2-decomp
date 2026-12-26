#ifndef PVARS_YEEDIL_ENEMY_H
#define PVARS_YEEDIL_ENEMY_H

#include "structs/moby_blocks.h"

/*
 * Class 4856.
 * Its update: yeedil_enemy_update.
 */
typedef struct YeedilEnemyVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ AimTarget aim;
    /* 0x070 */ u8 pad_070[0x10];
    /* 0x080 */ s32 aim_target;
    /* 0x084 */ s32 home_cuboid;
    /* 0x088 */ u8 pad_088[0x8];
    /* 0x090 */ JointTurn joint0_turn;
    /* 0x110 */ JointTurn joint1_turn;
    /* 0x190 */ s32 turn_side;
    /* 0x194 */ f32 turn_speed;
    /* 0x198 */ f32 turn_speed_velocity;
    /* 0x19C */ f32 turn_velocity;
    /* 0x1A0 */ u8 pad_1A0[0x70];
} YeedilEnemyVars;

typedef char YeedilEnemyVarsSizeCheck[(sizeof(YeedilEnemyVars) == 0x210) ? 1 : -1];

#endif /* PVARS_YEEDIL_ENEMY_H */

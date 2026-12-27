#ifndef PVARS_JOBA_TURRET_ENEMY_H
#define PVARS_JOBA_TURRET_ENEMY_H

#include "structs/moby_blocks.h"

struct Moby;

/* Moby.state */
enum JobaTurretEnemyState {
    FLAMETHROWER_ROBOT_STANDS = 3,
    FLAMETHROWER_ROBOT_PAUSES = 5,
    FLAMETHROWER_ROBOT_IS_PUSHED = 6,
    FLAMETHROWER_ROBOT_CHASES = 7,
    FLAMETHROWER_ROBOT_BURNS = 9,
    FLAMETHROWER_ROBOT_CELEBRATES = 10,
    FLAMETHROWER_ROBOT_IS_HIT = 11,
    FLAMETHROWER_ROBOT_IS_THROWN_OUT = 12 /* of the arena */
};

/*
 * Class 3572.
 * Its update: flamethrower_robot_update_l11.
 */
typedef struct JobaTurretEnemyVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ HitReaction reaction;
    /* 0x100 */ MoveController move;
    /* 0x1F0 */ BreakableParts parts;
    /* 0x204 */ u8 pad_204[0xC];
    /* 0x210 */ AimTarget aim;
    /* 0x230 */ f32 rot_rows[4];
    /* 0x240 */ u8 pad_240[0x20];
    /* 0x260 */ f32 up[4];
    /* 0x270 */ f32 joint1_pos[4];
    /* 0x280 */ f32 joint2_pos[4];
    /* 0x290 */ f32 glow_size;
    /* 0x294 */ u8 pad_294[0x4];
    /* 0x298 */ s32 unk_298;
    /* 0x29C */ u8 pad_29C[0x4];
    /* 0x2A0 */ f32 flame_goal[4];
    /* 0x2B0 */ f32 pivot[4];
    /* 0x2C0 */ s32 group;
    /* 0x2C4 */ struct Moby *target;
    /* 0x2C8 */ f32 turn_direction;
    /* 0x2CC */ s32 aim_target;
    /* 0x2D0 */ s16 sees_target;
    /* 0x2D2 */ s16 was_hit;
    /* 0x2D4 */ s16 mode;
    /* 0x2D6 */ u16 timer;
    /* 0x2D8 */ s16 active;
    /* 0x2DA */ s16 unk_2DA;
    /* 0x2DC */ u8 pad_2DC[0x4];
    /* 0x2E0 */ JointTurn joint5_turn;
} JobaTurretEnemyVars;

typedef char JobaTurretEnemyVarsSizeCheck[(sizeof(JobaTurretEnemyVars) == 0x360) ? 1 : -1];

#endif /* PVARS_JOBA_TURRET_ENEMY_H */

#ifndef PVARS_TUMBLING_FIGHTER_H
#define PVARS_TUMBLING_FIGHTER_H

#include "structs/moby_blocks.h"

/*
 * Class 3403.
 * Its update: UpdateTumbleAndFireStates.
 */
typedef struct TumblingFighterVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ AimTarget aim;
    /* 0x070 */ u8 pad_070[0x10];
    /* 0x080 */ MoveController move;
    /* 0x170 */ HitReaction reaction;
    /* 0x220 */ Manipulator part_220;
    /* 0x260 */ Manipulator part_260;
    /* 0x2A0 */ f32 throw_velocity[4];
    /* 0x2B0 */ f32 spin_x;
    /* 0x2B4 */ f32 spin_y;
    /* 0x2B8 */ f32 spin_z;
    /* 0x2BC */ u8 pad_2BC[0x4];
    /* 0x2C0 */ f32 landing_point[4];
    /* 0x2D0 */ s32 fire_timer;
    /* 0x2D4 */ f32 turn_speed;
    /* 0x2D8 */ s32 sees_target;
    /* 0x2DC */ f32 sway;
    /* 0x2E0 */ f32 sway_step;
    /* 0x2E4 */ s32 anim_speed;
    /* 0x2E8 */ s32 aim_target;
    /* 0x2EC */ u8 pad_2EC[0x2];
    /* 0x2EE */ s16 gun_side;
} TumblingFighterVars;

typedef char TumblingFighterVarsSizeCheck[(sizeof(TumblingFighterVars) == 0x2F0) ? 1 : -1];

#endif /* PVARS_TUMBLING_FIGHTER_H */

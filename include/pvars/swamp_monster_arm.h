#ifndef PVARS_SWAMP_MONSTER_ARM_H
#define PVARS_SWAMP_MONSTER_ARM_H

#include "structs/moby_blocks.h"

/* Moby.behavior */
enum SwampMonsterArmBehavior {
    SWAMP_ARM_STARTS = 0,
    SWAMP_ARM_SLEEPS = 1,
    SWAMP_ARM_GOES_DOWN = 2,
    SWAMP_ARM_COMES_UP = 3,
    SWAMP_ARM_IS_UNDER_WATER = 4,
    SWAMP_ARM_WAITS = 5,
    SWAMP_ARM_HITS = 6,
    SWAMP_ARM_IS_HIT = 7,
    SWAMP_ARM_STARTS_TO_DIE = 8,
    SWAMP_ARM_DIES = 9
};

/*
 * Class 2701 (MOBY_CLASS_SWAMP_MONSTER_I_ARM).
 * Its update: swamp_monster_arm_update.
 */
typedef struct SwampMonsterArmVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ ColorFade fade;
    /* 0x060 */ AimTarget aim;
    /* 0x080 */ f32 home[4];
    /* 0x090 */ f32 goal[4]; /* where it moves to, inside its path */
    /* 0x0A0 */ f32 push[4]; /* from the last hit */
    /* 0x0B0 */ s32 body_index;
    /* 0x0B4 */ s32 splash_index; /* the moby that is at the arm's foot */
    /* 0x0B8 */ s32 path_index;
    /* 0x0BC */ s32 attack_delay;
    /* 0x0C0 */ s32 rest_delay;
    /* 0x0C4 */ s32 timer_C4;
    /* 0x0C8 */ s32 is_second_kind; /* it has other animations */
    /* 0x0CC */ f32 turn_velocity;
    /* 0x0D0 */ f32 asleep_height;
    /* 0x0D4 */ f32 start_height;
    /* 0x0D8 */ s32 *shared_delay;
    /* 0x0DC */ u8 is_first_frame;
    /* 0x0DD */ u8 is_turned_right;
    /* 0x0DE */ u8 has_hit; /* in this swing */
    /* 0x0DF */ u8 pad_0DF[0x1];
    /* 0x0E0 */ s32 asleep_target;
    /* 0x0E4 */ s32 drop_index; /* what it leaves behind; -1: nothing */
    /* 0x0E8 */ s32 waiting_target;
    /* 0x0EC */ s32 awake_target;
    /* 0x0F0 */ s32 aim_target;
    /* 0x0F4 */ u8 pad_0F4[0xC];
} SwampMonsterArmVars;

typedef char SwampMonsterArmVarsSizeCheck[(sizeof(SwampMonsterArmVars) == 0x100) ? 1 : -1];

#endif /* PVARS_SWAMP_MONSTER_ARM_H */

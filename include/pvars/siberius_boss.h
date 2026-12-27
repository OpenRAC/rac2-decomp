#ifndef PVARS_SIBERIUS_BOSS_H
#define PVARS_SIBERIUS_BOSS_H

#include "structs/moby_blocks.h"
#include "structs/cam_override.h"

struct Moby;

/* Moby.state */
enum SiberiusBossState {
    SIBERIUS_BOSS_WAITS = 1,
    SIBERIUS_BOSS_STARTS_FIGHT = 2,
    SIBERIUS_BOSS_COMES_IN = 3,
    SIBERIUS_BOSS_STANDS = 4,
    SIBERIUS_BOSS_PREPARES_ATTACK = 5,
    SIBERIUS_BOSS_ATTACKS_WITH_POSE = 6,
    SIBERIUS_BOSS_FIRES_BEAM = 7,
    SIBERIUS_BOSS_LAUNCHES_GROUP = 8,
    SIBERIUS_BOSS_SPAWNS_GROUP_MEMBER = 9,
    SIBERIUS_BOSS_LAUGHS = 10,
    SIBERIUS_BOSS_LEAVES = 11,
    SIBERIUS_BOSS_IS_HIT = 12,
    SIBERIUS_BOSS_ENDS_FIGHT = 13,
    SIBERIUS_BOSS_WAITS_FOR_SCENE = 14
};

/*
 * Class 3679.
 * Its update: boss_update.
 */
typedef struct SiberiusBossVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ MoveController move;
    /* 0x140 */ AimTarget aim;
    /* 0x160 */ ColorFade fade;
    /* 0x170 */ s32 cuboid_index;
    /* 0x174 */ s32 mount_index;
    /* 0x178 */ s32 linked_moby;
    /* 0x17C */ s32 linked_moby_2;
    /* 0x180 */ s32 group_180;
    /* 0x184 */ void *group_184;
    /* 0x188 */ s32 aim_target;
    /* 0x18C */ s32 request_key;
    /* 0x190 */ u8 pad_190[0xD0];
    /* 0x260 */ JointTurn joint1_turn;
    /* 0x2E0 */ JointTurn joint3_turn;
    /* 0x360 */ JointTurn joint2_turn;
    /* 0x3E0 */ f32 move_goal[4];
    /* 0x3F0 */ f32 up[4];
    /* 0x400 */ f32 platform_offset[4];
    /* 0x410 */ struct Moby *main_part;
    /* 0x414 */ Moby *child;
    /* 0x418 */ Moby *target;
    /* 0x41C */ s32 group_size;
    /* 0x420 */ s32 tier;
    /* 0x424 */ f32 yaw_velocity;
    /* 0x428 */ f32 rot_velocity;
    /* 0x42C */ s32 hit_delay;
    /* 0x430 */ f32 health_goal;
    /* 0x434 */ f32 move_speed;
    /* 0x438 */ s32 wait_frames;
    /* 0x43C */ s32 next_action;
    /* 0x440 */ s32 turn_side;
    /* 0x444 */ s32 handler_a;
    /* 0x448 */ s32 length;
    /* 0x44C */ u8 pad_44C[0x4];
    /* 0x450 */ CamOverride *camera;
    /* 0x454 */ f32 hover_phase;
    /* 0x458 */ s32 shots_left;
    /* 0x45C */ u8 pad_45C[0x24];
} SiberiusBossVars;

typedef char SiberiusBossVarsSizeCheck[(sizeof(SiberiusBossVars) == 0x480) ? 1 : -1];

#endif /* PVARS_SIBERIUS_BOSS_H */

#ifndef PVARS_OOZLA_SWAMP_BEAST_H
#define PVARS_OOZLA_SWAMP_BEAST_H

#include "structs/moby_blocks.h"

/* Moby.behavior */
enum OozlaSwampBeastBehavior {
    SWAMP_BEAST_IS_UNDER_WATER = 0,
    SWAMP_BEAST_JUMPS_OUT = 2,
    SWAMP_BEAST_IS_ON_LAND = 3,
    SWAMP_BEAST_HITS = 4,
    SWAMP_BEAST_IS_HIT = 5,
    SWAMP_BEAST_SINKS = 6,
    SWAMP_BEAST_DIES = 7
};

/*
 * Class 2466 (MOBY_CLASS_MUTANT_SWAMP_BEAST).
 * Its update: mutant_swamp_beast_update.
 */
typedef struct OozlaSwampBeastVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ u8 pad_050[0x10];
    /* 0x060 */ HitReaction reaction;
    /* 0x110 */ MoveController move;
    /* 0x200 */ f32 home[4];
    /* 0x210 */ f32 unk_210;
    /* 0x214 */ f32 movement_step;
    /* 0x218 */ f32 angular_step;
    /* 0x21C */ f32 unk_21C;
    /* 0x220 */ f32 unk_220;
    /* 0x224 */ u8 pad_224[0xC];
    /* 0x230 */ AimTarget aim;
    /* 0x250 */ JointTurn joint6_turn;
    /* 0x2D0 */ f32 goal[4];
    /* 0x2E0 */ f32 patrol_goal[4];
    /* 0x2F0 */ f32 last_step[4];
    /* 0x300 */ u8 pad_300[0x8];
    /* 0x308 */ s32 start_path;
    /* 0x30C */ s32 chase_path;
    /* 0x310 */ s32 ids[4];
    /* 0x320 */ s32 unk_320;
    /* 0x324 */ u8 pad_324[0x8];
    /* 0x32C */ s32 handle;
    /* 0x330 */ s32 timer;
    /* 0x334 */ s32 timer_334;
    /* 0x338 */ u8 pad_338[0x4];
    /* 0x33C */ void *group_count;
    /* 0x340 */ s32 has_ground;
    /* 0x344 */ u8 pad_344[0x8];
    /* 0x34C */ f32 height;
    /* 0x350 */ u32 glow_effect;
    /* 0x354 */ f32 yaw_velocity;
    /* 0x358 */ f32 pitch_velocity;
    /* 0x35C */ u8 touches_hero;
    /* 0x35D */ u8 touched_hero;
    /* 0x35E */ u8 pad_35E[0x2];
    /* 0x360 */ s32 timer_360;
    /* 0x364 */ s32 jump_path;
    /* 0x368 */ void *group_stage;
    /* 0x36C */ void *next_stage;
    /* 0x370 */ void *group_leader;
    /* 0x374 */ s32 is_airborne;
    /* 0x378 */ s32 stage_seen;
    /* 0x37C */ f32 scale;
    /* 0x380 */ s32 patrol_index;
    /* 0x384 */ s32 attached_index;
    /* 0x388 */ f32 range;
    /* 0x38C */ u8 pad_38C[0x4];
    /* 0x390 */ s32 near_record;
    /* 0x394 */ s32 far_record;
    /* 0x398 */ s32 aim_target;
    /* 0x39C */ f32 attack_distance;
} OozlaSwampBeastVars;

typedef char OozlaSwampBeastVarsSizeCheck[(sizeof(OozlaSwampBeastVars) == 0x3A0) ? 1 : -1];

#endif /* PVARS_OOZLA_SWAMP_BEAST_H */

#ifndef PVARS_RANGED_ENEMY_H
#define PVARS_RANGED_ENEMY_H

#include "structs/moby_blocks.h"

struct Moby;

/* Moby.behavior */
enum RangedEnemyBehavior {
    BRUTE_IS_CALM = 0,
    BRUTE_IS_ALERT = 1, /* until call_delay has run out */
    BRUTE_FIGHTS = 2,
    BRUTE_WAS_HIT = 3,
    BRUTE_ARRIVES = 4
};

/* Moby.state */
enum RangedEnemyState {
    BRUTE_STANDS = 1,
    BRUTE_WANDERS = 2,
    BRUTE_STANDS_ALERT = 3,
    BRUTE_STEPS_ASIDE_ALERT = 4,
    BRUTE_LOOKS_AROUND = 5,
    BRUTE_WALKS_BACK = 6,
    BRUTE_WAITS_ALERT = 7,
    BRUTE_NOTICES = 8,
    BRUTE_TURNS = 9,
    BRUTE_AIMS = 10,
    BRUTE_SHOOTS = 11,
    BRUTE_PAUSES = 12, /* longer animation when the player was hit */
    BRUTE_STEPS_ASIDE = 13,
    BRUTE_HITS = 14, /* the player is close */
    BRUTE_LOADS = 15,
    BRUTE_IS_HIT = 16,
    BRUTE_WAITS_FOR_PATH = 17,
    BRUTE_FOLLOWS_PATH = 18,
    BRUTE_GROUP_WAITS = 19, /* until the player comes: then the group plays a scene */
    BRUTE_GROUP_AIMS = 20,
    BRUTE_GROUP_SHOOTS = 21,
    BRUTE_RUNS_BACK = 22
};

/*
 * Class 2501.
 * Its update: ranged_enemy_update_l02, ranged_enemy_update_l15.
 */
typedef struct RangedEnemyVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ HitReaction reaction;
    /* 0x100 */ MoveController move;
    /* 0x1F0 */ AimTarget aim;
    /* 0x210 */ JointTurn joint1_turn;
    /* 0x290 */ JointTurn joint2_turn;
    /* 0x310 */ s16 unk_310;
    /* 0x312 */ s16 unk_312;
    /* 0x314 */ s32 unk_314;
    /* 0x318 */ s32 path;
    /* 0x31C */ s32 unk_31C;
    /* 0x320 */ s32 path_2;
    /* 0x324 */ s32 cuboid_index_324;
    /* 0x328 */ s32 group;
    /* 0x32C */ s32 cuboid_index_32C;
    /* 0x330 */ s32 unk_330;
    /* 0x334 */ s32 home_cuboid;
    /* 0x338 */ s32 path_timer;
    /* 0x33C */ s32 was_called;
    /* 0x340 */ f32 target[4];
    /* 0x350 */ f32 goal_x;
    /* 0x354 */ f32 goal_y;
    /* 0x358 */ u8 pad_358[0x8];
    /* 0x360 */ f32 shot_target[4];
    /* 0x370 */ struct Moby *attached_moby;
    /* 0x374 */ s16 call_delay;
    /* 0x376 */ s16 timer_376;
    /* 0x378 */ s16 timer_378;
    /* 0x37A */ s16 unk_37A;
    /* 0x37C */ f32 side_step;
    /* 0x380 */ s16 timer_380;
    /* 0x382 */ s16 idle_frames;
    /* 0x384 */ s16 can_attack;
    /* 0x386 */ s16 timer_386;
    /* 0x388 */ f32 phase;
    /* 0x38C */ f32 glow_phase;
} RangedEnemyVars;

typedef char RangedEnemyVarsSizeCheck[(sizeof(RangedEnemyVars) == 0x390) ? 1 : -1];

#endif /* PVARS_RANGED_ENEMY_H */

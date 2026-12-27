#ifndef PVARS_CHAINBLADE_H
#define PVARS_CHAINBLADE_H

#include "structs/moby_blocks.h"

struct Moby;

/* Moby.behavior */
enum ChainbladeBehavior {
    CHAINBLADE_ON_GROUND = 1,
    CHAINBLADE_IN_AIR = 2,
    CHAINBLADE_WAS_HIT = 3
};

/* Moby.state */
enum ChainbladeState {
    CHAINBLADE_WAITS = 1,
    CHAINBLADE_FLIES_TO_ARENA = 2,
    CHAINBLADE_FLIES_TO_REST = 3, /* the helper fights in the meantime */
    CHAINBLADE_RESTS = 4,
    CHAINBLADE_WALKS = 6,
    CHAINBLADE_SWINGS = 7,
    CHAINBLADE_IS_HIT = 8,
    CHAINBLADE_IS_DEAD = 9,
    CHAINBLADE_GESTURES = 10, /* then goes back to previous_state */
    CHAINBLADE_FLIES = 11,
    CHAINBLADE_THROWS_LEFT = 12,
    CHAINBLADE_HOLDS_LEFT = 13,
    CHAINBLADE_PULLS_LEFT = 14,
    CHAINBLADE_THROWS_RIGHT = 15,
    CHAINBLADE_HOLDS_RIGHT = 16,
    CHAINBLADE_PULLS_RIGHT = 17,
    CHAINBLADE_IS_HIT_IN_AIR = 18,
    CHAINBLADE_TAKES_OFF = 19,
    CHAINBLADE_LANDS = 20
};

/*
 * Class 2552 (MOBY_CLASS_CHAINBLADE).
 * Its update: chainblade_update.
 */
typedef struct ChainbladeVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ u8 pad_050[0x10];
    /* 0x060 */ HitReaction reaction;
    /* 0x110 */ MoveController move;
    /* 0x200 */ AimTarget aim;
    /* 0x220 */ Manipulator left_block;
    /* 0x260 */ Manipulator right_block;
    /* 0x2A0 */ void *links;
    /* 0x2A4 */ u8 pad_2A4[0xC];
    /* 0x2B0 */ void *unk_2B0;
    /* 0x2B4 */ u8 pad_2B4[0xC];
    /* 0x2C0 */ f32 waypoint[4];
    /* 0x2D0 */ f32 anchor[4];
    /* 0x2E0 */ u8 pad_2E0[0x10];
    /* 0x2F0 */ f32 pitch_velocity;
    /* 0x2F4 */ f32 random_angle;
    /* 0x2F8 */ u8 pad_2F8[0x8];
    /* 0x300 */ Moby *child;
    /* 0x304 */ f32 orbit_speed;
    /* 0x308 */ f32 orbit_angle;
    /* 0x30C */ struct Moby *target;
    /* 0x310 */ Moby *boss;
    /* 0x314 */ s32 aim_target;
    /* 0x318 */ s16 was_hit;
    /* 0x31A */ s16 phase;
    /* 0x31C */ s16 throw_delay;
    /* 0x31E */ s16 elapsed;
    /* 0x320 */ s16 has_hit;
    /* 0x322 */ s16 sees_target;
    /* 0x324 */ s16 previous_state;
    /* 0x326 */ s16 previous_behavior;
    /* 0x328 */ s16 chain_thrown;
    /* 0x32A */ s16 throw_frames;
    /* 0x32C */ s16 is_blocked;
    /* 0x32E */ s16 timer;
    /* 0x330 */ s8 hit_cooldown;
    /* 0x331 */ u8 pad_331[0xF];
    /* 0x340 */ JointTurn joint6_turn;
} ChainbladeVars;

typedef char ChainbladeVarsSizeCheck[(sizeof(ChainbladeVars) == 0x3C0) ? 1 : -1];

#endif /* PVARS_CHAINBLADE_H */

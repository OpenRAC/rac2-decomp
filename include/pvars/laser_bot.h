#ifndef PVARS_LASER_BOT_H
#define PVARS_LASER_BOT_H

#include "structs/moby_blocks.h"

/* Moby.behavior */
enum LaserBotBehavior {
    LASER_BOT_IS_CALM = 0,
    LASER_BOT_WAS_HIT = 3
};

/* Moby.state */
enum LaserBotState {
    LASER_BOT_GOES_TO_PATH = 2,
    LASER_BOT_FOLLOWS_PATH = 3, /* with its beam on */
    LASER_BOT_WAITS_FOR_CLANK = 4,
    LASER_BOT_SHOOTS_AT_CLANK = 5,
    LASER_BOT_IS_OFF = 9
};

/*
 * Class 4093 (MOBY_CLASS_MEGACORP_LASER_BOT).
 * Its update: laser_bot_update.
 */
typedef struct LaserBotVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ ColorFade fade;
    /* 0x060 */ HitReaction reaction;
    /* 0x110 */ MoveController move;
    /* 0x200 */ JointTurn joint0_turn;
    /* 0x280 */ s32 path;
    /* 0x284 */ s32 home_cuboid;
    /* 0x288 */ s32 is_awake;
    /* 0x28C */ s32 unk_28C;
    /* 0x290 */ s32 has_noticed;
    /* 0x294 */ s32 cuboid_index;
    /* 0x298 */ s32 is_group_leader;
    /* 0x29C */ f32 wobble_phase;
    /* 0x2A0 */ f32 trail[4][2][4];
    /* 0x320 */ s16 timer_320;
    /* 0x322 */ s16 timer_322;
    /* 0x324 */ u8 pad_324[0x8];
    /* 0x32C */ s16 path_point;
    /* 0x32E */ u8 pad_32E[0x2];
    /* 0x330 */ f32 unk_330;
    /* 0x334 */ s16 trail_slot;
    /* 0x336 */ s16 shots;
    /* 0x338 */ s32 gun;
    /* 0x33C */ f32 speed;
    /* 0x340 */ s32 voice_index;
    /* 0x344 */ u8 pad_344[0xC];
} LaserBotVars;

typedef char LaserBotVarsSizeCheck[(sizeof(LaserBotVars) == 0x350) ? 1 : -1];

#endif /* PVARS_LASER_BOT_H */

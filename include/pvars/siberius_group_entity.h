#ifndef PVARS_SIBERIUS_GROUP_ENTITY_H
#define PVARS_SIBERIUS_GROUP_ENTITY_H

#include "structs/moby_blocks.h"

/* Moby.behavior */
enum SiberiusGroupEntityBehavior {
    GROUP_ENTITY_IS_CALM = 0,
    GROUP_ENTITY_FIGHTS = 2
};

/* Moby.state */
enum SiberiusGroupEntityState {
    GROUP_ENTITY_FOLLOWS_GROUP = 1,
    GROUP_ENTITY_FLIES_AT_TARGET = 3,
    GROUP_ENTITY_STARTS_ATTACK = 4,
    GROUP_ENTITY_ATTACKS = 5,
    GROUP_ENTITY_HAS_HIT = 6,
    GROUP_ENTITY_SLOWS_DOWN = 9,
    GROUP_ENTITY_GROWS = 10
};

/*
 * Class 3357.
 * Its update: group_entity_update.
 */
typedef struct SiberiusGroupEntityVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ HitReaction reaction;
    /* 0x100 */ AimTarget aim;
    /* 0x120 */ MoveController move;
    /* 0x210 */ u8 pad_210[0x4];
    /* 0x214 */ s32 aim_target;
    /* 0x218 */ s16 was_hit;
    /* 0x21A */ u16 lives_left;
    /* 0x21C */ u8 pad_21C[0x4];
    /* 0x220 */ f32 goal_offset[4];
    /* 0x230 */ f32 platform_rotation[4];
    /* 0x240 */ s16 timer_240;
    /* 0x242 */ s16 timer_242;
    /* 0x244 */ u8 pad_244[0xC];
    /* 0x250 */ f32 height_offset;
    /* 0x254 */ f32 length_speeds[2];
    /* 0x25C */ u8 pad_25C[0x4];
    /* 0x260 */ void *platform;
    /* 0x264 */ s32 slot;
    /* 0x268 */ u8 pad_268[0x18];
} SiberiusGroupEntityVars;

typedef char SiberiusGroupEntityVarsSizeCheck[(sizeof(SiberiusGroupEntityVars) == 0x280) ? 1 : -1];

#endif /* PVARS_SIBERIUS_GROUP_ENTITY_H */

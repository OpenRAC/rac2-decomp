#ifndef PVARS_SIBERIUS_ENTITY_ACTIONS_H
#define PVARS_SIBERIUS_ENTITY_ACTIONS_H

#include "structs/moby_blocks.h"

/* Moby.behavior */
enum SiberiusEntityActionsBehavior {
    SIBERIUS_ENTITY_IS_CALM = 0,
    SIBERIUS_ENTITY_IS_ALERT = 1,
    SIBERIUS_ENTITY_FIGHTS = 2,
    SIBERIUS_ENTITY_WAS_HIT = 3
};

/* Moby.state */
enum SiberiusEntityActionsState {
    SIBERIUS_ENTITY_STANDS = 1,
    SIBERIUS_ENTITY_WANDERS = 2,
    SIBERIUS_ENTITY_STANDS_ALERT = 3,
    SIBERIUS_ENTITY_WANDERS_ALERT = 4,
    SIBERIUS_ENTITY_CHASES = 6,
    SIBERIUS_ENTITY_HITS = 7,
    SIBERIUS_ENTITY_WAITS_FOR_GROUP = 9,
    SIBERIUS_ENTITY_GETS_UP = 10
};

/*
 * Class 3369.
 * Its update: UpdateSiberiusEntityActions.
 */
typedef struct SiberiusEntityActionsVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ MoveController move;
    /* 0x140 */ HitReaction reaction;
    /* 0x1F0 */ BreakableParts parts;
    /* 0x204 */ u8 pad_204[0xC];
    /* 0x210 */ AimTarget aim;
    /* 0x230 */ JointTurn joint7_turn;
    /* 0x2B0 */ s32 unk_2B0;
    /* 0x2B4 */ f32 unk_2B4;
    /* 0x2B8 */ s32 watched_group;
    /* 0x2BC */ s32 unk_2BC;
    /* 0x2C0 */ u8 pad_2C0[0x10];
    /* 0x2D0 */ s32 was_hit;
    /* 0x2D4 */ s32 is_leader;
    /* 0x2D8 */ u8 pad_2D8[0x4];
    /* 0x2DC */ f32 smoothed_angle;
    /* 0x2E0 */ f32 vec_2E0[4];
    /* 0x2F0 */ f32 target_offset[4];
    /* 0x300 */ f32 target[4];
    /* 0x310 */ f32 platform_position[4];
    /* 0x320 */ f32 platform_rotation[4];
    /* 0x330 */ void *first_blade;
    /* 0x334 */ void *second_blade;
    /* 0x338 */ void *platform;
    /* 0x33C */ f32 floor_height;
    /* 0x340 */ s32 group_glow_time;
    /* 0x344 */ s32 call_delay;
    /* 0x348 */ s32 timer_348;
    /* 0x34C */ u8 pad_34C[0x4];
    /* 0x350 */ s32 needed_cutscene;
    /* 0x354 */ u8 pad_354[0x1C];
} SiberiusEntityActionsVars;

typedef char SiberiusEntityActionsVarsSizeCheck[(sizeof(SiberiusEntityActionsVars) == 0x370) ? 1 : -1];

#endif /* PVARS_SIBERIUS_ENTITY_ACTIONS_H */

#ifndef PVARS_SIBERIUS_SHOOTER_ENTITY_H
#define PVARS_SIBERIUS_SHOOTER_ENTITY_H

#include "structs/moby_blocks.h"

/*
 * Class 3370.
 * Its update: shooter_entity_update.
 */
typedef struct SiberiusShooterEntityVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ MoveController move;
    /* 0x140 */ HitReaction reaction;
    /* 0x1F0 */ BreakableParts parts;
    /* 0x204 */ u8 pad_204[0xC];
    /* 0x210 */ AimTarget aim;
    /* 0x230 */ JointTurn joint5_turn;
    /* 0x2B0 */ s32 unk_2B0;
    /* 0x2B4 */ f32 unk_2B4;
    /* 0x2B8 */ s32 watched_group;
    /* 0x2BC */ s32 unk_2BC;
    /* 0x2C0 */ s32 cuboid_index;
    /* 0x2C4 */ s32 mount_index;
    /* 0x2C8 */ u8 pad_2C8[0x8];
    /* 0x2D0 */ s32 was_hit;
    /* 0x2D4 */ s32 call_delay;
    /* 0x2D8 */ s32 timer_2D8;
    /* 0x2DC */ s32 mood;
    /* 0x2E0 */ f32 home[4];
    /* 0x2F0 */ f32 platform_position[4];
    /* 0x300 */ f32 platform_rotation[4];
    /* 0x310 */ u8 pad_310[0x4];
    /* 0x314 */ void *platform;
    /* 0x318 */ f32 floor_height;
    /* 0x31C */ u8 pad_31C[0x4];
    /* 0x320 */ s32 needed_cutscene;
    /* 0x324 */ f32 idle_heading;
    /* 0x328 */ u8 pad_328[0x38];
} SiberiusShooterEntityVars;

typedef char SiberiusShooterEntityVarsSizeCheck[(sizeof(SiberiusShooterEntityVars) == 0x360) ? 1 : -1];

#endif /* PVARS_SIBERIUS_SHOOTER_ENTITY_H */

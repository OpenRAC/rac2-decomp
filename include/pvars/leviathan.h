#ifndef PVARS_LEVIATHAN_H
#define PVARS_LEVIATHAN_H

#include "structs/moby_blocks.h"
#include "structs/cam_override.h"

/* Moby.behavior */
enum LeviathanBehavior {
    LEVIATHAN_IS_CALM = 0,
    LEVIATHAN_IS_ALERT = 1,
    LEVIATHAN_FIGHTS = 2,
    LEVIATHAN_IS_DEAD = 3,
    LEVIATHAN_WAS_HIT = 4
};

/* Moby.state */
enum LeviathanState {
    LEVIATHAN_STANDS = 2,
    LEVIATHAN_GESTURES = 3,
    LEVIATHAN_SPITS = 4,
    LEVIATHAN_PAUSES = 5,
    LEVIATHAN_DIVES = 7,
    LEVIATHAN_IS_UNDER_GROUND = 8,
    LEVIATHAN_COMES_OUT = 9,
    LEVIATHAN_LANDS = 10,
    LEVIATHAN_EATS = 11
};

/*
 * Class 3927 (MOBY_CLASS_ARCTIC_LEVIATHAN).
 * Its update: leviathan_update.
 */
typedef struct LeviathanVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ MoveController move;
    /* 0x140 */ HitReaction reaction;
    /* 0x1F0 */ AimTarget aim;
    /* 0x210 */ s32 unk_210;
    /* 0x214 */ f32 unk_214;
    /* 0x218 */ s32 idle_delay;
    /* 0x21C */ u8 pad_21C[0x2];
    /* 0x21E */ s16 hit_timer;
    /* 0x220 */ s32 was_hit;
    /* 0x224 */ u8 pad_224[0x4];
    /* 0x228 */ f32 primary_radius;
    /* 0x22C */ f32 dive_progress;
    /* 0x230 */ f32 dive_scale;
    /* 0x234 */ f32 second_radius;
    /* 0x238 */ f32 pull_speed;
    /* 0x23C */ u8 pad_23C[0x18];
    /* 0x254 */ s32 unk_254;
    /* 0x258 */ u8 pad_258[0x68];
    /* 0x2C0 */ f32 mouth_position[4];
    /* 0x2D0 */ f32 target_z;
    /* 0x2D4 */ f32 rise_velocity;
    /* 0x2D8 */ f32 surface_z;
    /* 0x2DC */ s32 source_index;
    /* 0x2E0 */ f32 aim_point[4];
    /* 0x2F0 */ Moby *child;
    /* 0x2F4 */ s32 unk_2F4;
    /* 0x2F8 */ s32 sees_near;
    /* 0x2FC */ s32 sees_far;
    /* 0x300 */ u8 pad_300[0x4];
    /* 0x304 */ s32 has_collision;
    /* 0x308 */ s32 watched_group;
    /* 0x30C */ s32 linked_moby;
    /* 0x310 */ s32 has_camera;
    /* 0x314 */ CamOverride *camera;
    /* 0x318 */ u8 pad_318[0x8];
} LeviathanVars;

typedef char LeviathanVarsSizeCheck[(sizeof(LeviathanVars) == 0x320) ? 1 : -1];

#endif /* PVARS_LEVIATHAN_H */

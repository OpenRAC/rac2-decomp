#ifndef PVARS_MOBY4070_H
#define PVARS_MOBY4070_H

#include "structs/moby_blocks.h"

/* Moby.state */
enum Moby4070State {
    MOBY4070_FLOATS = 1,
    MOBY4070_SWIMS = 2,
    MOBY4070_CHASES = 4,
    MOBY4070_EATS_HERO = 5,
    MOBY4070_SWIMS_AWAY = 6,
    MOBY4070_STANDS = 7,
    MOBY4070_WALKS = 8,
    MOBY4070_CHASES_ON_LAND = 9,
    MOBY4070_ATTACKS_ON_LAND = 10,
    MOBY4070_ENDS_ATTACK = 11,
    MOBY4070_IS_KNOCKED_BACK = 12,
    MOBY4070_IS_HIT = 13,
    MOBY4070_DIES = 14,
    MOBY4070_IS_HELD = 20,
    MOBY4070_IS_LET_GO = 21
};

/*
 * Class 4070.
 * Its update: UpdateMoby4070.
 */
typedef struct Moby4070Vars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ ColorFade fade;
    /* 0x060 */ Knockback knock;
    /* 0x0C0 */ f32 drift[4];
    /* 0x0D0 */ f32 last_position[4];
    /* 0x0E0 */ f32 goal[4];
    /* 0x0F0 */ f32 target_position[4];
    /* 0x100 */ s32 path_idx_a;
    /* 0x104 */ s32 cuboid_index;
    /* 0x108 */ s32 anchor_idx;
    /* 0x10C */ u8 pad_10C[0x4];
    /* 0x110 */ f32 turn_velocity;
    /* 0x114 */ f32 pitch_velocity;
    /* 0x118 */ void *path;
    /* 0x11C */ void *ceiling;
    /* 0x120 */ f32 height;
    /* 0x124 */ s32 timer;
    /* 0x128 */ f32 hover_z;
    /* 0x12C */ f32 target_heading;
    /* 0x130 */ f32 turn_step;
    /* 0x134 */ s32 path_idx_b;
    /* 0x138 */ void *path_b;
    /* 0x13C */ f32 speed_scale;
    /* 0x140 */ f32 node[4];
    /* 0x150 */ u8 pad_150[0x30];
} Moby4070Vars;

typedef char Moby4070VarsSizeCheck[(sizeof(Moby4070Vars) == 0x180) ? 1 : -1];

#endif /* PVARS_MOBY4070_H */

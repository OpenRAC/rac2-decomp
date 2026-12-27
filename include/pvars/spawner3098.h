#ifndef PVARS_SPAWNER3098_H
#define PVARS_SPAWNER3098_H

#include "structs/moby_blocks.h"

/* Moby.state */
enum Spawner3098State {
    SPAWNER_WAITS = 1,
    SPAWNER_THROWS = 2,
    SPAWNER_IS_HIT = 3,
    SPAWNER_IS_KNOCKED_AWAY = 4
};

/*
 * Class 3098 (MOBY_CLASS_SPAWNER).
 * Its update: spawner_update_l08.
 */
typedef struct Spawner3098Vars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ u8 pad_050[0x7];
    /* 0x057 */ u8 unk_057;
    /* 0x058 */ u8 pad_058[0x8];
    /* 0x060 */ Knockback knock;
    /* 0x0C0 */ f32 target_position[4];
    /* 0x0D0 */ u8 pad_0D0[0x30];
    /* 0x100 */ Moby *target;
    /* 0x104 */ s32 target_kind;
    /* 0x108 */ u8 pad_108[0x18];
    /* 0x120 */ f32 radius;
    /* 0x124 */ s32 anchor;
    /* 0x128 */ s32 path;
    /* 0x12C */ u16 start_delay;
    /* 0x12E */ u16 timer;
    /* 0x130 */ u8 max_alive;
    /* 0x131 */ u8 alive_count;
    /* 0x132 */ u8 opens_first;
    /* 0x133 */ u8 small_scale;
    /* 0x134 */ s32 group_134;
    /* 0x138 */ s32 group_138;
    /* 0x13C */ u8 pad_13C[0x14];
} Spawner3098Vars;

typedef char Spawner3098VarsSizeCheck[(sizeof(Spawner3098Vars) == 0x150) ? 1 : -1];

#endif /* PVARS_SPAWNER3098_H */

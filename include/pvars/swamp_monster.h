#ifndef PVARS_SWAMP_MONSTER_H
#define PVARS_SWAMP_MONSTER_H

#include "structs/moby_blocks.h"
#include "structs/cam_override.h"

struct Moby;

/* Moby.behavior */
enum SwampMonsterBehavior {
    SWAMP_MONSTER_WAITS = 1,
    SWAMP_MONSTER_FIGHTS = 2,
    SWAMP_MONSTER_ATTACKS = 3,
    SWAMP_MONSTER_GRABS = 4,
    SWAMP_MONSTER_RECOVERS = 5,
    SWAMP_MONSTER_IS_HIT = 6,
    SWAMP_MONSTER_DIES = 7,
    SWAMP_MONSTER_IS_DEAD = 8
};

/*
 * Class 2644 (MOBY_CLASS_SWAMP_MONSTER_II).
 * Its update: swamp_monster_update.
 */
typedef struct SwampMonsterVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ u8 pad_050[0x10];
    /* 0x060 */ HitReaction reaction;
    /* 0x110 */ AimTarget aim;
    /* 0x130 */ MoveController move;
    /* 0x220 */ u8 pad_220[0x80];
    /* 0x2A0 */ f32 target[4];
    /* 0x2B0 */ u8 pad_2B0[0x10];
    /* 0x2C0 */ s32 reaction_area;           /* the path that it stays inside while it reacts to a hit */
    /* 0x2C4 */ s32 move_area;               /* and while it moves */
    /* 0x2C8 */ s32 unk_2C8;
    /* 0x2CC */ s32 patrol_index;
    /* 0x2D0 */ u8 pad_2D0[0xA];
    /* 0x2DA */ s16 grab_delay;
    /* 0x2DC */ s16 near_attack_delay;
    /* 0x2DE */ s16 attack_delay;
    /* 0x2E0 */ s8 unk_2E0;
    /* 0x2E1 */ u8 attack_stage;
    /* 0x2E2 */ s8 anim_index;
    /* 0x2E3 */ u8 camera_delay;
    /* 0x2E4 */ CamOverride *camera;
    /* 0x2E8 */ f32 base_z;
    /* 0x2EC */ f32 near_distance;
    /* 0x2F0 */ s32 sight_area;
    /* 0x2F4 */ u8 has_grabbed;
    /* 0x2F5 */ u8 pad_2F5[0x3];
    /* 0x2F8 */ s32 held_link_id;
    /* 0x2FC */ s32 restart_cuboid;
    /* 0x300 */ struct Moby *grab_camera;
    /* 0x304 */ s32 home_cuboid;
    /* 0x308 */ s32 linked_moby_id;
    /* 0x30C */ u8 pad_30C[0x4];
    /* 0x310 */ s32 request_key_310;
    /* 0x314 */ s32 request_key_314;
    /* 0x318 */ s32 request_318;
    /* 0x31C */ s32 request_31C;
} SwampMonsterVars;

typedef char SwampMonsterVarsSizeCheck[(sizeof(SwampMonsterVars) == 0x320) ? 1 : -1];

#endif /* PVARS_SWAMP_MONSTER_H */

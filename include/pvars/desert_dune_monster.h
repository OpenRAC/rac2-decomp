#ifndef PVARS_DESERT_DUNE_MONSTER_H
#define PVARS_DESERT_DUNE_MONSTER_H

#include "structs/moby_blocks.h"

/* Moby.state */
enum DesertDuneMonsterState {
    DUNE_MONSTER_STARTS = 0,
    DUNE_MONSTER_WAITS = 1,
    DUNE_MONSTER_COMES_UP = 2,
    DUNE_MONSTER_GOES_DOWN = 3,
    DUNE_MONSTER_IS_AWAKE = 4, /* behavior says what it does */
    DUNE_MONSTER_IS_HIT = 5,
    DUNE_MONSTER_DIES = 6
};

/*
 * Class 4098 (MOBY_CLASS_DESERT_DUNE_MONSTER).
 * Its update: dune_monster_update.
 */
typedef struct DesertDuneMonsterVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ HitReaction reaction;
    /* 0x100 */ BreakableParts parts;
    /* 0x114 */ u8 pad_114[0xC];
    /* 0x120 */ f32 search_center[4];
    /* 0x130 */ u8 pad_130[0x10];
    /* 0x140 */ f32 goal[4];
    /* 0x150 */ u8 pad_150[0x14];
    /* 0x164 */ s32 mood;
    /* 0x168 */ u8 pad_168[0x8];
    /* 0x170 */ f32 spawn_position[4];
    /* 0x180 */ f32 wander_point[4];
    /* 0x190 */ f32 movement[4];
    /* 0x1A0 */ f32 push[4];
    /* 0x1B0 */ s16 idle_delay;
    /* 0x1B2 */ u8 pad_1B2[0x2];
    /* 0x1B4 */ s16 patrol_delay;
    /* 0x1B6 */ s16 claim_frames;
    /* 0x1B8 */ s16 alert_frames;
    /* 0x1BA */ u16 hit_frames;
    /* 0x1BC */ s16 chase_frames;
    /* 0x1BE */ s16 burrow_frames;
    /* 0x1C0 */ f32 turn_velocity;
    /* 0x1C4 */ f32 height;
    /* 0x1C8 */ f32 target_z;
    /* 0x1CC */ f32 anger;
    /* 0x1D0 */ s32 plane_list_index_1D0;
    /* 0x1D4 */ s32 face_box_index_1D4;
    /* 0x1D8 */ s32 plane_list_index_1D8;
    /* 0x1DC */ s32 face_box_index_1DC;
    /* 0x1E0 */ s32 corner_box_index;
    /* 0x1E4 */ s32 patrol_path;
    /* 0x1E8 */ s32 handle_1E8;
    /* 0x1EC */ s32 handle_1EC;
    /* 0x1F0 */ f32 sweep_direction;
    /* 0x1F4 */ f32 sweep;
    /* 0x1F8 */ void *attack_turn;
    /* 0x1FC */ void *group_size;
    /* 0x200 */ void *group_marker;
    /* 0x204 */ s32 has_claim;
    /* 0x208 */ f32 speed_208;
    /* 0x20C */ u8 index_in_group;
    /* 0x20D */ u8 turn_in_group;
    /* 0x20E */ u8 wake_range;
    /* 0x20F */ u8 wander_radius;
    /* 0x210 */ u8 pad_210[0x8];
    /* 0x218 */ u8 attack_phase;
    /* 0x219 */ u8 attack_count;
    /* 0x21A */ s16 attack_delay;
    /* 0x21C */ f32 speed_21C;
    /* 0x220 */ f32 pitch_velocity;
    /* 0x224 */ s32 dig_sound;
    /* 0x228 */ s32 dig_effect;
    /* 0x22C */ Moby *child;
} DesertDuneMonsterVars;

typedef char DesertDuneMonsterVarsSizeCheck[(sizeof(DesertDuneMonsterVars) == 0x230) ? 1 : -1];

#endif /* PVARS_DESERT_DUNE_MONSTER_H */

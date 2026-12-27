#ifndef PVARS_DAMOSEL_ENEMY2_H
#define PVARS_DAMOSEL_ENEMY2_H

#include "structs/moby_blocks.h"

/* Moby.behavior */
enum DamoselEnemy2Behavior {
    DAMOSEL_WALKER_IS_CALM = 0,
    DAMOSEL_WALKER_FOLLOWS_HERO = 1,
    DAMOSEL_WALKER_FIGHTS = 2,
    DAMOSEL_WALKER_WAS_HIT = 3
};

/* Moby.state */
enum DamoselEnemy2State {
    DAMOSEL_WALKER_STARTS = 1,
    DAMOSEL_WALKER_APPEARS = 2,
    DAMOSEL_WALKER_FALLS = 3,
    DAMOSEL_WALKER_LANDS = 4,
    DAMOSEL_WALKER_STANDS = 5,
    DAMOSEL_WALKER_IS_MOVED_NEAR_HERO = 6,
    DAMOSEL_WALKER_WALKS = 7,
    DAMOSEL_WALKER_SHOOTS = 8,
    DAMOSEL_WALKER_AIMS_BEAM = 9,
    DAMOSEL_WALKER_FIRES_BEAM = 10,
    DAMOSEL_WALKER_ENDS_BEAM = 11,
    DAMOSEL_WALKER_IS_HIT = 12,
    DAMOSEL_WALKER_IS_OFF = 13
};

/*
 * Class 2021.
 * Its update: enemy_update_state_machine.
 */
typedef struct DamoselEnemy2Vars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ MoveController move;
    /* 0x140 */ HitReaction reaction;
    /* 0x1F0 */ AimTarget aim;
    /* 0x210 */ u8 pad_210[0x40];
    /* 0x250 */ s32 unk_250;
    /* 0x254 */ s16 timer_254;
    /* 0x256 */ u8 pad_256[0x2];
    /* 0x258 */ s32 unk_258;
    /* 0x25C */ s32 unk_25C;
    /* 0x260 */ u8 pad_260[0xC];
    /* 0x26C */ s16 has_side;
    /* 0x26E */ s16 timer_26E;
    /* 0x270 */ f32 height;
    /* 0x274 */ u8 pad_274[0x8];
    /* 0x27C */ f32 distance;
    /* 0x280 */ f32 up[4];
    /* 0x290 */ f32 start_position[4];
    /* 0x2A0 */ Moby *target_moby;
    /* 0x2A4 */ s16 was_hit;
    /* 0x2A6 */ s16 timer_2A6;
    /* 0x2A8 */ f32 attack_delay;
    /* 0x2AC */ s32 brake;
    /* 0x2B0 */ s16 allow_mode;
    /* 0x2B2 */ s16 path_direction;
    /* 0x2B4 */ s16 path_end;
    /* 0x2B6 */ s16 initial_index;
    /* 0x2B8 */ u8 pad_2B8[0x6];
    /* 0x2BE */ s16 slot;
    /* 0x2C0 */ f32 saved_node[4];
    /* 0x2D0 */ f32 follow_point[4];
    /* 0x2E0 */ f32 last_position[4];
    /* 0x2F0 */ u8 pad_2F0[0x10];
    /* 0x300 */ f32 goal[4];
    /* 0x310 */ u8 pad_310[0x10];
    /* 0x320 */ Moby *target;
    /* 0x324 */ s16 sees_hero;
    /* 0x326 */ s16 unk_326;
    /* 0x328 */ void *beam;
    /* 0x32C */ void *beam_glow;
    /* 0x330 */ f32 start_pos[4];
    /* 0x340 */ f32 target_pos[4];
    /* 0x350 */ u8 pad_350[0x20];
    /* 0x370 */ Manipulator joint2_part;
    /* 0x3B0 */ f32 spin;
    /* 0x3B4 */ s32 sound;
    /* 0x3B8 */ f32 beam_level;
    /* 0x3BC */ s16 beam_charges;
    /* 0x3BE */ s16 can_flee;
} DamoselEnemy2Vars;

typedef char DamoselEnemy2VarsSizeCheck[(sizeof(DamoselEnemy2Vars) == 0x3C0) ? 1 : -1];

#endif /* PVARS_DAMOSEL_ENEMY2_H */

#ifndef PVARS_ENEMY_HOVERBIKE_H
#define PVARS_ENEMY_HOVERBIKE_H

#include "structs/moby_blocks.h"
#include "structs/path.h"

/*
 * Class 2861 (MOBY_CLASS_ENEMY_HOVERBIKE).
 * Its update: enemy_hoverbike_update.
 */
typedef struct EnemyHoverbikeVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ s32 route_50;
    /* 0x054 */ s32 path;
    /* 0x058 */ s32 branches[5]; /* routes that leave the main path; -1 for none */
    /* 0x06C */ s32 extra_branches[4]; /* only in the races with flag 4 */
    /* 0x07C */ s32 last_route;
    /* 0x080 */ s32 group;
    /* 0x084 */ u8 pad_084[0x8];
    /* 0x08C */ Moby *child;
    /* 0x090 */ f32 radius;
    /* 0x094 */ f32 height;
    /* 0x098 */ f32 bounce_z;
    /* 0x09C */ s32 start_boost;
    /* 0x0A0 */ u8 unk_0A0;
    /* 0x0A1 */ u8 route_choice_frames; /* no new route before it is 0 */
    /* 0x0A2 */ u8 place;
    /* 0x0A3 */ u8 unk_0A3;
    /* 0x0A4 */ u8 ramp_phase;
    /* 0x0A5 */ u8 in_air;
    /* 0x0A6 */ u16 air_frames;
    /* 0x0A8 */ f32 target_distance;
    /* 0x0AC */ s32 unk_0AC;
    /* 0x0B0 */ f32 saved_position[4];
    /* 0x0C0 */ f32 saved_rotation[4];
    /* 0x0D0 */ f32 velocity[4];
    /* 0x0E0 */ f32 gravity[4];
    /* 0x0F0 */ f32 route_target[4];
    /* 0x100 */ f32 knock_direction[4];
    /* 0x110 */ struct LevelPath *route;
    /* 0x114 */ s32 old_index;
    /* 0x118 */ s32 route_node;
    /* 0x11C */ f32 race_distance;
    /* 0x120 */ s32 anim_id;
    /* 0x124 */ s32 anim_frame;
    /* 0x128 */ f32 roll_velocity;
    /* 0x12C */ f32 up_velocity;
    /* 0x130 */ f32 turn_speed;
    /* 0x134 */ f32 cap;
    /* 0x138 */ f32 speed_138;
    /* 0x13C */ f32 effect_speed;
    /* 0x140 */ s16 skid_frames;
    /* 0x142 */ s16 is_boosted;
    /* 0x144 */ s32 ground_hit;
    /* 0x148 */ s32 land_frames;
    /* 0x14C */ f32 land_tilt;
    /* 0x150 */ f32 wobble_phase;
    /* 0x154 */ f32 sink;
    /* 0x158 */ f32 speed_velocity;
    /* 0x15C */ s32 unk_15C;
    /* 0x160 */ s32 mode;
    /* 0x164 */ Moby *target;
    /* 0x168 */ s32 can_boost;
    /* 0x16C */ f32 route_distance;
    /* 0x170 */ f32 route_offset;
    /* 0x174 */ s32 boost_delay;
    /* 0x178 */ s32 knock_frames;
    /* 0x17C */ s16 hit_side;
    /* 0x17E */ s16 was_bumped;
    /* 0x180 */ s32 taunt_delay;
    /* 0x184 */ f32 phases[6];
    /* 0x19C */ u8 pad_19C[0x4];
    /* 0x1A0 */ s32 finish_time;
    /* 0x1A4 */ struct Moby *next_racer; /* the one behind it at the finish */
    /* 0x1A8 */ s32 difficulty;
    /* 0x1AC */ s32 crash_count;
    /* 0x1B0 */ f32 lap_time;
    /* 0x1B4 */ f32 goal_distance;
    /* 0x1B8 */ s32 place_penalty;
    /* 0x1BC */ s32 spin_frames;
    /* 0x1C0 */ s32 route_frames;
    /* 0x1C4 */ u8 pad_1C4[0x10];
    /* 0x1D4 */ f32 steer;
    /* 0x1D8 */ u8 pad_1D8[0xC];
    /* 0x1E4 */ f32 boost;
    /* 0x1E8 */ f32 boost_target;
    /* 0x1EC */ f32 boost_velocity;
    /* 0x1F0 */ s32 boost_mode;
    /* 0x1F4 */ f32 target_roll;
    /* 0x1F8 */ f32 rate_scale;
    /* 0x1FC */ u8 pad_1FC[0x4];
    /* 0x200 */ f32 left_trail[4];
    /* 0x210 */ f32 right_trail[4];
    /* 0x220 */ f32 middle_trail[4];
    /* 0x230 */ u8 pad_230[0x10];
    /* 0x240 */ s32 has_chosen_route;
    /* 0x244 */ s32 near_hero;
    /* 0x248 */ s32 can_crash;
    /* 0x24C */ s32 wall_frames;
    /* 0x250 */ JointTurn child_turn;
    /* 0x2D0 */ f32 extra_speed;
    /* 0x2D4 */ f32 speed_2D4;
    /* 0x2D8 */ u8 pad_2D8[0x8];
} EnemyHoverbikeVars;

typedef char EnemyHoverbikeVarsSizeCheck[(sizeof(EnemyHoverbikeVars) == 0x2E0) ? 1 : -1];

#endif /* PVARS_ENEMY_HOVERBIKE_H */

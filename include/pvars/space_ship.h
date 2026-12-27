#ifndef PVARS_SPACE_SHIP_H
#define PVARS_SPACE_SHIP_H

#include "structs/moby_blocks.h"

struct Moby;

/*
 * Class 3595.
 * Its update: space_ship_update.
 */
typedef struct SpaceShipVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ ColorFade fade;
    /* 0x060 */ HitReaction reaction;
    /* 0x110 */ MoveController move;
    /* 0x200 */ f32 ship_up[4];
    /* 0x210 */ u8 pad_210[0x90];
    /* 0x2A0 */ s32 lanes[32];             /* paths of g_ship_path_table, -1: none */
    /* 0x320 */ s16 hud_time_step;
    /* 0x322 */ s16 health_step;
    /* 0x324 */ s16 hud_time_max;
    /* 0x326 */ s16 start_health;
    /* 0x328 */ s16 ammo_step;
    /* 0x32A */ s16 ammo_max;
    /* 0x32C */ s16 second_ammo_step;
    /* 0x32E */ s16 second_ammo_max;
    /* 0x330 */ f32 quat_x;
    /* 0x334 */ f32 quat_y;
    /* 0x338 */ f32 quat_z;
    /* 0x33C */ f32 quat_w;
    /* 0x340 */ s32 other_id;
    /* 0x344 */ s32 has_new_goal;
    /* 0x348 */ u8 pad_348[0x4];
    /* 0x34C */ s16 was_hit;
    /* 0x34E */ s16 is_on_path;
    /* 0x350 */ s16 lane_state;              /* how it follows a lane, see WalkPathUpdate; 0: it does not */
    /* 0x352 */ s16 lane_step;               /* 1 or -1: the way that it goes along the lane */
    /* 0x354 */ s16 lane;                    /* a slot of lanes */
    /* 0x356 */ s16 lane_point;              /* the point of the lane that it goes to */
    /* 0x358 */ u16 last_lanes[3];           /* a ring of the lanes before this one */
    /* 0x35E */ s16 last_lanes_index;
    /* 0x360 */ f32 waypoint[4];
    /* 0x370 */ u8 pad_370[0x8];
    /* 0x378 */ s16 avoiding;
    /* 0x37A */ u8 pad_37A[0x2];
    /* 0x37C */ s32 delay;
    /* 0x380 */ s16 hit_delay;
    /* 0x382 */ u8 pad_382[0x2];
    /* 0x384 */ s16 attack_delay;
    /* 0x386 */ s16 turn_delay;
    /* 0x388 */ struct Moby *end_effect;
    /* 0x38C */ f32 anim_value;
    /* 0x390 */ f32 avoid_point[4];          /* where it goes to get around something */
    /* 0x3A0 */ f32 approach_distance;
    /* 0x3A4 */ u16 range_side;
    /* 0x3A6 */ s16 reload_attack_mode;
    /* 0x3A8 */ f32 approach_speed;
    /* 0x3AC */ VecQuad *goal;               /* own_goal or the place of the hero */
    /* 0x3B0 */ f32 own_goal[4];
    /* 0x3C0 */ f32 avoid_start[4];
    /* 0x3D0 */ s32 facing_hero;
    /* 0x3D4 */ s32 can_attack;
    /* 0x3D8 */ s32 path_is_clear;
    /* 0x3DC */ f32 flt;
    /* 0x3E0 */ f32 range;
    /* 0x3E4 */ f32 steer_yaw;
    /* 0x3E8 */ f32 steer_speed;
    /* 0x3EC */ s32 last_seq;
    /* 0x3F0 */ f32 last_position[4];
    /* 0x400 */ f32 current_position[4];
    /* 0x410 */ f32 center_distance;
    /* 0x414 */ f32 hero_center_distance;
    /* 0x418 */ s32 is_leaving;
    /* 0x41C */ s16 is_hurt;
    /* 0x41E */ s16 hurt_stage;
    /* 0x420 */ u8 pad_420[0x10];
    /* 0x430 */ s16 ammo_needed;
    /* 0x432 */ u8 pad_432[0x8];
    /* 0x43A */ s16 has_child_hit;
    /* 0x43C */ f32 goal_angle;              /* how far it has to turn to its goal */
    /* 0x440 */ struct Moby *child;
    /* 0x444 */ struct Moby *second_part;
    /* 0x448 */ struct Moby *wreck_part;
    /* 0x44C */ f32 last_child_anim;
    /* 0x450 */ u8 pad_450[0x8];
    /* 0x458 */ s32 brake;
    /* 0x45C */ u8 pad_45C[0x4];
    /* 0x460 */ s16 space_ship_tilt;
    /* 0x462 */ u8 pad_462[0x2];
    /* 0x464 */ s32 has_landed;
    /* 0x468 */ s16 hurt_line_said;
    /* 0x46A */ s16 low_health_line_said;
    /* 0x46C */ u8 pad_46C[0x74];
    /* 0x4E0 */ s32 anim_slots_used;
    /* 0x4E4 */ s32 anim_slot_timer;
    /* 0x4E8 */ s32 anim_slot;
    /* 0x4EC */ s32 needs_levitator;
} SpaceShipVars;

typedef char SpaceShipVarsSizeCheck[(sizeof(SpaceShipVars) == 0x4F0) ? 1 : -1];

#endif /* PVARS_SPACE_SHIP_H */

#ifndef PVARS_PATROL_DRONE_H
#define PVARS_PATROL_DRONE_H

#include "structs/moby_blocks.h"

/*
 * Class 3376.
 * Its update: patrol_drone_update.
 */
typedef struct PatrolDroneVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ MoveController move;
    /* 0x140 */ AimTarget aim;
    /* 0x160 */ HitReaction reaction;
    /* 0x210 */ JointTurn joint0_turn;
    /* 0x290 */ JointTurn joint11_turn;
    /* 0x310 */ s32 squad;
    /* 0x314 */ s32 start_path;
    /* 0x318 */ s32 path;
    /* 0x31C */ u8 pad_31C[0x4];
    /* 0x320 */ u32 point_index;
    /* 0x324 */ s32 save;
    /* 0x328 */ s16 is_new;
    /* 0x32A */ s16 wrap;
    /* 0x32C */ f32 point_fraction;
    /* 0x330 */ f32 last_target[4];
    /* 0x340 */ f32 axis_x[4];
    /* 0x350 */ f32 axis_y[4];
    /* 0x360 */ f32 axis_z[4];
    /* 0x370 */ f32 aim_target[4];
    /* 0x380 */ f32 wobble;
    /* 0x384 */ f32 wobble_time;
    /* 0x388 */ f32 strafe_side;
    /* 0x38C */ f32 path_distance;
    /* 0x390 */ f32 point[4];
    /* 0x3A0 */ f32 velocity_x;
    /* 0x3A4 */ f32 velocity_y;
    /* 0x3A8 */ f32 velocity_z;
    /* 0x3AC */ Moby *target;
    /* 0x3B0 */ f32 goal_distance;
    /* 0x3B4 */ f32 wobble_y;
    /* 0x3B8 */ f32 wobble_z;
    /* 0x3BC */ f32 spring_speed;
    /* 0x3C0 */ f32 pitch_offset;
    /* 0x3C4 */ f32 pitch_speed;
    /* 0x3C8 */ f32 roll_offset;
    /* 0x3CC */ f32 roll_speed;
    /* 0x3D0 */ f32 yaw_goal;
    /* 0x3D4 */ s16 turn_delay;
    /* 0x3D6 */ s16 turn_kind;
    /* 0x3D8 */ f32 yaw_speed;
    /* 0x3DC */ f32 angle_3DC;
    /* 0x3E0 */ f32 angle_3E0;
    /* 0x3E4 */ f32 spring_y;
    /* 0x3E8 */ f32 spring_z;
    /* 0x3EC */ f32 keep;
    /* 0x3F0 */ s32 sound;
    /* 0x3F4 */ f32 color[3];
    /* 0x400 */ f32 spin_x;
    /* 0x404 */ f32 spin_y;
    /* 0x408 */ f32 spin_z;
    /* 0x40C */ u8 pad_40C[0x4];
    /* 0x410 */ s16 timer_410;
    /* 0x412 */ s16 life;
    /* 0x414 */ f32 tumble_x;
    /* 0x418 */ f32 tumble_y;
    /* 0x41C */ f32 tumble_z;
    /* 0x420 */ s16 is_falling;
    /* 0x422 */ s16 unk_422;
    /* 0x424 */ s16 entry_count;
    /* 0x426 */ s16 attack_delay;
    /* 0x428 */ u8 shot_delay;
    /* 0x429 */ u8 gun_side;
    /* 0x42A */ u8 timer_42A;
    /* 0x42B */ u8 has_noticed;
    /* 0x42C */ s32 drone_flags;
    /* 0x430 */ f32 path_side;
    /* 0x434 */ f32 hit_radius;
    /* 0x438 */ u8 pad_438[0x4];
    /* 0x43C */ f32 start_distance;
    /* 0x440 */ u8 is_first_frame;
    /* 0x441 */ u8 is_diving;
    /* 0x442 */ u8 pad_442[0x2];
    /* 0x444 */ s32 wall_path;
    /* 0x448 */ s32 wake_sound;
    /* 0x44C */ s32 target_class;
} PatrolDroneVars;

typedef char PatrolDroneVarsSizeCheck[(sizeof(PatrolDroneVars) == 0x450) ? 1 : -1];

#endif /* PVARS_PATROL_DRONE_H */

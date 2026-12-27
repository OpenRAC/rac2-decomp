#ifndef PVARS_EXTERMIBOT_H
#define PVARS_EXTERMIBOT_H

#include "structs/moby_blocks.h"
#include "structs/wobble_curve.h"

struct Moby;

/* Moby.state */
enum ExtermibotState {
    EXTERMIBOT_WAITS = 3,
    EXTERMIBOT_STANDS = 4,
    EXTERMIBOT_GESTURES = 5,
    EXTERMIBOT_LOOKS_FOR_TARGET = 6,
    EXTERMIBOT_PICKS_ACTION = 7, /* against another moby */
    EXTERMIBOT_PICKS_ACTION_AT_HOME = 8,
    EXTERMIBOT_MOVES = 9,
    EXTERMIBOT_SHOOTS = 10,
    EXTERMIBOT_HITS = 11,
    EXTERMIBOT_HITS_ALT = 12,
    EXTERMIBOT_IS_HIT = 13,
    EXTERMIBOT_LOSES_BODY = 14 /* the head goes on alone */
};

/*
 * Class 3850 (MOBY_CLASS_EXTERMIBOT_LEGS).
 * Its update: extermibot_update_subsystems.
 */
typedef struct ExtermibotVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ HitReaction reaction;
    /* 0x100 */ MoveController move;
    /* 0x1F0 */ AimTarget aim;
    /* 0x210 */ u8 route_nodes[0x400];
    /* 0x610 */ WobbleCurve beams[2]; /* from the two tips of the arm to the same point */
    /* 0x750 */ f32 target_750[4];
    /* 0x760 */ f32 cable_goal[4];
    /* 0x770 */ f32 attached_position[4];
    /* 0x780 */ s32 route_length;
    /* 0x784 */ u8 pad_784[0x8];
    /* 0x78C */ s32 route_node;
    /* 0x790 */ s32 aim_target;
    /* 0x794 */ f32 range;
    /* 0x798 */ s32 area;
    /* 0x79C */ s32 patrol_kind;
    /* 0x7A0 */ f32 turn_speed;
    /* 0x7A4 */ f32 aim_yaw;
    /* 0x7A8 */ s32 timer_7A8;
    /* 0x7AC */ s32 timer_7AC;
    /* 0x7B0 */ u8 pad_7B0[0x4];
    /* 0x7B4 */ s32 condition_list;
    /* 0x7B8 */ struct Moby *nearest;
    /* 0x7BC */ Moby *target_7BC;
    /* 0x7C0 */ Moby *target_7C0;
    /* 0x7C4 */ Moby *child_7C4;
    /* 0x7C8 */ Moby *child_7C8;
    /* 0x7CC */ f32 target_turn_velocity;
    /* 0x7D0 */ s32 cuboid;
    /* 0x7D4 */ s32 route;
    /* 0x7D8 */ s32 route_next;
    /* 0x7DC */ f32 heading;
    /* 0x7E0 */ f32 cable_progress;
    /* 0x7E4 */ void *attached;
    /* 0x7E8 */ f32 barrel_scale;
    /* 0x7EC */ void *body;
    /* 0x7F0 */ s32 voice_slot;
    /* 0x7F4 */ s16 burst_limit;
    /* 0x7F6 */ u16 burst_count;
    /* 0x7F8 */ s16 was_hit;
    /* 0x7FA */ u16 has_fired;
    /* 0x7FC */ s16 cable_state;
    /* 0x7FE */ u8 pad_7FE[0x2];
    /* 0x800 */ f32 min_height;
    /* 0x804 */ s16 cable_frames;
    /* 0x806 */ s16 cable_phase;
    /* 0x808 */ s16 walk_mode;
    /* 0x80A */ s16 timer_80A;
    /* 0x80C */ s16 idle_frames;
    /* 0x80E */ s16 was_attacked;
    /* 0x810 */ JointTurn child_turn;
} ExtermibotVars;

typedef char ExtermibotVarsSizeCheck[(sizeof(ExtermibotVars) == 0x890) ? 1 : -1];

#endif /* PVARS_EXTERMIBOT_H */

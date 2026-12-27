#ifndef PVARS_SPACE_TOURIST_H
#define PVARS_SPACE_TOURIST_H

#include "structs/moby_blocks.h"

/* Moby.state */
enum SpaceTouristState {
    TOURIST_IS_GONE = 1,
    TOURIST_COMES_IN = 2,
    TOURIST_WALKS_ALONG_ROUTE = 3,
    TOURIST_LOOKS_AT_SIGHT = 4,
    TOURIST_RUNS_AWAY = 5,
    TOURIST_LEAVES = 6,
    TOURIST_IS_SCARED = 7,
    TOURIST_EXPLODES = 8
};

/*
 * Class 3000 (MOBY_CLASS_SPACE_TOURIST).
 * Its update: space_tourist_update_l12.
 */
typedef struct SpaceTouristVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ ColorFade fade;
    /* 0x060 */ HitReaction reaction;
    /* 0x110 */ u8 route_nodes[0x400];
    /* 0x510 */ s32 unk_510;
    /* 0x514 */ s32 route_target;
    /* 0x518 */ s32 unk_518;
    /* 0x51C */ u8 pad_51C[0x24];
    /* 0x540 */ s32 current_point;
    /* 0x544 */ s32 group_id;
    /* 0x548 */ s32 goal_index;
    /* 0x54C */ s32 cuboid_index;
    /* 0x550 */ MoveController move;
    /* 0x640 */ JointTurn joint0_turn;
    /* 0x6C0 */ JointTurn joint1_turn;
    /* 0x740 */ f32 goal[4];
    /* 0x750 */ f32 route_position[4];
    /* 0x760 */ f32 start_position[4];
    /* 0x770 */ f32 seat_offset[4];
    /* 0x780 */ f32 look_x;
    /* 0x784 */ f32 look_y;
    /* 0x788 */ f32 look_z;
    /* 0x78C */ u8 pad_78C[0x4];
    /* 0x790 */ s32 route_end;
    /* 0x794 */ s32 path_point;
    /* 0x798 */ s32 last_point;
    /* 0x79C */ s32 route_node;
    /* 0x7A0 */ s32 route_next;
    /* 0x7A4 */ f32 target_node;
    /* 0x7A8 */ s32 stay_frames;
    /* 0x7AC */ f32 speed;
    /* 0x7B0 */ s32 sidestep_frames;
    /* 0x7B4 */ f32 sidestep_angle;
    /* 0x7B8 */ s32 is_scared;
    /* 0x7BC */ s32 idle_frames;
    /* 0x7C0 */ u8 pad_7C0[0xD0];
} SpaceTouristVars;

typedef char SpaceTouristVarsSizeCheck[(sizeof(SpaceTouristVars) == 0x890) ? 1 : -1];

#endif /* PVARS_SPACE_TOURIST_H */

#ifndef PVARS_PATH_FOLLOWER_AI_H
#define PVARS_PATH_FOLLOWER_AI_H

#include "structs/moby_blocks.h"

/*
 * Class 2492.
 * Its update: UpdatePathFollowerAI.
 */
typedef struct PathFollowerAiVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ MoveController move;
    /* 0x140 */ f32 push_velocity[4];
    /* 0x150 */ f32 home[4];
    /* 0x160 */ u8 pad_160[0x14];
    /* 0x174 */ f32 min_distance;
    /* 0x178 */ f32 max_distance;
    /* 0x17C */ u8 pad_17C[0x14];
    /* 0x190 */ JointTurn joint_turn;
    /* 0x210 */ u8 pad_210[0x80];
    /* 0x290 */ u8 route_nodes[0x100];
    /* 0x390 */ s32 goal_node;
    /* 0x394 */ s32 extent;
    /* 0x398 */ s32 cuboid_index;
    /* 0x39C */ s32 group;
    /* 0x3A0 */ f32 side_x;
    /* 0x3A4 */ f32 side_y;
    /* 0x3A8 */ s32 unk_3A8;
    /* 0x3AC */ u8 pad_3AC[0x4];
    /* 0x3B0 */ f32 phase;
    /* 0x3B4 */ s16 refresh_delay;
    /* 0x3B6 */ s16 route_length;
    /* 0x3B8 */ s32 route_node;
    /* 0x3BC */ s32 route_next;
    /* 0x3C0 */ s32 wait_frames;
    /* 0x3C4 */ s32 route_step;
    /* 0x3C8 */ u8 pad_3C8[0x8];
} PathFollowerAiVars;

typedef char PathFollowerAiVarsSizeCheck[(sizeof(PathFollowerAiVars) == 0x3D0) ? 1 : -1];

#endif /* PVARS_PATH_FOLLOWER_AI_H */

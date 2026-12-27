#ifndef PVARS_SMASHER_ROBOT_H
#define PVARS_SMASHER_ROBOT_H

#include "structs/moby_blocks.h"

struct Moby;

/* Moby.state */
enum SmasherRobotState {
    SMASHER_STANDS = 3,
    SMASHER_PAUSES = 5,
    SMASHER_IS_PUSHED = 6,
    SMASHER_CHASES = 7,
    SMASHER_HITS = 8,
    SMASHER_CELEBRATES = 9,
    SMASHER_IS_HIT = 10,
    SMASHER_IS_THROWN_OUT = 11 /* of the arena */
};

/*
 * Class 3535.
 * Its update: smasher_robot_update.
 */
typedef struct SmasherRobotVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ HitReaction reaction;
    /* 0x100 */ MoveController move;
    /* 0x1F0 */ BreakableParts breakable;
    /* 0x204 */ u8 pad_204[0xC];
    /* 0x210 */ AimTarget aim;
    /* 0x230 */ f32 last_target[4];
    /* 0x240 */ u8 pad_240[0x20];
    /* 0x260 */ f32 up[4];
    /* 0x270 */ f32 trail_points[4][4];
    /* 0x2B0 */ u8 pad_2B0[0xC0];
    /* 0x370 */ f32 trail_rotations[4][4]; /* a matrix from the row of each point on, so they overlap */
    /* 0x3B0 */ u8 pad_3B0[0xC0];
    /* 0x470 */ f32 goal[4];
    /* 0x480 */ f32 turn_center[4];
    /* 0x490 */ struct Moby *target_moby;
    /* 0x494 */ f32 speed;
    /* 0x498 */ u8 pad_498[0x4];
    /* 0x49C */ f32 parts_angle;
    /* 0x4A0 */ struct Moby *parts[3];      /* mobys that turn on its joints, 0: none */
    /* 0x4AC */ f32 turn_degrees;           /* that the parts turn in a frame */
    /* 0x4B0 */ s32 trail_count;            /* points of the trail that are in use, at most 4 */
    /* 0x4B4 */ s32 trail_index;            /* the newest one */
    /* 0x4B8 */ f32 unk_4B8;
    /* 0x4BC */ s32 group_glow_time;
    /* 0x4C0 */ s32 group;
    /* 0x4C4 */ s32 aim_target;
    /* 0x4C8 */ s16 hits_left;
    /* 0x4CA */ s16 has_attack_turn; /* the arena lets it attack now */
    /* 0x4CC */ s16 last_state;
    /* 0x4CE */ s16 sub_state;
    /* 0x4D0 */ s16 wait_frames;
    /* 0x4D2 */ s16 can_turn;
    /* 0x4D4 */ u8 pad_4D4[0xC];
    /* 0x4E0 */ JointTurn joint7_turn;
} SmasherRobotVars;

typedef char SmasherRobotVarsSizeCheck[(sizeof(SmasherRobotVars) == 0x560) ? 1 : -1];

#endif /* PVARS_SMASHER_ROBOT_H */

#ifndef PVARS_DAMOSEL_ROBOT_H
#define PVARS_DAMOSEL_ROBOT_H

#include "structs/moby_blocks.h"

/* Moby.state */
enum DamoselRobotState {
    DAMOSEL_ROBOT_STANDS = 1,
    DAMOSEL_ROBOT_STANDS_ALERT = 2,
    DAMOSEL_ROBOT_GESTURES = 3,
    DAMOSEL_ROBOT_LOOKS_AROUND = 4,
    DAMOSEL_ROBOT_FOLLOWS_PATH = 5,
    DAMOSEL_ROBOT_WAITS_FOR_AREA = 6,
    DAMOSEL_ROBOT_WALKS_TO_ENTITY = 7,
    DAMOSEL_ROBOT_WALKS_TO_GOAL = 8,
    DAMOSEL_ROBOT_IS_HIT = 9
};

/*
 * The small robots of Damosel, that walk about, hunt other mobys and attack in turns.
 * Their updates: flying_enemy_update_state_l18, flying_enemy_update_state_l19.
 */
typedef struct DamoselRobotVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ ColorFade fade;
    /* 0x060 */ HitReaction reaction;
    /* 0x110 */ MoveController move;
    /* 0x200 */ u8 route_nodes[0x400];
    /* 0x600 */ JointTurn second_turn;
    /* 0x680 */ JointTurn first_turn;
    /* 0x700 */ f32 goal[4]; /* where it walks to */
    /* 0x710 */ u8 pad_710[0x4];
    /* 0x714 */ s32 patrol_path; /* -1: none */
    /* 0x718 */ s32 area_path;
    /* 0x71C */ s32 route_path; /* -1: none */
    /* 0x720 */ f32 turn_speed;
    /* 0x724 */ u8 pad_724[0x8];
    /* 0x72C */ f32 attack_range;
    /* 0x730 */ s32 route_node_count;
    /* 0x734 */ u8 pad_734[0x10];
    /* 0x744 */ s32 home_point; /* it goes there when it has nothing to hunt, -1: none */
    /* 0x748 */ u8 pad_748[0x4];
    /* 0x74C */ s32 prey_group;
    /* 0x750 */ Moby *prey; /* the nearest of that group */
    /* 0x754 */ s32 guard_path; /* it attacks the hero only inside this path, -1: everywhere */
    /* 0x758 */ u8 pad_758[0x8];
    /* 0x760 */ s16 patrol_point;
    /* 0x762 */ u8 pad_762[0x2];
    /* 0x764 */ s16 start_mode; /* 1: it lies still; 2: it walks */
    /* 0x766 */ u8 pad_766[0x2];
    /* 0x768 */ s16 is_hostile; /* to the hero; if not it hunts its prey */
    /* 0x76A */ s16 has_goal;
    /* 0x76C */ s16 patrols_backwards;
    /* 0x76E */ s16 respawns; /* how often it came back; after 5 it is gone */
} DamoselRobotVars;

typedef char DamoselRobotVarsSizeCheck[(sizeof(DamoselRobotVars) == 0x770) ? 1 : -1];

#endif /* PVARS_DAMOSEL_ROBOT_H */

#ifndef PVARS_RETURNING_WAYPOINT_MOVER_H
#define PVARS_RETURNING_WAYPOINT_MOVER_H

#include "structs/moby_blocks.h"

/*
 * Class 3716.
 * Its update: UpdateReturningWaypointMover.
 */
typedef struct ReturningWaypointMoverVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ MobyRide ride;
    /* 0x60 */ s32 goal_cuboid;
    /* 0x64 */ f32 speed;
    /* 0x68 */ u8 pad_68[0x4];
    /* 0x6C */ s32 sound;
    /* 0x70 */ f32 wobble_turn;
    /* 0x74 */ f32 wobble_phase;
    /* 0x78 */ f32 bob_phase;
    /* 0x7C */ f32 bob_offset;
    /* 0x80 */ f32 home[4];
} ReturningWaypointMoverVars;

typedef char ReturningWaypointMoverVarsSizeCheck[(sizeof(ReturningWaypointMoverVars) == 0x90) ? 1 : -1];

#endif /* PVARS_RETURNING_WAYPOINT_MOVER_H */

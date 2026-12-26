#ifndef PVARS_RETURNING_WAYPOINT_MOVER_H
#define PVARS_RETURNING_WAYPOINT_MOVER_H

#include "structs/moby_blocks.h"

/*
 * Class 3716.
 * Its update: UpdateReturningWaypointMover.
 */
typedef struct ReturningWaypointMoverVars {
    /* 0x00 */ MobyBlocks blocks;
    /* 0x20 */ u8 pad_20[0x40];
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ u8 pad_68[0x4];
    /* 0x6C */ s32 sound;
    /* 0x70 */ u8 pad_70[0x10];
    /* 0x80 */ f32 unk_80[4];
} ReturningWaypointMoverVars;

typedef char ReturningWaypointMoverVarsSizeCheck[(sizeof(ReturningWaypointMoverVars) == 0x90) ? 1 : -1];

#endif /* PVARS_RETURNING_WAYPOINT_MOVER_H */

#ifndef PVARS_MOVE_TO_POSE_H
#define PVARS_MOVE_TO_POSE_H

#include "common.h"

/*
 * Class 3721.
 * Its update: move_to_pose_update.
 */
typedef struct MoveToPoseVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 track[4]; /* 0x20 */
    /* 0x30 */ u8 pad_30[0x2C];
    /* 0x5C */ s32 flags; /* 0x5C */
    /* 0x60 */ f32 start_position[4]; /* 0x60 */
    /* 0x70 */ f32 start_rotation[4]; /* 0x70 */
    /* 0x80 */ s32 index; /* 0x80 */
    /* 0x84 */ f32 duration; /* 0x84 */
    /* 0x88 */ f32 t; /* 0x88 */
    /* 0x8C */ s32 link; /* 0x8C */
    /* 0x90 */ s32 sound; /* 0x90 */
} MoveToPoseVars;

#endif /* PVARS_MOVE_TO_POSE_H */

#ifndef PVARS_PATH_GROUP_MEMBER_H
#define PVARS_PATH_GROUP_MEMBER_H

#include "common.h"

struct Moby;

/*
 * One of a row of objects on a path that keep a distance.
 * Its function: UpdatePathMobySpacing.
 */
typedef struct PathGroupMemberVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 path_position;
    /* 0x14 */ u8 pad_14[0x8];
    /* 0x1C */ f32 margin;
    /* 0x20 */ u8 pad_20[0x14];
    /* 0x34 */ u8 *neighbour;
    /* 0x38 */ f32 speed;
} PathGroupMemberVars;

#endif /* PVARS_PATH_GROUP_MEMBER_H */

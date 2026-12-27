#ifndef PVARS_GROUP_LAUNCHER_H
#define PVARS_GROUP_LAUNCHER_H

#include "common.h"

/*
 * Class 3846.
 * Its update: UpdateGroupLauncher.
 */
typedef struct GroupLauncherVars {
    /* 0x00 */ f32 angles[4];
    /* 0x10 */ s32 first_id;
    /* 0x14 */ s32 second_id;
    /* 0x18 */ s32 group;
    /* 0x1C */ f32 rest_height;
    /* 0x20 */ f32 vertical_speed;
    /* 0x24 */ f32 period;
    /* 0x28 */ f32 amplitude;
    /* 0x2C */ s32 spawn_count;
} GroupLauncherVars;

#endif /* PVARS_GROUP_LAUNCHER_H */

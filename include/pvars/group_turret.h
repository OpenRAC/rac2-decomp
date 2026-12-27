#ifndef PVARS_GROUP_TURRET_H
#define PVARS_GROUP_TURRET_H

#include "common.h"

struct Moby;

/*
 * A turret that is made from a group.
 * Its function: turret_spawn_from_group.
 */
typedef struct GroupTurretVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 health;
    /* 0x24 */ s16 max_health;
    /* 0x26 */ u8 pad_26[0x14A];
    /* 0x170 */ f32 direction[4];
    /* 0x180 */ f32 position[4];
    /* 0x190 */ f32 target[4];
    /* 0x1A0 */ f32 angle;
} GroupTurretVars;

#endif /* PVARS_GROUP_TURRET_H */

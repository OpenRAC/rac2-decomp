#ifndef PVARS_LAUNCHED_PROJECTILE_H
#define PVARS_LAUNCHED_PROJECTILE_H

#include "structs/moby_blocks.h"

#include "common.h"

/*
 * Classes 2718, 2719.
 * Its update: launched_projectile_update.
 */
typedef struct LaunchedProjectileVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ MobyRide ride;
    /* 0x60 */ f32 last_position[4];
    /* 0x70 */ struct Moby *launcher;
    /* 0x74 */ s32 path;
    /* 0x78 */ s32 segment;
    /* 0x7C */ u16 flags;
    /* 0x7E */ s16 sound;
} LaunchedProjectileVars;

#endif /* PVARS_LAUNCHED_PROJECTILE_H */

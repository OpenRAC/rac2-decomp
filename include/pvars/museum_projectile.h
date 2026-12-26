#ifndef PVARS_MUSEUM_PROJECTILE_H
#define PVARS_MUSEUM_PROJECTILE_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 4564.
 * Its update: museum_projectile_tester_update.
 */
typedef struct MuseumProjectileVars {
    /* 0x00 */ s32 is_menu_open;
    /* 0x04 */ s32 cuboid_index_04;
    /* 0x08 */ s32 cuboid_index_08;
    /* 0x0C */ struct Moby *child;
    /* 0x10 */ s32 red;
    /* 0x14 */ s32 green;
    /* 0x18 */ s32 blue;
    /* 0x1C */ s32 alpha;
} MuseumProjectileVars;

typedef char MuseumProjectileVarsSizeCheck[(sizeof(MuseumProjectileVars) == 0x20) ? 1 : -1];

#endif /* PVARS_MUSEUM_PROJECTILE_H */

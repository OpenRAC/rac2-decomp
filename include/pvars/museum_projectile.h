#ifndef PVARS_MUSEUM_PROJECTILE_H
#define PVARS_MUSEUM_PROJECTILE_H

#include "common.h"

struct Moby;

/*
 * Class 4564.
 * Its update: museum_projectile_tester_update.
 */
typedef struct MuseumProjectileVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 cuboid_index_04;
    /* 0x08 */ s32 cuboid_index_08;
    /* 0x0C */ struct Moby *child;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
} MuseumProjectileVars;

typedef char MuseumProjectileVarsSizeCheck[(sizeof(MuseumProjectileVars) == 0x20) ? 1 : -1];

#endif /* PVARS_MUSEUM_PROJECTILE_H */

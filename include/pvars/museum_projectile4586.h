#ifndef PVARS_MUSEUM_PROJECTILE4586_H
#define PVARS_MUSEUM_PROJECTILE4586_H

#include "common.h"

struct Moby;

/*
 * Class 4586.
 * Its update: UpdateMuseumProjectile.
 */
typedef struct MuseumProjectile4586Vars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ struct Moby *owner;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 pad_18[0x8];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s32 unk_24;
} MuseumProjectile4586Vars;

#endif /* PVARS_MUSEUM_PROJECTILE4586_H */

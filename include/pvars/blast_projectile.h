#ifndef PVARS_BLAST_PROJECTILE_H
#define PVARS_BLAST_PROJECTILE_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 3749.
 * Its update: UpdateBlastProjectile.
 */
typedef struct BlastProjectileVars {
    /* 0x00 */ f32 velocity[4];
    /* 0x10 */ struct Moby *owner;
    /* 0x14 */ f32 speed;
    /* 0x18 */ u8 pad_18[0x8];
    /* 0x20 */ f32 size;
    /* 0x24 */ s32 frames;
} BlastProjectileVars;

#endif /* PVARS_BLAST_PROJECTILE_H */

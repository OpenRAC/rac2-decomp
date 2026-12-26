#ifndef PVARS_BOUNCING_BLAST_PROJECTILE_H
#define PVARS_BOUNCING_BLAST_PROJECTILE_H

#include "common.h"

/*
 * Class 3790.
 * Its update: UpdateBouncingBlastProjectile.
 */
typedef struct BouncingBlastProjectileVars {
    /* 0x00 */ f32 unk_00[4];
    /* 0x10 */ f32 quaternion[4];
    /* 0x20 */ s16 unk_20;
    /* 0x22 */ s16 unk_22;
    /* 0x24 */ s32 range;
    /* 0x28 */ s32 unk_28;
} BouncingBlastProjectileVars;

#endif /* PVARS_BOUNCING_BLAST_PROJECTILE_H */

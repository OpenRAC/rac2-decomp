#ifndef PVARS_SPINNING_BLAST_PROJECTILE_H
#define PVARS_SPINNING_BLAST_PROJECTILE_H

#include "common.h"

/*
 * Class 4794.
 * Its update: UpdateSpinningBlastProjectile.
 */
typedef struct SpinningBlastProjectileVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ void *unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 pad_18[0xC];
    /* 0x24 */ s32 unk_24;
} SpinningBlastProjectileVars;

#endif /* PVARS_SPINNING_BLAST_PROJECTILE_H */

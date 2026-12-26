#ifndef PVARS_CURVED_PROJECTILE_H
#define PVARS_CURVED_PROJECTILE_H

#include "common.h"

/*
 * Class 4379.
 * Its update: snivelak_curved_projectile_update.
 */
typedef struct CurvedProjectileVars {
    /* 0x00 */ u8 pad_00[0x44];
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 unk_48;
} CurvedProjectileVars;

#endif /* PVARS_CURVED_PROJECTILE_H */

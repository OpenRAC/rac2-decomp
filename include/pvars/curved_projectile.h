#ifndef PVARS_CURVED_PROJECTILE_H
#define PVARS_CURVED_PROJECTILE_H

#include "common.h"

/*
 * Class 4379.
 * Its update: snivelak_curved_projectile_update.
 */
typedef struct CurvedProjectileVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 next_point[4];
    /* 0x20 */ u8 pad_20[0x20];
    /* 0x40 */ f32 weight;
    /* 0x44 */ f32 progress;
    /* 0x48 */ f32 target_progress;
} CurvedProjectileVars;

#endif /* PVARS_CURVED_PROJECTILE_H */

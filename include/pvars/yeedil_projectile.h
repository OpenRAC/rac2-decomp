#ifndef PVARS_YEEDIL_PROJECTILE_H
#define PVARS_YEEDIL_PROJECTILE_H

#include "common.h"

/*
 * Class 4846.
 * Its update: yeedil_projectile_update.
 */
typedef struct YeedilProjectileVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 velocity_z;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 gravity;
    /* 0x14 */ f32 spin;
    /* 0x18 */ s32 lifetime;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ s32 timer;
} YeedilProjectileVars;

#endif /* PVARS_YEEDIL_PROJECTILE_H */

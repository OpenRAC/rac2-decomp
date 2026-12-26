#ifndef PVARS_FELTZIN_PROJECTILE_H
#define PVARS_FELTZIN_PROJECTILE_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 4090.
 * Its update: UpdateFeltzinProjectile.
 */
typedef struct FeltzinProjectileVars {
    /* 0x00 */ s32 life;
    /* 0x04 */ struct Moby *owner;
    /* 0x08 */ f32 angle;
    /* 0x0C */ f32 scale;
    /* 0x10 */ f32 velocity[4];
    /* 0x20 */ s32 color_20;
    /* 0x24 */ u32 color_24;
    /* 0x28 */ u8 pad_28[0x8];
    /* 0x30 */ s32 kind;
    /* 0x34 */ s32 frames;
    /* 0x38 */ s32 owner_kind;
    /* 0x3C */ f32 speed;
    /* 0x40 */ f32 acceleration;
} FeltzinProjectileVars;

#endif /* PVARS_FELTZIN_PROJECTILE_H */

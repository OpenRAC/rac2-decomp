#ifndef PVARS_HOMING_PROJECTILE_H
#define PVARS_HOMING_PROJECTILE_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct HomingProjectileVars {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ void *unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 pad_18[0x8];
    /* 0x20 */ void *unk_20;
    /* 0x24 */ s32 unk_24;
} HomingProjectileVars;

#endif /* PVARS_HOMING_PROJECTILE_H */

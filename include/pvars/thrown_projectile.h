#ifndef PVARS_THROWN_PROJECTILE_H
#define PVARS_THROWN_PROJECTILE_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct ThrownProjectileVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ void *unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ u8 pad_30[0x4];
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
} ThrownProjectileVars;

#endif /* PVARS_THROWN_PROJECTILE_H */

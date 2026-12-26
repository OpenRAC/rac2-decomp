#ifndef PVARS_PROJECTILE4482_H
#define PVARS_PROJECTILE4482_H

#include "common.h"

struct Moby;

/*
 * Class 4482.
 * Its update: UpdateProjectile.
 */
typedef struct Projectile4482Vars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ struct Moby *target;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
} Projectile4482Vars;

#endif /* PVARS_PROJECTILE4482_H */

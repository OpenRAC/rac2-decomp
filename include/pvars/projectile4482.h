#ifndef PVARS_PROJECTILE4482_H
#define PVARS_PROJECTILE4482_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 4482.
 * Its update: UpdateProjectile.
 */
typedef struct Projectile4482Vars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad_08[0x8];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 frames_left;
    /* 0x1C */ f32 step;
    /* 0x20 */ struct Moby *target;
    /* 0x24 */ s32 is_large;
    /* 0x28 */ s32 spawn_delay;
    /* 0x2C */ s32 has_trail;
} Projectile4482Vars;

#endif /* PVARS_PROJECTILE4482_H */

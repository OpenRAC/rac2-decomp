#ifndef PVARS_LOCK_ON_WEAPON_H
#define PVARS_LOCK_ON_WEAPON_H

#include "common.h"

struct Moby;

/*
 * Its update: UpdateLockOnWeapon.
 */
typedef struct LockOnWeaponVars {
    /* 0x00 */ f32 cooldown;
    /* 0x04 */ u8 pad_04[0xC];
    /* 0x10 */ struct Moby *target;
    /* 0x14 */ u8 pad_14[0x8];
    /* 0x1C */ s16 light_slot;
    /* 0x1E */ s16 flash_timer;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 sound;
} LockOnWeaponVars;

#endif /* PVARS_LOCK_ON_WEAPON_H */

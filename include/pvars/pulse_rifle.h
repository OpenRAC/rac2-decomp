#ifndef PVARS_PULSE_RIFLE_H
#define PVARS_PULSE_RIFLE_H

#include "common.h"

struct Moby;

/*
 * Class 1483 (MOBY_CLASS_PULSE_RIFLE).
 * Its update: UpdateScopedWeapon.
 */
typedef struct PulseRifleVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 muzzle_light;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 handle;
    /* 0x1C */ u8 pad_1C[0x14];
    /* 0x30 */ struct Moby *target;
} PulseRifleVars;

#endif /* PVARS_PULSE_RIFLE_H */

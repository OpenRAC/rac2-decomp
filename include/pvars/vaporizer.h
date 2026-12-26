#ifndef PVARS_VAPORIZER_H
#define PVARS_VAPORIZER_H

#include "common.h"

struct Moby;

/*
 * Class 3076 (MOBY_CLASS_VAPORIZER).
 * Its update: vaporizer_update.
 */
typedef struct VaporizerVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 muzzle_light;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 weapon_slot;
    /* 0x1C */ u8 pad_1C[0x10];
    /* 0x2C */ struct Moby *target;
} VaporizerVars;

#endif /* PVARS_VAPORIZER_H */

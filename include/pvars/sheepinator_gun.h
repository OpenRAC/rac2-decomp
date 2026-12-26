#ifndef PVARS_SHEEPINATOR_GUN_H
#define PVARS_SHEEPINATOR_GUN_H

#include "common.h"

struct Moby;

/*
 * Class 2653 (MOBY_CLASS_SHEEPINATOR).
 * Its update: sheepinator_update.
 */
typedef struct SheepinatorGunVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ struct Moby *owner;
    /* 0x14 */ u8 pad_14[0x34];
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
} SheepinatorGunVars;

#endif /* PVARS_SHEEPINATOR_GUN_H */

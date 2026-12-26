#ifndef PVARS_SHEEPINATOR_H
#define PVARS_SHEEPINATOR_H

#include "common.h"

struct Moby;

/*
 * Class 3757 (MOBY_CLASS_BLACK_SHEEPINATOR).
 * Its update: MorphorayUpdate.
 */
typedef struct SheepinatorVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ struct Moby *owner;
    /* 0x14 */ u8 pad_14[0x34];
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
} SheepinatorVars;

#endif /* PVARS_SHEEPINATOR_H */

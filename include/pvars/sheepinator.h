#ifndef PVARS_SHEEPINATOR_H
#define PVARS_SHEEPINATOR_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 3757 (MOBY_CLASS_BLACK_SHEEPINATOR).
 * Its update: MorphorayUpdate.
 */
typedef struct SheepinatorVars {
    /* 0x00 */ f32 pos[4];
    /* 0x10 */ struct Moby *owner;
    /* 0x14 */ f32 total;
    /* 0x18 */ f32 left;
    /* 0x1C */ s16 unk_1C;
    /* 0x1E */ s16 seen;
    /* 0x20 */ u8 pad_20[0x24];
    /* 0x44 */ s32 delay;
    /* 0x48 */ f32 aim_x;
    /* 0x4C */ f32 aim_y;
} SheepinatorVars;

#endif /* PVARS_SHEEPINATOR_H */

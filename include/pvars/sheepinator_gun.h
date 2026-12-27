#ifndef PVARS_SHEEPINATOR_GUN_H
#define PVARS_SHEEPINATOR_GUN_H

#include "structs/vector.h"
#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 2653 (MOBY_CLASS_SHEEPINATOR) and class 3757 (MOBY_CLASS_BLACK_SHEEPINATOR).
 * Their updates: sheepinator_update, MorphorayUpdate.
 */
typedef struct SheepinatorGunVars {
    /* 0x00 */ Vec4 position;
    /* 0x10 */ struct Moby *target; /* the moby that turns into a sheep */
    /* 0x14 */ f32 health; /* of the target, when full */
    /* 0x18 */ f32 remaining; /* what the beam has left of it; at 0 it is a sheep */
    /* 0x1C */ s16 timer; /* frames, at most 15 */
    /* 0x1E */ s16 active;
    /* 0x20 */ u8 pad_20[0x24];
    /* 0x44 */ s32 cooldown; /* frames until it can take another target */
    /* 0x48 */ f32 aim_x;
    /* 0x4C */ f32 aim_y;
    /* 0x50 */ u8 beam[16];
} SheepinatorGunVars;

#endif /* PVARS_SHEEPINATOR_GUN_H */

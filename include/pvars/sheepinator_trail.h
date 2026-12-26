#ifndef PVARS_SHEEPINATOR_TRAIL_H
#define PVARS_SHEEPINATOR_TRAIL_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 804.
 * Its update: sheepinator_trail_update.
 */
typedef struct SheepinatorTrailVars {
    /* 0x00 */ struct Moby *owner;
    /* 0x04 */ f32 distance;
    /* 0x08 */ s32 timer;
    /* 0x0C */ f32 start_scale;
} SheepinatorTrailVars;

#endif /* PVARS_SHEEPINATOR_TRAIL_H */

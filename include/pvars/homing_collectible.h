#ifndef PVARS_HOMING_COLLECTIBLE_H
#define PVARS_HOMING_COLLECTIBLE_H

#include "common.h"

struct Moby;

/*
 * Class 4710.
 * Its update: UpdateHomingCollectible.
 */
typedef struct HomingCollectibleVars {
    /* 0x00 */ f32 anim_speed;
    /* 0x04 */ struct Moby *linked;
} HomingCollectibleVars;

#endif /* PVARS_HOMING_COLLECTIBLE_H */

#ifndef STRUCTS_LEVELS_ARMED_ENEMY_UPDATE_COMBAT_H
#define STRUCTS_LEVELS_ARMED_ENEMY_UPDATE_COMBAT_H

#include "common.h"
#include "structs/vector.h"

/* The animation flag byte belongs to the incoming actor. All six measured
 * reads use this one field view, including the two snapshots taken before the
 * distance comparison even on its abandon path. This is a partial view, never
 * an owning allocation. */
typedef struct {
    unsigned char reserved[0x60];
    volatile unsigned char animation_flags;
} ActorAnimationFlags;

typedef struct {
    char pad[0x10];
    Vec4f position;
} ActorPosition;

#endif

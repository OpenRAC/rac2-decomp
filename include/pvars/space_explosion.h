#ifndef PVARS_SPACE_EXPLOSION_H
#define PVARS_SPACE_EXPLOSION_H

#include "common.h"

/*
 * Class 2438.
 * Its update: space_explosion_draw_slot.
 */
typedef struct SpaceExplosionVars {
    /* 0x00 */ s32 slot;
    /* 0x04 */ f32 detail_step;
    /* 0x08 */ s32 is_done;
} SpaceExplosionVars;

#endif /* PVARS_SPACE_EXPLOSION_H */

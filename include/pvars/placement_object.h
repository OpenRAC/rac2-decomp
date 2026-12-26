#ifndef PVARS_PLACEMENT_OBJECT_H
#define PVARS_PLACEMENT_OBJECT_H

#include "common.h"

/*
 * Class 3706 (MOBY_CLASS_TANKBOT_GLOVE).
 * Its update: placement_object_update.
 */
typedef struct PlacementObjectVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 hero_distance;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 normal[4];
    /* 0x20 */ s32 timer;
    /* 0x24 */ s32 has_hit;
    /* 0x28 */ s32 is_valid;
    /* 0x2C */ s32 is_shown;
} PlacementObjectVars;

#endif /* PVARS_PLACEMENT_OBJECT_H */

#ifndef PVARS_SPIDERBOT_GLOVE_H
#define PVARS_SPIDERBOT_GLOVE_H

#include "common.h"

/*
 * Class 2311 (MOBY_CLASS_SPIDERBOT_GLOVE).
 * Its update: spiderbot_glove_pickup_update, spiderbot_glove_update.
 */
typedef struct SpiderbotGloveVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 hero_distance;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 normal[4];
    /* 0x20 */ s32 timer;
    /* 0x24 */ s32 has_hit;
    /* 0x28 */ s32 is_valid;
    /* 0x2C */ s32 is_shown;
} SpiderbotGloveVars;

#endif /* PVARS_SPIDERBOT_GLOVE_H */

#ifndef STRUCTS_LEVELS_PART_UPDATE_GROW_FADE_GLOW_H
#define STRUCTS_LEVELS_PART_UPDATE_GROW_FADE_GLOW_H

#include "common.h"
#include "structs/moby.h"

typedef struct {
    f32 velocity[4];
    Moby *target;
    s32 savedModeBits;
    f32 scale;
    f32 scaleStep;
    f32 speed;
    s32 point;
    f32 extent;
    f32 curExtent;
    s32 color;
} Grow;

#endif

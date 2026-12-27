#ifndef STRUCTS_RENDER_DRAW_ANIMATED_EFFECT_QUADS_H
#define STRUCTS_RENDER_DRAW_ANIMATED_EFFECT_QUADS_H

#include "common.h"
#include "structs/vector.h"

typedef struct {
    Vec4 point[4];
    unsigned int color[4];
    float uv[4][2];
    u64 reserved, texture, setup, state;
} EffectPacket;

#endif

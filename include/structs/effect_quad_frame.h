#ifndef STRUCTS_EFFECT_QUAD_FRAME_H
#define STRUCTS_EFFECT_QUAD_FRAME_H

#include "common.h"
#include "structs/vector.h"
#include "structs/world_quad.h"

/* Work space of the effects that draw one quad in the level. */

/* The flat quad the effect submits: four positions, four colours, four uv
   pairs and the four GS words (primitive, texture, mode, registers). */
typedef struct {
    VecQuad saved;
    WorldQuad quad;
    float a[4];
    float b[4];
    float c[4];
    VecQuad corner;
} EffectQuadFrame;

#endif

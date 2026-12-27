#ifndef STRUCTS_GFX_BEAM_FRAME_H
#define STRUCTS_GFX_BEAM_FRAME_H

#include "common.h"
#include "structs/vector.h"
#include "structs/world_quad.h"

/* Work space of the functions that draw a beam as one quad between two points. */

typedef struct {
    WorldQuad packet;
    float beam_dir[4];
    float side[4];
    float normal[4];
    VecQuad origin;
    VecQuad width_offset;
} GfxBeamFrame;

#endif

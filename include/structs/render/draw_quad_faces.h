#ifndef STRUCTS_RENDER_DRAW_QUAD_FACES_H
#define STRUCTS_RENDER_DRAW_QUAD_FACES_H

#include "common.h"
#include "structs/vector.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DrawQuadFacesVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ f32 unk_14;
} DrawQuadFacesVars;

typedef struct {
    short vertex, uv;
} FaceCorner;

typedef struct {
    FaceCorner corner[4];
} QuadFace;

typedef struct {
    Vec4 vertex[4];
    unsigned int color[4];
    TexCoord uv[4];
    long long tag[4];
    Vec4 matrix[4];
} RenderPacket;

#endif

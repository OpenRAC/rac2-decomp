#ifndef STRUCTS_WORLD_QUAD_H
#define STRUCTS_WORLD_QUAD_H

#include "common.h"
#include "structs/gs_packet.h"

/* A textured quad for draw_world_quad: its corners, then the GS registers it is drawn with. */
typedef struct {
    /* 0x00 */ f32 corners[4][4];
    /* 0x40 */ u32 colors[4]; /* RGBA, alpha in the top byte */
    /* 0x50 */ f32 uv[4][2];
    /* 0x70 */ u64 clamp; /* GS_CLAMP_* */
    /* 0x78 */ u64 tex0; /* from GetEffectTextureDescriptor */
    /* 0x80 */ u64 tex1; /* GS_TEX1_SMOOTH */
    /* 0x88 */ u64 alpha; /* GS_BLEND_* */
} WorldQuad;

#endif /* STRUCTS_WORLD_QUAD_H */

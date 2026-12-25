#ifndef STRUCTS_WORLD_QUAD_H
#define STRUCTS_WORLD_QUAD_H

#include "common.h"

/* A textured quad for draw_world_quad: its corners, then the GS registers it is drawn with. */
typedef struct {
    /* 0x00 */ f32 corners[4][4];
    /* 0x40 */ u32 colors[4]; /* RGBA, alpha in the top byte */
    /* 0x50 */ f32 uv[4][2];
    /* 0x70 */ u64 clamp; /* 0 repeats the texture, 5 does not */
    /* 0x78 */ u64 tex0; /* from GetEffectTextureDescriptor */
    /* 0x80 */ u64 tex1;
    /* 0x88 */ u64 alpha;
} WorldQuad;

/* GS register values (documented, GS User's Manual). */
#define TEX1_SMOOTH 0xFF9000000260ULL /* bilinear filtering */
#define ALPHA_BLENDS 0x8000000044ULL /* mixes with what is behind it, by its alpha */
#define ALPHA_ADDS 0x8000000048ULL /* makes what is behind it brighter */

#endif /* STRUCTS_WORLD_QUAD_H */

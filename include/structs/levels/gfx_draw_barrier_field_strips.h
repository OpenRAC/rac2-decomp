#ifndef STRUCTS_LEVELS_GFX_DRAW_BARRIER_FIELD_STRIPS_H
#define STRUCTS_LEVELS_GFX_DRAW_BARRIER_FIELD_STRIPS_H

#include "common.h"
#include "structs/vector.h"

typedef union {
    VecQuad q;
    struct { f32 x, y, z, w; } f;
} V;

/* A GS sprite packet: four corners, their colours and texture coordinates, then its registers. */
typedef struct {
    V v[4];            /* 0x00 */
    u32 color[4];      /* 0x40 */
    f32 uv[4][2];      /* 0x50 */
    u64 reg[4];        /* 0x70 */
} GfxBarrierFieldPacket;

typedef struct {
    s32 transform;     /* 0x00: index into g_cuboids_l12[0] */
    f32 phase;         /* 0x04 */
    u8 pad08[0x34 - 0x08];
    f32 position;      /* 0x34 */
    u8 pad38[0x4C - 0x38];
    s32 hit;           /* 0x4C */
    u8 pad50[0x54 - 0x50];
    s32 target;        /* 0x54 */
} GfxBarrierFieldVars;

#endif

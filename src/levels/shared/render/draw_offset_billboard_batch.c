#include "common.h"
#include "structs/world_quad.h"
#include "structs/vector.h"

typedef struct { float x, y, z, w; } BillboardBatchVec __attribute__((aligned(16)));
typedef union { BillboardBatchVec v; VecQuad word; } BillboardBatchUp;

extern unsigned long long GetEffectTextureDescriptor(int);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecCross(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void transform_vector(void *, void *, void *);
extern void draw_world_quad(void *, int, int);
extern BillboardBatchVec g_billboard_corner_table[4] __attribute__((sda));
extern BillboardBatchVec g_camera_l00_position NOT_SDA;

/* Draws offset camera-facing quads, reusing the packet while its color is unchanged. */
void DrawOffsetBillboardBatch(int count, BillboardBatchVec *positions, int *colors,
                     float size, float offset)
{
    WorldQuad packet;
    BillboardBatchUp up;
    BillboardBatchVec matrix[4];
    BillboardBatchVec shift;
    int i, j, color;
    BillboardBatchVec *dst, *src;

    up.word = 0;
    up.v.z = 1.0f;
    up.v.w = 1.0f;
    packet.tex0 = GetEffectTextureDescriptor(11);
    color = colors[0];
    packet.alpha = 0x8000000048ULL;
    packet.tex1 = 0xff9000000260ULL;
    packet.clamp = 5;
    packet.uv[0][0] = 0; packet.uv[0][1] = 0;
    packet.uv[1][0] = 0; packet.uv[1][1] = 1;
    packet.uv[2][0] = 1; packet.uv[2][1] = 0;
    packet.uv[3][0] = 1; packet.uv[3][1] = 1;
    packet.colors[3] = color;
    packet.colors[2] = color;
    packet.colors[1] = color;
    packet.colors[0] = color;
    for (i = 0; i < count; ++i) {
        qcopy(&matrix[3], &positions[i]);
        FastVecSub(matrix, &g_camera_l00_position, &matrix[3]);
        vec_scale_to_length(matrix, matrix, 1.0f);
        FastVecCross(&matrix[1], matrix, &up);
        vec_scale_to_length(&matrix[1], &matrix[1], 1.0f);
        FastVecCross(&matrix[2], &matrix[1], matrix);
        FastVecScale(&shift, matrix, offset);
        FastVecAdd(&matrix[3], &matrix[3], &shift);
        if (colors[i] != color) {
            packet.colors[0] = packet.colors[1] = packet.colors[2] = packet.colors[3] = colors[i];
            color = colors[i];
        }
        dst = ((BillboardBatchVec *)packet.corners[0]);
        src = g_billboard_corner_table;
        for (j = 3; j >= 0; --j) {
            FastVecScale(dst, src, size);
            ++src;
            transform_vector(dst, dst, matrix);
            ++dst;
        }
        draw_world_quad(&packet, 0, 0);
    }
}

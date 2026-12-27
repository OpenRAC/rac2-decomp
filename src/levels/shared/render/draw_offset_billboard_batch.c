#include "common.h"
#include "structs/camera.h"
#include "structs/world_quad.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"

typedef union { Vec4 v; VecQuad word; } BillboardBatchUp;

extern Vec4 g_billboard_corners_l00[4] __attribute__((sda));
extern CameraSystem g_camera_l00 NOT_SDA;

/* Draws offset camera-facing quads, reusing the packet while its color is unchanged. */
void DrawOffsetBillboardBatch(int count, Vec4 *positions, int *colors,
                     float size, float offset)
{
    WorldQuad packet;
    BillboardBatchUp up;
    Vec4 matrix[4];
    Vec4 shift;
    int i, j, color;
    Vec4 *dst, *src;

    up.word = 0;
    up.v.f[2] = 1.0f;
    up.v.f[3] = 1.0f;
    packet.tex0 = GetEffectTextureDescriptor(11);
    color = colors[0];
    packet.alpha = GS_BLEND_ADD | GS_BLEND_FIXED(128);
    packet.tex1 = GS_TEX1_SMOOTH;
    packet.clamp = GS_CLAMP_EDGE;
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
        FastVecSub(matrix, g_camera_l00.pos, &matrix[3]);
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
        dst = ((Vec4 *)packet.corners[0]);
        src = g_billboard_corners_l00;
        for (j = 3; j >= 0; --j) {
            FastVecScale(dst, src, size);
            ++src;
            transform_vector(dst, dst, matrix);
            ++dst;
        }
        draw_world_quad(&packet, 0, 0);
    }
}

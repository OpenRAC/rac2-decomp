#include "common.h"
#include "structs/camera.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "structs/world_quad.h"
extern void gfx_init_small_sprite_packet_c(void *);
extern float g_joba_beam_uv_step __attribute__((sda));
extern CameraSystem g_camera_l11;

/* Draws a glowing beam as two overlapping textured strips that follow a list of points. */
void DrawDualQuadStrip(float (*points)[4], int count, int blend, int color1, int color2, float width, float scale) {
    float direction[4] __attribute__((aligned(16)));
    float facing[4] __attribute__((aligned(16)));
    float side[4] __attribute__((aligned(16)));
    float position[4] __attribute__((aligned(16)));
    WorldQuad first, second;
    float horizontal[4] __attribute__((aligned(16)));
    float vertical[4] __attribute__((aligned(16)));
    float (*initialNext)[4] = points + 1;

    int i;
    float u, next;
    first.tex0 = GetEffectTextureDescriptor(43);
    first.tex1 = GS_TEX1_SMOOTH;
    first.alpha = ((long)blend << 32) | 0x68;
    first.clamp = GS_CLAMP_REPEAT;
    first.colors[3] = color1;
    first.colors[2] = color1;
    first.colors[1] = color1;
    first.colors[0] = color1;
    gfx_init_small_sprite_packet_c(&first);
    first.uv[0][0] = 0;
    first.uv[0][1] = 0;
    first.uv[1][0] = 0;
    first.uv[1][1] = 1;
    first.uv[2][0] = 1;
    first.uv[2][1] = 0;
    first.uv[3][0] = 1;
    first.uv[3][1] = 1;
    second.tex0 = GetEffectTextureDescriptor(43);
    second.tex1 = GS_TEX1_SMOOTH;
    second.clamp = GS_CLAMP_REPEAT;
    second.alpha = ((long)(blend/3)<<32)|0x68;
    second.colors[3] = color2;
    second.colors[2] = color2;
    second.colors[1] = color2;
    second.colors[0] = color2;
    gfx_init_small_sprite_packet_c(&second);
    *(VecQuad *)horizontal = 0;
    *(VecQuad *)vertical = 0;
    second.uv[0][0] = 0;
    second.uv[0][1] = 0;
    second.uv[1][0] = 0;
    second.uv[1][1] = 1;
    second.uv[2][0] = g_joba_beam_uv_step;
    second.uv[2][1] = 0;
    second.uv[3][0] = g_joba_beam_uv_step;
    second.uv[3][1] = 1;
    horizontal[3] = 1;
    vertical[3] = 1;
    horizontal[2] = width;
    vertical[2] = horizontal[2]*scale;
    FastVecSub(direction, initialNext, points);
    vec_scale_to_length(direction, direction, 1.0f);
    FastVecSub(facing, g_camera_l11.pos, points);
    FastVecCross(side, facing, direction);
    vec_scale_to_length(side, side, 1.0f);
    FastVecCross(facing, direction, side);
    qcopy_nc(position, points);
    qcopy_nc(first.corners[0], horizontal);
    FastVecScale(first.corners[1], first.corners[0], -1.0f);
    transform_vector(first.corners[0], first.corners[0], direction);
    transform_vector(first.corners[1], first.corners[1], direction);
    qcopy_nc(second.corners[0], vertical);
    FastVecScale(second.corners[1], second.corners[0], -1.0f);
    transform_vector(second.corners[0], second.corners[0], direction);
    transform_vector(second.corners[1], second.corners[1], direction);
    for (i = 1; i < count - 1; i++) {
        qcopy_nc(first.corners[2], horizontal);
        FastVecScale(first.corners[3], first.corners[2], -1.0f);
        qcopy_nc(second.corners[2], vertical);
        FastVecScale(second.corners[3], second.corners[2], -1.0f);
        FastVecSub(direction, points[i+1], points[i]);
        vec_scale_to_length(direction, direction, 1.0f);
        FastVecSub(facing, g_camera_l11.pos, points[i]);
        FastVecCross(side, facing, direction);
        vec_scale_to_length(side, side, 1.0f);
        FastVecCross(facing, direction, side);
        qcopy_nc(position, points[i]);
        transform_vector(first.corners[2], first.corners[2], direction);
        transform_vector(first.corners[3], first.corners[3], direction);
        transform_vector(second.corners[2], second.corners[2], direction);
        transform_vector(second.corners[3], second.corners[3], direction);
        first.colors[3] = color1;
        first.colors[2] = color1;
        first.colors[1] = color1;
        first.colors[0] = color1;
        second.colors[3] = color2;
        second.colors[2] = color2;
        second.colors[1] = color2;
        second.colors[0] = color2;
        if (i == 1) {
            first.colors[0] = 0;
            first.colors[1] = 0;
            second.colors[0] = 0;
            second.colors[1] = 0;
        } else if (i == count - 2) {
            first.colors[2] = 0;
            first.colors[3] = 0;
            second.colors[2] = 0;
            second.colors[3] = 0;
        }
        draw_world_quad(&first, 0, 0);
        draw_world_quad(&second, 0, 0);
        u = g_joba_beam_uv_step*IntToFloat(i);
        next = u+g_joba_beam_uv_step;
        if (u >= 1.0f) {
            u -= 1.0f;
            next -= 1.0f;
        }
        second.uv[0][0] = u;
        second.uv[2][0] = next;
        second.uv[1][0] = u;
        second.uv[3][0] = next;
        qcopy_nc(first.corners[0], first.corners[2]);
        qcopy_nc(first.corners[1], first.corners[3]);
        qcopy_nc(second.corners[0], second.corners[2]);
        qcopy_nc(second.corners[1], second.corners[3]);
    }
}

#include "common.h"
#include "structs/camera.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/math.h"
#include "structs/world_quad.h"

/* The private data of the object, as far as this file uses it. */
typedef struct GfxDraw3Vars {
    /* 0x00 */ u8 pad_00[0x60];
    /* 0x60 */ f32 unk_60;
} GfxDraw3Vars;

extern void gfx_init_large_sprite_packet_b_any_4(void *);
extern CameraSystem g_camera_l02;
extern unsigned int g_spark_streak_inner_color __attribute__((sda));
extern unsigned int g_spark_streak_outer_color __attribute__((sda));

/* The part_spawn_spark_strips spark with its colours from two level words (the second one's
   edge masked to RGB) and the owner's scale at +0x60. */
/* Draws a short bright spark streak starting at a point, with a wider glow behind it. */
void gfx_draw_spark_streak(Moby *object, Vec4 *start)
{
    WorldQuad first, second;
    Vec4 basis[4], end, nearSize, farSize;
    GfxDraw3Vars *work = object->pvars;
    float width;
    unsigned long test;

    end.f[0] = math_random_float_range(-1, 1);
    end.f[1] = math_random_float_range(-1, 1);
    end.f[2] = math_random_float_range(-1, 1);
    vec_scale_to_length(&end, &end, math_random_float_range(0.25f, 0.65f));
    FastVecAdd(&end, start, &end);
    first.tex0 = GetEffectTextureDescriptor(23);
    first.tex1 = GS_TEX1_SMOOTH;
    first.clamp = GS_CLAMP_REPEAT;
    test = ((unsigned long)(rand() % 2 + 1) << 2) | 0x8000000040UL;
    first.colors[0] = first.colors[1] = g_spark_streak_inner_color;
    first.colors[2] = first.colors[3] = g_spark_streak_inner_color;
    first.alpha = test;
    second.tex0 = GetEffectTextureDescriptor(23);
    nearSize.q = 0;
    farSize.q = 0;
    second.tex1 = GS_TEX1_SMOOTH;
    second.alpha = GS_BLEND_ADD | GS_BLEND_FIXED(128);
    second.clamp = GS_CLAMP_REPEAT;
    second.colors[0] = second.colors[1] = g_spark_streak_outer_color;
    second.colors[2] = second.colors[3] = g_spark_streak_outer_color & 0xFFFFFF;
    nearSize.f[3] = 1;
    farSize.f[3] = 1;
    width = math_random_float_range(0.1f, 0.2f);
    nearSize.f[2] = width;
    farSize.f[2] = width + width;
    nearSize.f[2] *= work->unk_60;
    farSize.f[2] *= work->unk_60;
    gfx_init_large_sprite_packet_b_any_4(&first);
    gfx_init_large_sprite_packet_b_any_4(&second);
    if (rand() & 1) {
        first.uv[0][0] = 0; first.uv[0][1] = 0; first.uv[1][0] = 0; first.uv[1][1] = 1;
        first.uv[2][0] = 1; first.uv[2][1] = 0; first.uv[3][0] = 1; first.uv[3][1] = 1;
        second.uv[0][0] = 0; second.uv[0][1] = 0; second.uv[1][0] = 0; second.uv[1][1] = 1;
        second.uv[2][0] = 1; second.uv[2][1] = 0; second.uv[3][0] = 1; second.uv[3][1] = 1;
    } else {
        first.uv[0][0] = 0; first.uv[0][1] = 1; first.uv[1][0] = 0; first.uv[1][1] = 0;
        first.uv[2][0] = 1; first.uv[2][1] = 1; first.uv[3][0] = 1; first.uv[3][1] = 0;
        second.uv[0][0] = 0; second.uv[0][1] = 1; second.uv[1][0] = 0; second.uv[1][1] = 0;
        second.uv[2][0] = 1; second.uv[2][1] = 1; second.uv[3][0] = 1; second.uv[3][1] = 0;
    }
    FastVecSub(basis, &end, start); vec_scale_to_length(basis, basis, 1);
    FastVecSub(&basis[1], g_camera_l02.pos, start); FastVecCross(&basis[2], &basis[1], basis);
    vec_scale_to_length(&basis[2], &basis[2], 1); FastVecCross(&basis[1], basis, &basis[2]);
    basis[3].q = (VecQuad)start->q;
    *(VecQuad *)first.corners[0] = (VecQuad)nearSize.q; *(VecQuad *)second.corners[0] = (VecQuad)farSize.q;
    FastVecScale(first.corners[1], &first, -1); FastVecScale(second.corners[1], &second, -1);
    transform_vector(&first, &first, basis); transform_vector(first.corners[1], first.corners[1], basis);
    transform_vector(&second, &second, basis); transform_vector(second.corners[1], second.corners[1], basis);
    basis[3].q = (VecQuad)end.q; nearSize.f[2] *= 0.15f; farSize.f[2] = nearSize.f[2] + nearSize.f[2];
    *(VecQuad *)first.corners[2] = (VecQuad)nearSize.q; *(VecQuad *)second.corners[2] = (VecQuad)farSize.q;
    FastVecScale(first.corners[3], first.corners[2], -1); FastVecScale(second.corners[3], second.corners[2], -1);
    transform_vector(first.corners[2], first.corners[2], basis); transform_vector(first.corners[3], first.corners[3], basis);
    transform_vector(second.corners[2], second.corners[2], basis); transform_vector(second.corners[3], second.corners[3], basis);
    draw_world_quad(&first, 0, 0); draw_world_quad(&second, 0, 0);
}

#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct GfxDraw3Vars {
    /* 0x00 */ u8 pad_00[0x60];
    /* 0x60 */ f32 unk_60;
} GfxDraw3Vars;

typedef int Quadword __attribute__((mode(TI)));
typedef union { Quadword bits; float f[4]; } Vector4;
typedef struct {
    Vector4 point[4];
    unsigned int color[4];
    float uv[8];
    unsigned long tag, tex, alpha, test;
} Beam;

extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecCross(void *, void *, void *);
extern void transform_vector(void *, void *, void *);
extern float math_random_float_range(float, float);
extern int func_001163B0(void);
extern unsigned long GetEffectTextureDescriptor(int);
extern void draw_world_quad(void *, void *, int);
extern void ref_L02_004230B0_00(void *);
extern Vector4 g_camera_l02_position;
extern unsigned int g_spark_streak_inner_color __attribute__((sda));
extern unsigned int g_spark_streak_outer_color __attribute__((sda));

/* The func_L09_003AF9E8 spark with its colours from two level words (the second one's
   edge masked to RGB) and the owner's scale at +0x60. */
/* Draws a short bright spark streak starting at a point, with a wider glow behind it. */
void gfx_draw_spark_streak(Moby *object, Vector4 *start)
{
    Beam first, second;
    Vector4 basis[4], end, nearSize, farSize;
    GfxDraw3Vars *work = object->pvars;
    float width;
    unsigned long test;

    end.f[0] = math_random_float_range(-1, 1);
    end.f[1] = math_random_float_range(-1, 1);
    end.f[2] = math_random_float_range(-1, 1);
    vec_scale_to_length(&end, &end, math_random_float_range(0.25f, 0.65f));
    FastVecAdd(&end, start, &end);
    first.tex = GetEffectTextureDescriptor(23);
    first.alpha = 0xFF9000000260UL;
    first.tag = 0;
    test = ((unsigned long)(func_001163B0() % 2 + 1) << 2) | 0x8000000040UL;
    first.color[0] = first.color[1] = g_spark_streak_inner_color;
    first.color[2] = first.color[3] = g_spark_streak_inner_color;
    first.test = test;
    second.tex = GetEffectTextureDescriptor(23);
    nearSize.bits = 0;
    farSize.bits = 0;
    second.alpha = 0xFF9000000260UL;
    second.test = 0x8000000048UL;
    second.tag = 0;
    second.color[0] = second.color[1] = g_spark_streak_outer_color;
    second.color[2] = second.color[3] = g_spark_streak_outer_color & 0xFFFFFF;
    nearSize.f[3] = 1;
    farSize.f[3] = 1;
    width = math_random_float_range(0.1f, 0.2f);
    nearSize.f[2] = width;
    farSize.f[2] = width + width;
    nearSize.f[2] *= work->unk_60;
    farSize.f[2] *= work->unk_60;
    ref_L02_004230B0_00(&first);
    ref_L02_004230B0_00(&second);
    if (func_001163B0() & 1) {
        first.uv[0] = 0; first.uv[1] = 0; first.uv[2] = 0; first.uv[3] = 1;
        first.uv[4] = 1; first.uv[5] = 0; first.uv[6] = 1; first.uv[7] = 1;
        second.uv[0] = 0; second.uv[1] = 0; second.uv[2] = 0; second.uv[3] = 1;
        second.uv[4] = 1; second.uv[5] = 0; second.uv[6] = 1; second.uv[7] = 1;
    } else {
        first.uv[0] = 0; first.uv[1] = 1; first.uv[2] = 0; first.uv[3] = 0;
        first.uv[4] = 1; first.uv[5] = 1; first.uv[6] = 1; first.uv[7] = 0;
        second.uv[0] = 0; second.uv[1] = 1; second.uv[2] = 0; second.uv[3] = 0;
        second.uv[4] = 1; second.uv[5] = 1; second.uv[6] = 1; second.uv[7] = 0;
    }
    FastVecSub(&basis[0], &end, start); vec_scale_to_length(&basis[0], &basis[0], 1);
    FastVecSub(&basis[1], &g_camera_l02_position, start); FastVecCross(&basis[2], &basis[1], &basis[0]);
    vec_scale_to_length(&basis[2], &basis[2], 1); FastVecCross(&basis[1], &basis[0], &basis[2]);
    basis[3].bits = start->bits;
    first.point[0].bits = nearSize.bits; second.point[0].bits = farSize.bits;
    FastVecScale(&first.point[1], &first, -1); FastVecScale(&second.point[1], &second, -1);
    transform_vector(&first, &first, basis); transform_vector(&first.point[1], &first.point[1], basis);
    transform_vector(&second, &second, basis); transform_vector(&second.point[1], &second.point[1], basis);
    basis[3].bits = end.bits; nearSize.f[2] *= 0.15f; farSize.f[2] = nearSize.f[2] + nearSize.f[2];
    first.point[2].bits = nearSize.bits; second.point[2].bits = farSize.bits;
    FastVecScale(&first.point[3], &first.point[2], -1); FastVecScale(&second.point[3], &second.point[2], -1);
    transform_vector(&first.point[2], &first.point[2], basis); transform_vector(&first.point[3], &first.point[3], basis);
    transform_vector(&second.point[2], &second.point[2], basis); transform_vector(&second.point[3], &second.point[3], basis);
    draw_world_quad(&first, 0, 0); draw_world_quad(&second, 0, 0);
}

#include "common.h"
#include "structs/camera.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "structs/world_quad.h"

typedef float Vector[4] __attribute__((aligned(16)));
extern CameraSystem g_camera_l00;
extern void curve_extend_from_two_points_any(Vec4f *, int);
extern void effect_reset_record_any(char *);

/* Draw a two-layer ribbon along a sequence of sampled beam points. */
void gfx_draw_beam_ribbon_through_points(void *owner, unsigned int opacity, float points[][4], int count)
{
    WorldQuad outer, inner __attribute__((aligned(16)));
    Vector frame[4];
    Vec4 outerWidth, innerWidth;
    float *initial = points[1];
    int index;
    unsigned int innerColor = 0x80FF0000;
    outer.tex0 = GetEffectTextureDescriptor(43);
    outer.alpha = ((u64)opacity << 32) | 0x68;
    outer.tex1 = GS_TEX1_SMOOTH;
    outer.clamp = GS_CLAMP_REPEAT;
    outer.colors[1] = 0x7FFFFFFF;
    outer.colors[0] = 0x7FFFFFFF;
    inner.tex0 = GetEffectTextureDescriptor(43);
    inner.tex1 = GS_TEX1_SMOOTH;
    inner.clamp = GS_CLAMP_REPEAT;
    inner.alpha = ((u64)((int)opacity / 3) << 32) | 0x68;
    outerWidth.q = 0;
    innerWidth.q = 0;
    outer.colors[1] = innerColor;
    inner.colors[0] = innerColor;
    outerWidth.f[2] = 0.05f;
    outerWidth.f[3] = 1.0f;
    innerWidth.f[2] = 0.2f;
    innerWidth.f[3] = 1.0f;
    curve_extend_from_two_points_any((Vec4f *)points, count);
    effect_reset_record_any((char *)&outer);
    effect_reset_record_any((char *)&inner);
    outer.uv[0][0] = 0.0f; outer.uv[0][1] = 0.0f;
    outer.uv[1][0] = 0.0f; outer.uv[1][1] = 1.0f;
    outer.uv[2][0] = 1.0f; outer.uv[2][1] = 0.0f;
    outer.uv[3][0] = 1.0f; outer.uv[3][1] = 1.0f;
    inner.uv[0][0] = 0.0f; inner.uv[0][1] = 0.0f;
    inner.uv[1][0] = 0.0f; inner.uv[1][1] = 1.0f;
    inner.uv[2][0] = 0.33f; inner.uv[2][1] = 0.0f;
    inner.uv[3][0] = 0.33f; inner.uv[3][1] = 1.0f;
    FastVecSub(frame[0], initial, points[0]);
    vec_scale_to_length(frame[0], frame[0], 1.0f);
    FastVecSub(frame[1], g_camera_l00.pos, points[0]);
    FastVecCross(frame[2], frame[1], frame[0]);
    vec_scale_to_length(frame[2], frame[2], 1.0f);
    FastVecCross(frame[1], frame[0], frame[2]);
    qcopy(frame[3], points[0]);
    qcopy(outer.corners[0], &outerWidth);
    FastVecScale(outer.corners[1], outer.corners[0], -1.0f);
    transform_vector(outer.corners[0], outer.corners[0], frame);
    transform_vector(outer.corners[1], outer.corners[1], frame);
    qcopy(inner.corners[0], &innerWidth);
    FastVecScale(inner.corners[1], inner.corners[0], -1.0f);
    transform_vector(inner.corners[0], inner.corners[0], frame);
    transform_vector(inner.corners[1], inner.corners[1], frame);
    for (index = 1; index < count - 1; index++) {
        qcopy(outer.corners[2], &outerWidth);
        FastVecScale(outer.corners[3], outer.corners[2], -1.0f);
        qcopy(inner.corners[2], &innerWidth);
        FastVecScale(inner.corners[3], inner.corners[2], -1.0f);
        FastVecSub(frame[0], points[index + 1], points[index]);
        vec_scale_to_length(frame[0], frame[0], 1.0f);
        FastVecSub(frame[1], g_camera_l00.pos, points[index]);
        FastVecCross(frame[2], frame[1], frame[0]);
        vec_scale_to_length(frame[2], frame[2], 1.0f);
        FastVecCross(frame[1], frame[0], frame[2]);
        qcopy(frame[3], points[index]);
        transform_vector(outer.corners[2], outer.corners[2], frame);
        transform_vector(outer.corners[3], outer.corners[3], frame);
        transform_vector(inner.corners[2], inner.corners[2], frame);
        transform_vector(inner.corners[3], inner.corners[3], frame);
        outer.colors[2] = outer.colors[3] = 0x7F7F7F7F;
        inner.colors[2] = inner.colors[3] = innerColor;
        draw_world_quad(&outer, 0, 0);
        draw_world_quad(&inner, 0, 0);
        {
            float startU = IntToFloat(index) * 0.33f;
            float endU = startU + 0.33f;
            if (startU >= 1.0f) {
                startU -= 1.0f;
                endU -= 1.0f;
            }
            inner.uv[0][0] = startU;
            inner.uv[2][0] = endU;
            inner.uv[1][0] = startU;
            inner.uv[3][0] = endU;
        }
        qcopy(outer.corners[0], outer.corners[2]);
        qcopy(outer.corners[1], outer.corners[3]);
        qcopy(inner.corners[0], inner.corners[2]);
        qcopy(inner.corners[1], inner.corners[3]);
    }
}

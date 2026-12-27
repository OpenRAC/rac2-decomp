#include "common.h"
#include "structs/camera.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "structs/world_quad.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DrawScrollingTwoLayerRibbonVars {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ s32 unk_24;
} DrawScrollingTwoLayerRibbonVars;

extern void beam_extend_trail_point(void *, int);
extern void transform_reset_record(void *);
extern CameraSystem g_camera_l05;

/* Draw two textured strips along the points, scrolling the wider strip's U coordinate. */
/* Draws a two-layer scrolling ribbon through a list of points, one band at a time. */
void DrawScrollingTwoLayerRibbon(Moby *obj, int count, Vec4 *points, int n)
{
    WorldQuad inner, outer;
    Vec4 tangent, view, right, pos, thin, wide;
    int color = 0x80ff4000;
    DrawScrollingTwoLayerRibbonVars *data = obj->pvars;
    float u, v;

    if (data->unk_24)
        color = 0x800040ff;
    inner.tex0 = GetEffectTextureDescriptor(43);
    inner.tex1 = GS_TEX1_SMOOTH;
    inner.alpha = ((u64)count << 32) | 0x68;
    inner.colors[1] = 0x7fffffff;
    inner.colors[0] = 0x7fffffff;
    inner.clamp = GS_CLAMP_REPEAT;
    outer.tex0 = GetEffectTextureDescriptor(43);
    outer.tex1 = GS_TEX1_SMOOTH;
    outer.clamp = GS_CLAMP_REPEAT;
    outer.alpha = ((u64)(count / 3) << 32) | 0x68;
    thin.q = 0;
    wide.q = 0;
    thin.f[2] = 0.04f;
    wide.f[2] = 0.16f;
    inner.colors[1] = color;
    outer.colors[0] = color;
    thin.f[3] = 1.0f;
    wide.f[3] = 1.0f;
    beam_extend_trail_point(points, n);
    transform_reset_record(&inner);
    transform_reset_record(&outer);
    inner.uv[0][0] = 0;
    inner.uv[0][1] = 0;
    inner.uv[1][0] = 0;
    inner.uv[1][1] = 1;
    inner.uv[2][0] = 1;
    inner.uv[2][1] = 0;
    inner.uv[3][0] = 1;
    inner.uv[3][1] = 1;
    outer.uv[0][0] = 0;
    outer.uv[0][1] = 0;
    outer.uv[1][0] = 0;
    outer.uv[1][1] = 1;
    outer.uv[2][0] = 0.33f;
    outer.uv[2][1] = 0;
    outer.uv[3][0] = 0.33f;
    outer.uv[3][1] = 1;
    FastVecSub(&tangent, points + 1, points);
    vec_scale_to_length(&tangent, &tangent, 1.0f);
    FastVecSub(&view, g_camera_l05.pos, points);
    FastVecCross(&right, &view, &tangent);
    vec_scale_to_length(&right, &right, 1.0f);
    FastVecCross(&view, &tangent, &right);
    qcopy(&pos, points);
    qcopy(inner.corners, &thin);
    FastVecScale(inner.corners[1], inner.corners, -1.0f);
    transform_vector(inner.corners, inner.corners, &tangent);
    transform_vector(inner.corners[1], inner.corners[1], &tangent);
    qcopy(outer.corners, &wide);
    FastVecScale(outer.corners[1], outer.corners, -1.0f);
    transform_vector(outer.corners, outer.corners, &tangent);
    transform_vector(outer.corners[1], outer.corners[1], &tangent);
    {
        int i;

        for (i = 1; i < n - 1; i++) {
            Vec4 *following = points + (i + 1);
            Vec4 *current = points + i;

            qcopy(inner.corners[2], &thin);
            FastVecScale(inner.corners[3], inner.corners[2], -1.0f);
            qcopy(outer.corners[2], &wide);
            FastVecScale(outer.corners[3], outer.corners[2], -1.0f);
            FastVecSub(&tangent, following, current);
            vec_scale_to_length(&tangent, &tangent, 1.0f);
            FastVecSub(&view, g_camera_l05.pos, current);
            FastVecCross(&right, &view, &tangent);
            vec_scale_to_length(&right, &right, 1.0f);
            FastVecCross(&view, &tangent, &right);
            qcopy(&pos, current);
            transform_vector(inner.corners[2], inner.corners[2], &tangent);
            transform_vector(inner.corners[3], inner.corners[3], &tangent);
            transform_vector(outer.corners[2], outer.corners[2], &tangent);
            transform_vector(outer.corners[3], outer.corners[3], &tangent);
            inner.colors[3] = 0x7f7f7f7f;
            inner.colors[2] = 0x7f7f7f7f;
            outer.colors[3] = color;
            outer.colors[2] = color;
            draw_world_quad(&inner, 0, 0);
            draw_world_quad(&outer, 0, 0);
            u = IntToFloat(i) * 0.33f;
            v = u + 0.33f;
            if (u >= 1.0f) {
                u -= 1.0f;
                v -= 1.0f;
            }
            outer.uv[0][0] = u;
            outer.uv[2][0] = v;
            outer.uv[1][0] = u;
            outer.uv[3][0] = v;
            qcopy(inner.corners, inner.corners[2]);
            qcopy(inner.corners[1], inner.corners[3]);
            qcopy(outer.corners, outer.corners[2]);
            qcopy(outer.corners[1], outer.corners[3]);
        }
    }
}

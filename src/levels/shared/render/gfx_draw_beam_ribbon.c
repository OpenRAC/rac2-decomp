#include "common.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "structs/world_quad.h"

typedef float Vector[4] __attribute__((aligned(16)));
extern void ref_L00_003E9B90_00(Vec4f *, int);
extern void blast_reset_record_large(char *);
extern char g_camera_l00_position[];

/* Draw a two-layer ribbon along a sequence of sampled beam points. */
/* Draws a glowing flat ribbon through a list of points. */
void gfx_l00_draw_beam_ribbon(void *owner, unsigned int opacity, float points[][4], int count)
{
    WorldQuad outer, inner __attribute__((aligned(16)));
    Vector frame[4];
    Vec4 outerWidth, innerWidth;
    float *initial = points[1];
    int index;
    unsigned int innerColor = 0x7FFF0000;
    outer.tex0 = GetEffectTextureDescriptor(43);
    outer.alpha = ((u64)opacity << 32) | 0x68;
    outer.tex1 = 0xFF9000000260ULL;
    outer.clamp = GS_CLAMP_REPEAT;
    outer.colors[1] = 0x7F7F7F7F;
    outer.colors[0] = 0x7F7F7F7F;
    inner.tex0 = GetEffectTextureDescriptor(14);
    inner.tex1 = 0xFF9000000260ULL;
    inner.clamp = GS_CLAMP_REPEAT;
    inner.alpha = ((u64)((int)opacity / 3) << 32) | 0x68;
    outerWidth.q = 0;
    innerWidth.q = 0;
    outer.colors[1] = innerColor;
    inner.colors[0] = innerColor;
    outerWidth.f[2] = 0.0125f;
    outerWidth.f[3] = 1.0f;
    innerWidth.f[2] = 0.053125f;
    innerWidth.f[3] = 1.0f;
    ref_L00_003E9B90_00((Vec4f *)points, count);
    blast_reset_record_large((char *)&outer);
    blast_reset_record_large((char *)&inner);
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
    FastVecSub(frame[1], g_camera_l00_position, points[0]);
    FastVecCross((char *)frame[2], (char *)frame[1], (char *)frame[0]);
    vec_scale_to_length(frame[2], frame[2], 1.0f);
    FastVecCross((char *)frame[1], (char *)frame[0], (char *)frame[2]);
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
        FastVecSub(frame[1], g_camera_l00_position, points[index]);
        FastVecCross((char *)frame[2], (char *)frame[1], (char *)frame[0]);
        vec_scale_to_length(frame[2], frame[2], 1.0f);
        FastVecCross((char *)frame[1], (char *)frame[0], (char *)frame[2]);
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

#include "common.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "structs/world_quad.h"

typedef float Vector[4] __attribute__((aligned(16)));

/* One GS quad: four corners, vertex colors, texture coordinates and the GIF registers. */
extern void gfx_extrapolate_ribbon_point(Vec4f *, int);
extern void gfx_init_small_quad_packet(char *);
extern float g_camera_eye_state[4];

/* Draw a two-layer (outer and textured inner) ribbon along sampled beam points. */
void DrawVariableWidthTwoLayerRibbon(void *owner, unsigned int opacity, float points[][4], int count)
{
    WorldQuad outer, inner __attribute__((aligned(16)));
    Vector frame[4];
    Vec4 outerWidth, innerWidth;
    float *initial = points[1];
    int index;
    unsigned int innerColor = 0x80FF0000;

    outer.tex0 = GetEffectTextureDescriptor(43);
    outer.alpha = ((u64)opacity << 32) | 0x68;
    outer.tex1 = 0xFF9000000260ULL;
    outer.clamp = GS_CLAMP_REPEAT;
    outer.colors[1] = 0x7FAFAFAF;
    outer.colors[0] = 0x7FAFAFAF;

    inner.tex0 = GetEffectTextureDescriptor(43);
    inner.tex1 = 0xFF9000000260ULL;
    inner.clamp = GS_CLAMP_REPEAT;
    inner.alpha = ((u64)((int)opacity / 3) << 32) | 0x68;

    outerWidth.q = 0;
    innerWidth.q = 0;
    inner.colors[1] = innerColor;
    inner.colors[0] = innerColor;
    outerWidth.f[3] = 1.0f;
    innerWidth.f[3] = 1.0f;
    outerWidth.f[2] = math_random_float_range(0.02f, 0.1f);
    innerWidth.f[2] = math_random_float_range(0.15f, 0.3f);

    gfx_extrapolate_ribbon_point((Vec4f *)points, count);
    gfx_init_small_quad_packet((char *)&outer);
    gfx_init_small_quad_packet((char *)&inner);

    outer.uv[0][0] = 0.0f;
    outer.uv[0][1] = 0.0f;
    outer.uv[1][0] = 0.0f;
    outer.uv[1][1] = 1.0f;
    outer.uv[2][0] = 1.0f;
    outer.uv[2][1] = 0.0f;
    outer.uv[3][0] = 1.0f;
    outer.uv[3][1] = 1.0f;

    inner.uv[0][0] = 0.0f;
    inner.uv[0][1] = 0.0f;
    inner.uv[1][0] = 0.0f;
    inner.uv[1][1] = 1.0f;
    inner.uv[2][0] = 0.33f;
    inner.uv[2][1] = 0.0f;
    inner.uv[3][0] = 0.33f;
    inner.uv[3][1] = 1.0f;

    FastVecSub(frame[0], initial, points[0]);
    vec_scale_to_length(frame[0], frame[0], 1.0f);
    FastVecSub(frame[1], g_camera_eye_state, points[0]);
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
        FastVecSub(frame[1], g_camera_eye_state, points[index]);
        FastVecCross((char *)frame[2], (char *)frame[1], (char *)frame[0]);
        vec_scale_to_length(frame[2], frame[2], 1.0f);
        FastVecCross((char *)frame[1], (char *)frame[0], (char *)frame[2]);
        qcopy(frame[3], points[index]);

        transform_vector(outer.corners[2], outer.corners[2], frame);
        transform_vector(outer.corners[3], outer.corners[3], frame);
        transform_vector(inner.corners[2], inner.corners[2], frame);
        transform_vector(inner.corners[3], inner.corners[3], frame);

        outer.colors[2] = outer.colors[3] = 0x7FAFAFAF;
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

#include "common.h"
#include "structs/vector.h"

extern float IntToFloat(int);
extern void FastVecAdd(void *, void *, void *);
extern void vec_lerp_exact(void *, void *, void *, float);
extern void vec_l00_interpolate_cubic(void *, void *, void *, void *, void *, float);
extern float math_random_float_range(float, float);
extern void vec_scale_to_length(void *, void *, float);
extern void beam_draw_ribbon(void *, int, void *, int);

extern void ref_L00_003A2258_00(void *, void *, void *, void *, void *, float);
/* Draws a wavy beam between two points by building a jittery curve and drawing it as a ribbon. */
void beam_draw_jittered_curve(char *object, char *pointA, char *pointB, char *curveData) {
    Vec4 points[11];
    Vec4 start, end, jitter;
    int i;
    float t;
    VecQuad *startTangent = (VecQuad *)(curveData + 0x50);
    VecQuad *endTangent = (VecQuad *)(curveData + 0x60);
    for (i = 0; i < 10; i++) {
        t = IntToFloat(i) / IntToFloat(9);
        vec_lerp_exact(&points[i], pointA, pointB, t);
        start.q = *startTangent;
        end.q = *endTangent;
        FastVecAdd(&start, &start, pointA);
        FastVecAdd(&end, &end, pointB);
        ref_L00_003A2258_00(&points[i], pointA, pointB, &start, &end, t);
        jitter.f[3] = 0;
        jitter.f[0] = math_random_float_range(-1.0f, 1.0f);
        jitter.f[1] = math_random_float_range(-1.0f, 1.0f);
        jitter.f[2] = math_random_float_range(-1.0f, 1.0f);
        vec_scale_to_length(&jitter, &jitter, 0.04f);
        FastVecAdd(&points[i], &points[i], &jitter);
    }
    beam_draw_ribbon(object, 0x80, points, 11);
}

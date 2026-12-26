#include "common.h"
#include "structs/vector.h"

extern float IntToFloat(int);
extern void FastVecAdd(void *, void *, void *);
extern void math_interpolate_cubic_curve(void *, void *, void *, void *, void *, float);
extern float math_random_float_range(float, float);
extern void vec_scale_to_length(void *, void *, float);
extern int math_random_int_range(int, int);
extern void DrawVariableWidthTwoLayerRibbon(void *, int, void *, int);

/* Draws a jagged lightning bolt between two points as a ribbon of 25 shaky points. */
void gfx_draw_lightning_bolt_ribbon_pal(char *object, char *state) {
    Vec4 points[25];
    Vec4 start, end, jitter;
    int i;
    float t;
    for (i = 0; i < 24; i++) {
        t = IntToFloat(i) / IntToFloat(23);
        start.q = *(VecQuad *)state;
        end.q = *(VecQuad *)(state + 0x10);
        FastVecAdd(&start, &start, state + 0x20);
        FastVecAdd(&end, &end, state + 0x30);
        math_interpolate_cubic_curve(&points[i], state + 0x20, state + 0x30, &start, &end, t);
        jitter.f[3] = 0;
        jitter.f[0] = math_random_float_range(-0.1f, 0.1f);
        jitter.f[1] = math_random_float_range(-0.1f, 0.1f);
        jitter.f[2] = math_random_float_range(-0.1f, 0.1f);
        vec_scale_to_length(&jitter, &jitter, 0.075f);
        FastVecAdd(&points[i], &points[i], &jitter);
    }
    if (*(int *)(state + 0x88) >= 8)
        DrawVariableWidthTwoLayerRibbon(object, math_random_int_range(0x40, 0x80), points, 25);
    else
        DrawVariableWidthTwoLayerRibbon(object, math_random_int_range(0, 0x40), points, 25);
}

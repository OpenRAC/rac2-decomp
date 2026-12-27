#include "common.h"
#include "structs/vector.h"
#include "vector_math.h"

extern void vec_interpolate_cubic_2_any(void *, void *, void *, void *, void *, float);
extern void gfx_draw_two_color_ribbon(void *, int, void *, int);

/* Builds a wobbly 16-point curve from a state block and draws it as a lightning bolt. (PAL) */
void lightning_draw_curve_pal(char *object, char *state) {
    Vec4 points[17];
    Vec4 start, end, jitter;
    int i;
    float t;
    for (i = 0; i < 16; i++) {
        t = IntToFloat(i) / IntToFloat(15);
        start.q = *(VecQuad *)state;
        end.q = *(VecQuad *)(state + 0x10);
        FastVecAdd(&start, &start, state + 0x20);
        FastVecAdd(&end, &end, state + 0x30);
        vec_interpolate_cubic_2_any(&points[i], state + 0x20, state + 0x30, &start, &end, t);
        jitter.f[3] = 0;
        jitter.f[0] = math_random_float_range(-0.5f, 0.5f);
        jitter.f[1] = math_random_float_range(-0.5f, 0.5f);
        jitter.f[2] = math_random_float_range(-0.5f, 0.5f);
        vec_scale_to_length(&jitter, &jitter, 0.075f);
        FastVecAdd(&points[i], &points[i], &jitter);
    }
    if (*(int *)(state + 0x88) >= 8)
        gfx_draw_two_color_ribbon(object, math_random_int_range(0x40, 0x80), points, 17);
    else
        gfx_draw_two_color_ribbon(object, math_random_int_range(0, 0x40), points, 17);
}

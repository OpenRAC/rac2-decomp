#include "common.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"

/* The renderer is gfx_draw_beam_ribbon at 23 places and DrawScrollingTwoLayerRibbon at four. */
extern void ref_L00_003F26C8_00(void *, int, void *, int);

/* Builds a wobbly curve of 24 points between two end points, shakes each point by a small
   random amount, and draws it. */
void gfx_draw_jittered_curve(char *object, char *state) {
    Vec4 points[25];
    Vec4 start, end, jitter;
    int i;
    float fraction;
    for (i = 0; i < 24; i++) {
        fraction = IntToFloat(i) / IntToFloat(23);
        start.q = *(VecQuad *)state;
        end.q = *(VecQuad *)(state + 0x10);
        FastVecAdd(&start, &start, state + 0x20);
        FastVecAdd(&end, &end, state + 0x30);
        math_l00_interpolate_cubic_vector(&points[i], state + 0x20, state + 0x30, &start, &end, fraction);
        jitter.f[3] = 0;
        jitter.f[0] = math_random_float_range(-1.0f, 1.0f);
        jitter.f[1] = math_random_float_range(-1.0f, 1.0f);
        jitter.f[2] = math_random_float_range(-1.0f, 1.0f);
        vec_scale_to_length(&jitter, &jitter, 0.075f);
        FastVecAdd(&points[i], &points[i], &jitter);
    }
    if (*(int *)(state + 0x98) >= 10)
        ref_L00_003F26C8_00(object, math_random_int_range(0x40, 0x80), points, 25);
    else
        ref_L00_003F26C8_00(object, math_random_int_range(0, 0x40), points, 25);
}

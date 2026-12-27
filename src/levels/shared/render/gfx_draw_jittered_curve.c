#include "common.h"
#include "globals/effect_entry.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"

/* The renderer is gfx_draw_beam_ribbon at 23 places and DrawScrollingTwoLayerRibbon at four. */
extern void gfx_draw_beam_ribbon_any(void *, int, void *, int);

/* Builds a wobbly curve of 24 points between two end points, shakes each point by a small
   random amount, and draws it. */
void gfx_draw_jittered_curve(char *object, EffectEntry *state) {
    Vec4 points[25];
    Vec4 start, end, jitter;
    int i;
    float fraction;
    for (i = 0; i < 24; i++) {
        fraction = IntToFloat(i) / IntToFloat(23);
        start.q = *(VecQuad *)state->start_bend;
        end.q = *(VecQuad *)state->end_bend;
        FastVecAdd(&start, &start, state->start);
        FastVecAdd(&end, &end, state->point);
        math_interpolate_cubic_vector_l00(&points[i], state->start, state->point, &start, &end, fraction);
        jitter.f[3] = 0;
        jitter.f[0] = math_random_float_range(-1.0f, 1.0f);
        jitter.f[1] = math_random_float_range(-1.0f, 1.0f);
        jitter.f[2] = math_random_float_range(-1.0f, 1.0f);
        vec_scale_to_length(&jitter, &jitter, 0.075f);
        FastVecAdd(&points[i], &points[i], &jitter);
    }
    if (state->timer >= 10)
        gfx_draw_beam_ribbon_any(object, math_random_int_range(0x40, 0x80), points, 25);
    else
        gfx_draw_beam_ribbon_any(object, math_random_int_range(0, 0x40), points, 25);
}

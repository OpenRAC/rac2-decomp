#include "common.h"
#include "structs/vector.h"

extern float IntToFloat(int);
extern void FastVecAdd(void *, void *, void *);
extern void vec_catmull_rom(void *, void *, void *, void *, void *, float);
extern float math_random_float_range(float, float);
extern void vec_scale_to_length(void *, void *, float);
extern int math_random_int_range(int, int);
extern void gfx_draw_lightning_ribbon(void *, int, void *, int);

/* Builds a 25-point curve with a little random shake and draws it as a lightning bolt (PAL build). */
void gfx_draw_lightning_bolt_pal(char *object, char *state) {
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
        vec_catmull_rom(&points[i], state + 0x20, state + 0x30, &start, &end, fraction);
        jitter.f[3] = 0;
        jitter.f[0] = math_random_float_range(-1.0f, 1.0f);
        jitter.f[1] = math_random_float_range(-1.0f, 1.0f);
        jitter.f[2] = math_random_float_range(-1.0f, 1.0f);
        vec_scale_to_length(&jitter, &jitter, 0.075f);
        FastVecAdd(&points[i], &points[i], &jitter);
    }
    if (*(int *)(state + 0x88) >= 6)
        gfx_draw_lightning_ribbon(object, math_random_int_range(0x40, 0x80), points, 25);
    else
        gfx_draw_lightning_ribbon(object, math_random_int_range(0, 0x40), points, 25);
}

#include "common.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"

extern void math_interpolate_cubic_vector_2_any(void *, void *, void *, void *, void *, float);
extern void gfx_draw_beam_ribbon_through_points(void *, int, void *, int);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ VecQuad unk_10;
    /* 0x20 */ u8 pad_20[0x78];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 pad_9C[0xC];
    /* 0xA8 */ s32 unk_A8;
} LightningBoltBuildJitteredState;

/* Builds a jagged lightning bolt of 25 points between two ends, with small random wobble, and draws it. */
void lightning_bolt_build_jittered(char *object, LightningBoltBuildJitteredState *state) {
    Vec4 points[25];
    Vec4 start, end, jitter;
    int i;
    float t;
    for (i = 0; i < 24; i++) {
        t = IntToFloat(i) / IntToFloat(23);
        start.q = *(VecQuad *)state;
        end.q = *(VecQuad *)(&state->unk_10);
        FastVecAdd(&start, &start, (u8 *)state + 0x20);
        FastVecAdd(&end, &end, (u8 *)state + 0x30);
        math_interpolate_cubic_vector_2_any(&points[i], (u8 *)state + 0x20, (u8 *)state + 0x30, &start, &end, t);
        jitter.f[3] = 0;
        jitter.f[0] = math_random_float_range(-1.0f, 1.0f);
        jitter.f[1] = math_random_float_range(-1.0f, 1.0f);
        jitter.f[2] = math_random_float_range(-1.0f, 1.0f);
        vec_scale_to_length(&jitter, &jitter, 0.075f);
        FastVecAdd(&points[i], &points[i], &jitter);
    }
    if (state->unk_A8 >= 10)
        gfx_draw_beam_ribbon_through_points(object, math_random_int_range(0x40, 0x80), points, 25);
    else
        gfx_draw_beam_ribbon_through_points(object, math_random_int_range(0, 0x40), points, 25);
}

extern void gfx_draw_trail_ribbon_any(void *, int, void *, int);

/* Builds a jagged lightning bolt of 25 points between two ends, with small random wobble, and draws it. */
void lightning_bolt_build_jittered_b(char *object, LightningBoltBuildJitteredState *state) {
    Vec4 points[25];
    Vec4 start, end, jitter;
    int i;
    float t;
    for (i = 0; i < 24; i++) {
        t = IntToFloat(i) / IntToFloat(23);
        start.q = *(VecQuad *)state;
        end.q = *(VecQuad *)(&state->unk_10);
        FastVecAdd(&start, &start, (u8 *)state + 0x20);
        FastVecAdd(&end, &end, (u8 *)state + 0x30);
        vec_catmull_rom(&points[i], (u8 *)state + 0x20, (u8 *)state + 0x30, &start, &end, t);
        jitter.f[3] = 0;
        jitter.f[0] = math_random_float_range(-1.0f, 1.0f);
        jitter.f[1] = math_random_float_range(-1.0f, 1.0f);
        jitter.f[2] = math_random_float_range(-1.0f, 1.0f);
        vec_scale_to_length(&jitter, &jitter, 0.075f);
        FastVecAdd(&points[i], &points[i], &jitter);
    }
    if (state->unk_98 >= 10)
        gfx_draw_trail_ribbon_any(object, math_random_int_range(0x40, 0x80), points, 25);
    else
        gfx_draw_trail_ribbon_any(object, math_random_int_range(0, 0x40), points, 25);
}

extern void gfx_draw_trail_ribbon_l00(void *, int, void *, int);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ VecQuad unk_10;
    /* 0x20 */ u8 pad_20[0x78];
    /* 0x98 */ s32 unk_98;
} GfxDrawLightningBoltVariantState;

/* Builds a jagged lightning bolt of 25 points between two ends, with small random wobble, and draws it. */
void gfx_draw_lightning_bolt_variant_l05(char *object, GfxDrawLightningBoltVariantState *state) {
    Vec4 points[25];
    Vec4 start, end, jitter;
    int i;
    float t;
    for (i = 0; i < 24; i++) {
        t = IntToFloat(i) / IntToFloat(23);
        start.q = *(VecQuad *)state;
        end.q = *(VecQuad *)(&state->unk_10);
        FastVecAdd(&start, &start, (u8 *)state + 0x20);
        FastVecAdd(&end, &end, (u8 *)state + 0x30);
        vec_catmull_rom(&points[i], (u8 *)state + 0x20, (u8 *)state + 0x30, &start, &end, t);
        jitter.f[3] = 0;
        jitter.f[0] = math_random_float_range(-1.0f, 1.0f);
        jitter.f[1] = math_random_float_range(-1.0f, 1.0f);
        jitter.f[2] = math_random_float_range(-1.0f, 1.0f);
        vec_scale_to_length(&jitter, &jitter, 0.075f);
        FastVecAdd(&points[i], &points[i], &jitter);
    }
    if (state->unk_98 >= 10)
        gfx_draw_trail_ribbon_l00(object, math_random_int_range(0x40, 0x80), points, 25);
    else
        gfx_draw_trail_ribbon_l00(object, math_random_int_range(0, 0x40), points, 25);
}

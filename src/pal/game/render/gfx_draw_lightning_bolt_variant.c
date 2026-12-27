#include "common.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ VecQuad unk_10;
    /* 0x20 */ u8 pad_20[0x68];
    /* 0x88 */ s32 unk_88;
    /* 0x8C */ u8 pad_8C[0xC];
    /* 0x98 */ s32 unk_98;
} GfxDrawLightningBoltState;

extern void gfx_draw_beam_ribbon(void *, int, void *, int);

/* Draws a jittery lightning bolt along a curve between two ring points, brighter once the ring
   piece is older (PAL: same as USA v1.01). */
void gfx_draw_lightning_bolt_variant_pal(char *object, GfxDrawLightningBoltState *state) {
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
    if (state->unk_98 >= 8)
        gfx_draw_beam_ribbon(object, math_random_int_range(0x40, 0x80), points, 25);
    else
        gfx_draw_beam_ribbon(object, math_random_int_range(0, 0x40), points, 25);
}

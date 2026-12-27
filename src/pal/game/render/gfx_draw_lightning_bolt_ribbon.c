#include "common.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/gameplay.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ VecQuad unk_10;
    /* 0x20 */ u8 pad_20[0x68];
    /* 0x88 */ s32 unk_88;
} GfxDrawLightningBoltRibbonState;

extern void DrawVariableWidthTwoLayerRibbon(void *, int, void *, int);

/* Draws a jagged lightning bolt between two points as a ribbon of 25 shaky points. */
void gfx_draw_lightning_bolt_ribbon_pal(char *object, GfxDrawLightningBoltRibbonState *state) {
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
        math_interpolate_cubic_curve(&points[i], (u8 *)state + 0x20, (u8 *)state + 0x30, &start, &end, t);
        jitter.f[3] = 0;
        jitter.f[0] = math_random_float_range(-0.1f, 0.1f);
        jitter.f[1] = math_random_float_range(-0.1f, 0.1f);
        jitter.f[2] = math_random_float_range(-0.1f, 0.1f);
        vec_scale_to_length(&jitter, &jitter, 0.075f);
        FastVecAdd(&points[i], &points[i], &jitter);
    }
    if (state->unk_88 >= 8)
        DrawVariableWidthTwoLayerRibbon(object, math_random_int_range(0x40, 0x80), points, 25);
    else
        DrawVariableWidthTwoLayerRibbon(object, math_random_int_range(0, 0x40), points, 25);
}

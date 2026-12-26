#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MobyInitVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ u8 pad_20[0x10];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ u8 pad_40[0x140];
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ u8 pad_184[0x34];
    /* 0x1B8 */ s32 unk_1B8;
    /* 0x1BC */ s32 unk_1BC;
    /* 0x1C0 */ s32 unk_1C0;
    /* 0x1C4 */ u8 pad_1C4[0xA4];
    /* 0x268 */ s32 unk_268;
    /* 0x26C */ s32 unk_26C;
    /* 0x270 */ u8 pad_270[0x80];
    /* 0x2F0 */ s32 unk_2F0;
    /* 0x2F4 */ s32 unk_2F4;
} MobyInitVars;

extern int math_random_int_below(int);

/* func_PAL_L05_003D1160, the PAL copy of func_L05_003CD4C0: the same C, where the alpha steps take PAL's 50 Hz scale. */
void moby_init_private_vars_pal(Moby *object)
{
    MobyInitVars *state = object->pvars;
    float *f = (float *)state;
    int *w;
    int i;
    int j;

    for (i = 3; i >= 0; i--)
        *f++ = (float)math_random_int_below(0xFF);
    state->unk_10 = -1.0f;
    state->unk_14 = -2.25f;
    state->unk_18 = 1.25f;
    state->unk_1C = 2.5f;
    w = (int *)((char *)state + 0x20);
    for (j = 0; j < 4; j++) {
        w[j] = ((0x3F + j * 0x40) * 5 + 2) / 6;
    }
    state->unk_30 = 2.8f;
    state->unk_34 = 3.5f;
    state->unk_3C = 2.8f;
    state->unk_38 = 3.5f;
}

typedef int Quadword __attribute__((mode(TI)));
extern unsigned char g_pickup_glow_away_point[];
extern void FastVecSub(float *, void *, float *);
extern void vec_scale_to_length(float *, float *, float);
extern void FastVecAdd(float *, float *, float *);
extern int fast_dec_word_timer(void *);
extern float IntToFloat(int);
extern float math_fabs(float);
extern int FastTweenColor(unsigned int, unsigned int, float);
extern int FloatToInt(float);
typedef struct { unsigned char pad[9]; unsigned char fade; } Sprite;
extern Sprite *part_spawn_fading(void *, void *, int, int, int, int, int, float);
typedef struct { float phase[4]; float rate[4]; int alpha[4]; float size[4]; } GlowState;

/* Draws the glow sprites of a pickup: four fading sprites trailing behind it (PAL: 50 Hz timings). */
void pickup_draw_glow_sprites_pal(Moby *moby)
{
    GlowState *st = moby->pvars;
    float m[4];
    float q[4];
    float src[4];
    int i;

    *(Quadword *)src = *(Quadword *)moby->position;
    src[2] += 0.25f;
    FastVecSub(m, g_pickup_glow_away_point, src);
    vec_scale_to_length(m, m, -0.3f);
    vec_scale_to_length(q, m, 0.1f);
    FastVecAdd(m, m, src);

    for (i = 0; i < 4; i++) {
        float v = st->phase[i] + st->rate[i];
        void *color;
        Sprite *s;
        st->phase[i] = v;
        if (v >= 255.0f)
            st->phase[i] = v - 255.0f;
        else if (v <= 0.0f)
            st->phase[i] = v + 255.0f;
        if (fast_dec_word_timer(&st->alpha[i]))
            st->alpha[i] = 0xD4;
        v = math_fabs(0.5f - IntToFloat(0xD4 - st->alpha[i]) * 0.004716981f);
        color = FastTweenColor(0x50FF4040, 0x10FF4040, v);
        s = part_spawn_fading(m, color, FloatToInt(st->phase[i]) & 0xFF, 0x35, 1, 2, 0, st->size[i]);
        if (s)
            s->fade = FloatToInt(1.0f) + 0x60;
        FastVecAdd(m, m, q);
    }
}


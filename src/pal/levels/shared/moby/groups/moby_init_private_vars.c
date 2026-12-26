#include "common.h"
#include "pal_frames.h"
#include "pvars/space_pickup_home_and_heal.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"


/* moby_init_private_vars_pal, the PAL copy of space_pickup_init_glow: the same C, where the alpha steps take PAL's 50 Hz scale. */
void moby_init_private_vars_pal(Moby *object)
{
    SpacePickupHomeAndHealVars *state = object->pvars;
    float *f = (float *)state;
    int *w;
    int i;
    int j;

    for (i = 3; i >= 0; i--)
        *f++ = (float)math_random_int_below(0xFF);
    state->rate[0] = -1.0f;
    state->rate[1] = -2.25f;
    state->rate[2] = 1.25f;
    state->rate[3] = 2.5f;
    w = (int *)((char *)state + 0x20);
    for (j = 0; j < 4; j++) {
        w[j] = PAL_FRAMES(0x3F + j * 0x40);
    }
    state->size[0] = 2.8f;
    state->size[1] = 3.5f;
    state->size[3] = 2.8f;
    state->size[2] = 3.5f;
}

extern unsigned char g_pickup_glow_away_point[];
typedef struct { unsigned char pad[9]; unsigned char fade; } Sprite;
typedef struct { float phase[4]; float rate[4]; int alpha[4]; float size[4]; } GlowState;

/* Draws the glow sprites of a pickup: four fading sprites trailing behind it (PAL: 50 Hz timings). */
void pickup_draw_glow_sprites_pal(Moby *moby)
{
    GlowState *st = moby->pvars;
    float m[4];
    float q[4];
    float src[4];
    int i;

    vec_copy(src, moby->position);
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

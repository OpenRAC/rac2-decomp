#include "common.h"
#include "structs/particle.h"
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
    float *phase = (float *)state;
    int *w;
    int i;
    int j;

    for (i = 3; i >= 0; i--)
        *phase++ = (float)math_random_int_below(0xFF);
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
typedef struct { float phase[4]; float rate[4]; int alpha[4]; float size[4]; } GlowState;

/* Draws the glow sprites of a pickup: four fading sprites trailing behind it (PAL: 50 Hz timings). */
void pickup_draw_glow_sprites_pal(Moby *moby)
{
    GlowState *glow = moby->pvars;
    float sprite_position[4];
    float sprite_step[4];
    float src[4];
    int i;

    vec_copy(src, moby->position);
    src[2] += 0.25f;
    FastVecSub(sprite_position, g_pickup_glow_away_point, src);
    vec_scale_to_length(sprite_position, sprite_position, -0.3f);
    vec_scale_to_length(sprite_step, sprite_position, 0.1f);
    FastVecAdd(sprite_position, sprite_position, src);

    for (i = 0; i < 4; i++) {
        float v = glow->phase[i] + glow->rate[i];
        void *color;
        Particle *sprite;
        glow->phase[i] = v;
        if (v >= 255.0f)
            glow->phase[i] = v - 255.0f;
        else if (v <= 0.0f)
            glow->phase[i] = v + 255.0f;
        if (fast_dec_word_timer(&glow->alpha[i]))
            glow->alpha[i] = 0xD4;
        v = math_fabs(0.5f - IntToFloat(0xD4 - glow->alpha[i]) * 0.004716981f);
        color = FastTweenColor(0x50FF4040, 0x10FF4040, v);
        sprite = part_spawn_fading(sprite_position, color, FloatToInt(glow->phase[i]) & 0xFF, 0x35, 1, 2, 0, glow->size[i]);
        if (sprite)
            sprite->draw_range = FloatToInt(1.0f) + 0x60;
        FastVecAdd(sprite_position, sprite_position, sprite_step);
    }
}

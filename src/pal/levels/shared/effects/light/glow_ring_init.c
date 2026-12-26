#include "common.h"
#include "pvars/race_item_box.h"
#include "pvars/rotating_effect.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"


/* glow_l04_ring_init_pal, the PAL copy of glow_l04_ring_init: the same C, where the alpha steps take PAL's 50 Hz scale. */
void glow_l04_ring_init_pal(Moby *moby) {
    RotatingEffectVars *vars = moby->pvars;
    float *phase;
    int *delay;
    int i;
    int j;

    phase = (float *)((unsigned char *)vars + 0x14);
    for (i = 3; i >= 0; i--) {
        *phase++ = (float)math_random_int_below(0xFF);
    }
    vars->rate[0] = -1.0f;
    vars->rate[1] = -2.25f;
    vars->rate[2] = 1.25f;
    vars->rate[3] = 2.5f;
    delay = (int *)((unsigned char *)vars + 0x34);
    for (j = 0; j < 4; j++) {
        delay[j] = ((0x3F + j * 0x40) * 5 + 2) / 6;
    }
    vars->size[0] = 2.0f;
    vars->size[1] = 2.5f;
    vars->size[2] = 2.5f;
    vars->size[3] = 2.0f;
}

extern unsigned char g_glow_ring_pulse_away_point[];
typedef struct { char pad[0x14]; float phase[4]; float rate[4]; int alpha[4]; float size[4]; } GlowState;

/* Draws the glow ring: moves four pulsing sprites around the ring, fading their colour, and spawns one particle for each. */
void glow_ring_update_pal(Moby *moby)
{
    GlowState *glow = moby->pvars;
    float point[4];
    float step[4];
    float src[4];
    int i;

    *(VecQuad *)src = *(VecQuad *)moby->position;
    src[2] += 0.25f;
    FastVecSub(point, g_glow_ring_pulse_away_point, src);
    vec_scale_to_length(point, point, -0.3f);
    vec_scale_to_length(step, point, 0.1f);
    FastVecAdd(point, point, src);

    for (i = 0; i < 4; i++) {
        float value = glow->phase[i] + glow->rate[i];
        void *color;
        glow->phase[i] = value;
        if (value >= 255.0f)
            glow->phase[i] = value - 255.0f;
        else if (value <= 0.0f)
            glow->phase[i] = value + 255.0f;
        if (fast_dec_word_timer(&glow->alpha[i]))
            glow->alpha[i] = 0xD4;
        value = math_fabs(0.5f - IntToFloat(0xD4 - glow->alpha[i]) * 0.004716981f);
        color = FastTweenColor(0x4040FFFF, 0x1040FFFF, value);
        part_spawn_fading(point, color, FloatToInt(glow->phase[i]) & 0xFF, 0x35, 1, 2, 0, glow->size[i]);
        FastVecAdd(point, point, step);
    }
}

/* glow_ring_init_variant_pal, the PAL copy of glow_ring_init_variant: the same C as glow_l04_ring_init_pal, every field four bytes lower. */
void glow_ring_init_variant_pal(Moby *moby) {
    RaceItemBoxVars *vars = moby->pvars;
    float *phase;
    int *delay;
    int i;
    int j;

    phase = (float *)((unsigned char *)vars + 0x10);
    for (i = 3; i >= 0; i--) {
        *phase++ = (float)math_random_int_below(0xFF);
    }
    vars->phase_step[0] = -1.0f;
    vars->phase_step[1] = -2.25f;
    vars->phase_step[2] = 1.25f;
    vars->phase_step[3] = 2.5f;
    delay = (int *)((unsigned char *)vars + 0x30);
    for (j = 0; j < 4; j++) {
        delay[j] = ((0x3F + j * 0x40) * 5 + 2) / 6;
    }
    vars->size[0] = 2.0f;
    vars->size[1] = 2.5f;
    vars->size[2] = 2.5f;
    vars->size[3] = 2.0f;
}

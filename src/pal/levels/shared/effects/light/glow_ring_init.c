#include "common.h"
#include "pal_frames.h"
#include "pvars/race_item_box.h"
#include "pvars/rotating_effect.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"

/* glow_ring_init_l04_pal, the PAL copy of glow_ring_init_l04: the same C, where the alpha steps take PAL's 50 Hz scale. */
void glow_ring_init_l04_pal(Moby *moby)
{
    RotatingEffectVars *vars = moby->pvars;
    float *phase;
    int *delay;
    int i;
    int j;

    phase = (float *)(vars->phase_14);
    for (i = 3; i >= 0; i--) {
        *phase++ = (float)math_random_int_below(0xFF);
    }
    vars->rate[0] = -1.0f;
    vars->rate[1] = -2.25f;
    vars->rate[2] = 1.25f;
    vars->rate[3] = 2.5f;
    delay = (int *)(vars->alpha);
    for (j = 0; j < 4; j++) {
        delay[j] = PAL_FRAMES(0x3F + j * 0x40);
    }
    vars->size[0] = 2.0f;
    vars->size[1] = 2.5f;
    vars->size[2] = 2.5f;
    vars->size[3] = 2.0f;
}

extern unsigned char g_glow_ring_pulse_away_point[];

/* Draws the glow ring: moves four pulsing sprites around the ring, fading their colour, and spawns one particle for each. */
void glow_ring_update_pal(Moby *moby)
{
    RotatingEffectVars *glow = moby->pvars;
    float sprite_pos[4];
    float sprite_step[4];
    float origin[4];
    int i;

    vec_copy(origin, moby->position);
    origin[2] += 0.25f;
    FastVecSub(sprite_pos, g_glow_ring_pulse_away_point, origin);
    vec_scale_to_length(sprite_pos, sprite_pos, -0.3f);
    vec_scale_to_length(sprite_step, sprite_pos, 0.1f);
    FastVecAdd(sprite_pos, sprite_pos, origin);

    for (i = 0; i < 4; i++) {
        float value = glow->phase_14[i] + glow->rate[i];
        void *color;
        glow->phase_14[i] = value;
        if (value >= 255.0f)
            glow->phase_14[i] = value - 255.0f;
        else if (value <= 0.0f)
            glow->phase_14[i] = value + 255.0f;
        if (fast_dec_word_timer(&glow->alpha[i]))
            glow->alpha[i] = 0xD4;
        value = math_fabs(0.5f - IntToFloat(0xD4 - glow->alpha[i]) * 0.004716981f);
        color = FastTweenColor(0x4040FFFF, 0x1040FFFF, value);
        part_spawn_fading(sprite_pos, color, FloatToInt(glow->phase_14[i]) & 0xFF, 0x35, 1, 2, 0, glow->size[i]);
        FastVecAdd(sprite_pos, sprite_pos, sprite_step);
    }
}

/* glow_ring_init_variant_pal, the PAL copy of glow_ring_init_variant: the same C as glow_ring_init_l04_pal, every field four bytes lower. */
void glow_ring_init_variant_pal(Moby *moby)
{
    RaceItemBoxVars *vars = moby->pvars;
    float *phase;
    int *delay;
    int i;
    int j;

    phase = (float *)(vars->phase);
    for (i = 3; i >= 0; i--) {
        *phase++ = (float)math_random_int_below(0xFF);
    }
    vars->phase_step[0] = -1.0f;
    vars->phase_step[1] = -2.25f;
    vars->phase_step[2] = 1.25f;
    vars->phase_step[3] = 2.5f;
    delay = (int *)(vars->unk_30);
    for (j = 0; j < 4; j++) {
        delay[j] = PAL_FRAMES(0x3F + j * 0x40);
    }
    vars->size[0] = 2.0f;
    vars->size[1] = 2.5f;
    vars->size[2] = 2.5f;
    vars->size[3] = 2.0f;
}

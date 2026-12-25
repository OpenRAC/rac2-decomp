#include "structs/moby.h"
#include "vector_math.h"

typedef struct {
    s32 from;
    s32 to;
} ColorPair;

typedef struct {
    f32 speed[2]; /* degrees per second */
} TurnPair;

/* The parts of the moby's own data that this file reads. */
typedef struct {
    u8 unk_000[0x128];
    /* 0x128 */ f32 angle[2];
} PulseVars;

#define STATE_BRIGHT 5 /* (assumed) */

extern TurnPair g_glow_turn_pair;
extern ColorPair g_glow_low_pair;
extern ColorPair g_glow_high_pair;

/* Makes a moby's glow pulse with two waves of different speed. In state 5 the colour follows the mean of the waves,
   else the fourth power of the larger one, which gives short flashes. */
void part_update_pulsing_glow_tint(Moby *moby)
{
    PulseVars *vars = moby->pvars;
    TurnPair turn = g_glow_turn_pair;
    ColorPair low_colors = g_glow_low_pair;
    ColorPair high_colors = g_glow_high_pair;
    float *angle = vars->angle;
    float *speed = turn.speed;
    int i;
    int j;
    float wave;
    float second_wave;
    float mix;

    for (i = 1; i >= 0; i--) {
        *angle = FastAddRotations(*angle, *speed * 0.00029088824f /* 1/60 of a degree */);
        angle++;
        speed++;
    }
    if (moby->state == STATE_BRIGHT) {
        mix = math_fast_sin_or_cos_b(vars->angle[0]);
        mix = mix + math_fast_sin_or_cos_b(vars->angle[1]);
        mix = mix * 0.25f;
        moby->glow_color = FastTweenColor(high_colors.from, high_colors.to, mix + 0.5f);
    } else {
        wave = math_fast_sin_or_cos_b(vars->angle[0]) * 0.5f + 0.5f;
        second_wave = math_fast_sin_or_cos_b(vars->angle[1]) * 0.5f + 0.5f;
        if (wave < second_wave) {
            wave = second_wave;
        }
        {
            float amount = wave;

            for (j = 2; j >= 0; j--) {
                amount = amount * wave;
            }
            moby->glow_color = FastTweenColor(low_colors.from, low_colors.to, amount);
        }
    }
}

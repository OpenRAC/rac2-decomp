#include "common.h"
#include "pvars/challenge_controller.h"
#include "structs/moby.h"
#include "vector_math.h"

typedef struct {
    s32 from;
    s32 to;
} ColorPair;

typedef struct {
    f32 speed[2]; /* degrees per second */
} TurnPair;

#define STATE_BRIGHT 5 /* (assumed) */

typedef struct {
    int a;
    int b;
} L02Pair;
typedef struct {
    float f[2];
} L02Pair2;
extern TurnPair g_glow_turn_pair;
extern ColorPair g_glow_low_pair;
extern ColorPair g_glow_high_pair;

/* Turns the two angles at state +0x128 towards the pair at g_glow_turn_pair, then tints the
   owner: kind 5 blends from the mean of both angles' sines, any other kind from the larger of
   the two, to the fourth power. */
void part_update_pulsing_glow_tint_pal(Moby *moby)
{
    ChallengeControllerVars *vars = moby->pvars;
    TurnPair turn = g_glow_turn_pair;
    ColorPair low_colors = g_glow_low_pair;
    ColorPair high_colors = g_glow_high_pair;
    float *angle = &vars->angles[0];
    float *speed = turn.speed;
    int i;
    int j;
    float wave;
    float second_wave;
    float mix;

    for (i = 1; i >= 0; i--) {
        *angle = FastAddRotations(*angle, *speed * 0.0003490659f /* 1/60 of a degree */);
        angle++;
        speed++;
    }
    if (moby->state == STATE_BRIGHT) {
        mix = FastSin(vars->angles[0]);
        mix = mix + FastSin(vars->angles[1]);
        mix = mix * 0.25f;
        moby->glow_color = FastTweenColor(high_colors.from, high_colors.to, mix + 0.5f);
    } else {
        wave = FastSin(vars->angles[0]) * 0.5f + 0.5f;
        second_wave = FastSin(vars->angles[1]) * 0.5f + 0.5f;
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

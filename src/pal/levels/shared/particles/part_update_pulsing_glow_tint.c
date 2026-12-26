#include "common.h"
#include "pvars/challenge_controller.h"
#include "structs/moby.h"

typedef struct {
    int a;
    int b;
} L02Pair;
typedef struct {
    float f[2];
} L02Pair2;
extern L02Pair2 g_glow_turn_pair;
extern L02Pair g_glow_low_pair;
extern L02Pair g_glow_high_pair;
extern float FastAddRotations(float, float);
extern float FastSin(float);
extern int FastTweenColor(int, int, float);

/* Turns the two angles at state +0x128 towards the pair at D_L02_001AFE20, then tints the
   owner: kind 5 blends from the mean of both angles' sines, any other kind from the larger of
   the two, to the fourth power. */
void part_update_pulsing_glow_tint_pal(Moby *self)
{
    ChallengeControllerVars *state = self->pvars;
    L02Pair2 turn = g_glow_turn_pair;
    L02Pair low = g_glow_low_pair;
    L02Pair high = g_glow_high_pair;
    float *angle = (float *)&state->color_a;
    float *step = turn.f;
    int i;
    int j;
    float a;
    float b;
    float t;

    for (i = 1; i >= 0; i--) {
        *angle = FastAddRotations(*angle, *step * 0.0003490659f);
        angle++;
        step++;
    }
    if (self->state == 5) {
        t = FastSin(state->color_a);
        t = t + FastSin(state->unk_12C);
        t = t * 0.25f;
        self->glow_color = FastTweenColor(high.a, high.b, t + 0.5f);
    } else {
        a = FastSin(state->color_a) * 0.5f + 0.5f;
        b = FastSin(state->unk_12C) * 0.5f + 0.5f;
        if (a < b)
            a = b;
        {
            float u = a;
            for (j = 2; j >= 0; j--)
                u = u * a;
            self->glow_color = FastTweenColor(low.a, low.b, u);
        }
    }
}

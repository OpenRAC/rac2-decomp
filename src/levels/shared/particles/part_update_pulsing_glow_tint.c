#include "include_asm.h"
#include "names.h"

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
extern float math_fast_sin_or_cos_b(float);
extern int FastTweenColor(int, int, float);

typedef struct {
    char pad0[0x20];
    unsigned char kind;
    char pad1[0x68 - 0x21];
    char *state;
    char pad2[0x78 - 0x6C];
    int tint;
} L02Owner;

/* Advances the two angles at pvars +0x128 by their turn speeds (degrees per second), then tints
   the moby from those angles' waves. Kind 5 blends using the mean of the two waves; any other
   kind uses the larger one raised to the fourth power. */
void part_update_pulsing_glow_tint(L02Owner *moby)
{
    char *vars = moby->state;
    L02Pair2 turn_speeds = g_glow_turn_pair;
    L02Pair low_colors = g_glow_low_pair;
    L02Pair high_colors = g_glow_high_pair;
    float *angle = (float *)(vars + 0x128);
    float *speed = turn_speeds.f;
    int i;
    int j;
    float wave_a;
    float wave_b;
    float mix;

    for (i = 1; i >= 0; i--) {
        *angle = FastAddRotations(*angle, *speed * 0.00029088824f);
        angle++;
        speed++;
    }
    if (moby->kind == 5) {
        mix = math_fast_sin_or_cos_b(*(float *)(vars + 0x128));
        mix = mix + math_fast_sin_or_cos_b(*(float *)(vars + 0x12C));
        mix = mix * 0.25f;
        moby->tint = FastTweenColor(high_colors.a, high_colors.b, mix + 0.5f);
    } else {
        wave_a = math_fast_sin_or_cos_b(*(float *)(vars + 0x128)) * 0.5f + 0.5f;
        wave_b = math_fast_sin_or_cos_b(*(float *)(vars + 0x12C)) * 0.5f + 0.5f;
        if (wave_a < wave_b)
            wave_a = wave_b;
        {
            float blend = wave_a;
            for (j = 2; j >= 0; j--)
                blend = blend * wave_a;
            moby->tint = FastTweenColor(low_colors.a, low_colors.b, blend);
        }
    }
}

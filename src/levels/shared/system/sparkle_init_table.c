#include "common.h"
#include "globals/lens_flare.h"
#include "vector_math.h"
#include "game/math.h"
#include "globals/flare_state.h"
/* sparkle_init_table: seed the sparkle table (owner, per-slot colour, life, phase and scale).
 * The grey base colour is a local set after the index, so each case adds it in its own register. */
extern LensFlare g_lens_flare_state_l00;
/* Sets up the table of sparkles once: each gets a random colour, lifetime, phase and size. */
void sparkle_init_table(void *owner)
{
    int i, intensity, mode, component;
    unsigned int grey;
    int green;
    float value;
    if (g_lens_flare_state_l00.state == 1) return;
    g_lens_flare_state_l00.object = owner;
    g_lens_flare_state_l00.state = 1;
    i = 1;
    grey = 0x202080;
    for (; i < 14; ++i) {
        intensity = math_random_int_below(63) + 1;
        mode = math_random_int_below(6);
        switch (mode) {
        case 0: g_lens_flare_state_l00.color[i] = intensity + grey - (intensity << 16); break;
        case 1: g_lens_flare_state_l00.color[i] = (intensity << 8) + (intensity + grey); break;
        case 2: g_lens_flare_state_l00.color[i] = (math_random_int_below(intensity) << 8) + (intensity + grey); break;
        case 3:
            component = math_random_int_below(intensity);
            green = (math_random_int_below(intensity) << 8) + grey;
            g_lens_flare_state_l00.color[i] = (component << 16) + green + intensity; break;
        default: g_lens_flare_state_l00.color[i] = grey; break;
        }
        g_lens_flare_state_l00.tex[i] = math_random_int_below(30) / 10 + 1;
        value = math_random_float_range(-0.95f, 2.4f);
        g_lens_flare_state_l00.dist[i] = value;
        value = math_fabs(FastCos(FastNormalizeAngle(value + 1)));
        g_lens_flare_state_l00.scale[i] = value * value * value * 1.4f;
        g_lens_flare_state_l00.alpha[i] = 32;
    }
    g_lens_flare_state_l00.dist[0] = -1;
    g_lens_flare_state_l00.scale[0] = 2;
    g_lens_flare_state_l00.color[0] = 0x808080;
    g_lens_flare_state_l00.tex[0] = 0;
    g_lens_flare_state_l00.alpha[0] = 127;
}

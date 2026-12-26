#include "common.h"
#include "vector_math.h"
#include "game/math.h"
#include "globals/flare_state.h"
/* sparkle_init_table: seed the sparkle table (owner, per-slot colour, life, phase and scale).
 * The grey base colour is a local set after the index, so each case adds it in its own register. */
extern char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, float, int);
extern FlareState g_flare_state;
/* Sets up the table of sparkles once: each gets a random colour, lifetime, phase and size. */
void sparkle_init_table(void *owner)
{
    int i, intensity, mode, component;
    unsigned int grey;
    int green;
    float value;
    if (g_flare_state.active == 1) return;
    g_flare_state.target = owner;
    g_flare_state.active = 1;
    i = 1;
    grey = 0x202080;
    for (; i < 14; ++i) {
        intensity = math_random_int_below(63) + 1;
        mode = math_random_int_below(6);
        switch (mode) {
        case 0: g_flare_state.color[i] = intensity + grey - (intensity << 16); break;
        case 1: g_flare_state.color[i] = (intensity << 8) + (intensity + grey); break;
        case 2: g_flare_state.color[i] = (math_random_int_below(intensity) << 8) + (intensity + grey); break;
        case 3:
            component = math_random_int_below(intensity);
            green = (math_random_int_below(intensity) << 8) + grey;
            g_flare_state.color[i] = (component << 16) + green + intensity; break;
        default: g_flare_state.color[i] = grey; break;
        }
        g_flare_state.texture[i] = math_random_int_below(30) / 10 + 1;
        value = math_random_float_range(-0.95f, 2.4f);
        g_flare_state.offset[i] = value;
        value = math_fabs(FastCos(FastNormalizeAngle(value + 1)));
        g_flare_state.scale[i] = value * value * value * 1.4f;
        g_flare_state.alpha[i] = 32;
    }
    g_flare_state.offset[0] = -1;
    g_flare_state.scale[0] = 2;
    g_flare_state.color[0] = 0x808080;
    g_flare_state.texture[0] = 0;
    g_flare_state.alpha[0] = 127;
}

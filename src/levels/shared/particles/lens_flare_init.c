#include "common.h"
#include "globals/lens_flare.h"
#include "vector_math.h"
#include "game/math.h"
#include "globals/lens_flare2.h"

#define FLARE_COUNT 12
#define FLARE_BASE_COLOR 0x706080

extern LensFlare g_lens_flare_state_l08;

/* Sets up the lens flare of an owner, once only: a large grey glow at the light and eleven others with random colours,
   places and sizes. */
void lens_flare_init(void *owner)
{
    int i, amount, tint, red;
    u32 base_color;
    int green;
    float value;

    if (g_lens_flare_state_l08.state == 1) {
        return;
    }
    g_lens_flare_state_l08.object = owner;
    g_lens_flare_state_l08.state = 1;
    i = 1;
    base_color = FLARE_BASE_COLOR;
    for (; i < FLARE_COUNT; ++i) {
        amount = math_random_int_below(63) + 1;
        tint = math_random_int_below(6);
        switch (tint) {
        case 0: /* more red, less blue */
            g_lens_flare_state_l08.color[i] = amount + base_color - (amount << 16);
            break;
        case 1: /* yellow */
            g_lens_flare_state_l08.color[i] = (amount << 8) + (amount + base_color);
            break;
        case 2: /* red to yellow */
            g_lens_flare_state_l08.color[i] = (math_random_int_below(amount) << 8) + (amount + base_color);
            break;
        case 3: /* brighter, mostly red */
            red = math_random_int_below(amount);
            green = (math_random_int_below(amount) << 8) + base_color;
            g_lens_flare_state_l08.color[i] = (red << 16) + green + amount;
            break;
        default:
            g_lens_flare_state_l08.color[i] = base_color;
            break;
        }
        g_lens_flare_state_l08.tex[i] = math_random_int_below(3) + 1;
        value = math_random_float_range(-0.95f, 2.5f);
        g_lens_flare_state_l08.dist[i] = value;
        value = math_fabs(FastCos(FastNormalizeAngle(value + 1)));
        g_lens_flare_state_l08.scale[i] = value * value * value * 1.7f;
        g_lens_flare_state_l08.alpha[i] = 23;
    }
    g_lens_flare_state_l08.dist[0] = -1;
    g_lens_flare_state_l08.scale[0] = 2;
    g_lens_flare_state_l08.color[0] = 0x808080;
    g_lens_flare_state_l08.tex[0] = 0;
    g_lens_flare_state_l08.alpha[0] = 127;
}

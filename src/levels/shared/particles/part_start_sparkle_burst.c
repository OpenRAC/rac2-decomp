#include "common.h"
#include "vector_math.h"

#define FLARE_COUNT 12
#define FLARE_BASE_COLOR 0x706080

/* The glows of a lens flare. The first one is at the light. */
typedef struct {
    void *owner;
    s32 active;
    u8 unk_08[8];
    s16 alpha[16]; /* (assumed) */
    s16 picture[16]; /* 0 for the light, else 1 to 3 (assumed) */
    u32 color[16];
    f32 place[16]; /* along the line through the middle of the screen, -1: at the light (assumed) */
    f32 size[16];
} LensFlare;

extern float math_fast_float_g(float value);
extern LensFlare g_lens_flare_2;

/* Sets up the lens flare of an owner, once only: a large grey glow at the light and eleven others with random colours,
   places and sizes. */
void part_start_sparkle_burst(void *owner)
{
    int i, amount, tint, red;
    u32 base_color;
    int green;
    float value;

    if (g_lens_flare_2.active == 1) {
        return;
    }
    g_lens_flare_2.owner = owner;
    g_lens_flare_2.active = 1;
    i = 1;
    base_color = FLARE_BASE_COLOR;
    for (; i < FLARE_COUNT; ++i) {
        amount = math_random_int_below(63) + 1;
        tint = math_random_int_below(6);
        switch (tint) {
        case 0: /* more red, less blue */
            g_lens_flare_2.color[i] = amount + base_color - (amount << 16);
            break;
        case 1: /* yellow */
            g_lens_flare_2.color[i] = (amount << 8) + (amount + base_color);
            break;
        case 2: /* red to yellow */
            g_lens_flare_2.color[i] = (math_random_int_below(amount) << 8) + (amount + base_color);
            break;
        case 3: /* brighter, mostly red */
            red = math_random_int_below(amount);
            green = (math_random_int_below(amount) << 8) + base_color;
            g_lens_flare_2.color[i] = (red << 16) + green + amount;
            break;
        default:
            g_lens_flare_2.color[i] = base_color;
            break;
        }
        g_lens_flare_2.picture[i] = math_random_int_below(3) + 1;
        value = math_random_float_range(-0.95f, 2.5f);
        g_lens_flare_2.place[i] = value;
        value = math_fabs(math_fast_sin_or_cos_a(math_fast_float_g(value + 1)));
        g_lens_flare_2.size[i] = value * value * value * 1.7f;
        g_lens_flare_2.alpha[i] = 23;
    }
    g_lens_flare_2.place[0] = -1;
    g_lens_flare_2.size[0] = 2;
    g_lens_flare_2.color[0] = 0x808080;
    g_lens_flare_2.picture[0] = 0;
    g_lens_flare_2.alpha[0] = 127;
}

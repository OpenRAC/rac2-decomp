#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"

/* Aliases that are part of the object. */
/* This level's part_draw_glow_sprite_flares. */
extern void gfx_draw_scrolling_beam_any(void *position, int color, float size, int alpha, float roll, float offset, int texture,
                                int flags, void *owner);

extern float g_sign_sparkle_scale __attribute__((sda));
extern float g_sign_sparkle_scale_factor __attribute__((sda)); /* how big the second one is next to the first */
extern int g_sign_sparkle_flags_a __attribute__((sda)); /* these two: textures */
extern int g_sign_sparkle_flags_b __attribute__((sda));
extern int g_sign_sparkle_color_a __attribute__((sda)); /* these two: colours */
extern int g_sign_sparkle_color_b __attribute__((sda));

/* Draws two flickering glows over each other on the sign, the second one brighter. */
void part_draw_sign_band_sparkles(Moby *moby)
{
    int alpha;
    int second_alpha;
    float size;
    float second_size;
    float roll;

    size = g_sign_sparkle_scale;
    size *= moby->scale;
    alpha = math_random_int_range(95, 111);
    roll = math_random_angle();
    gfx_draw_scrolling_beam_any(moby->position, g_sign_sparkle_color_a, size, alpha, roll, 1.0f, g_sign_sparkle_flags_a, 2,
                        moby);
    second_size = g_sign_sparkle_scale;
    second_size *= moby->scale;
    second_size *= g_sign_sparkle_scale_factor;
    second_alpha = math_random_int_range(111, 127);
    roll = math_random_angle();
    gfx_draw_scrolling_beam_any(moby->position, g_sign_sparkle_color_b, second_size, second_alpha, roll, 1.0f,
                        g_sign_sparkle_flags_b, 2, moby);
}

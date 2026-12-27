#include "common.h"
#include "pal_frames.h"
#include "structs/moby.h"
#include "vector_math.h"

/* part_spawn_two_colored_sparkles_pal, the PAL copy of part_spawn_two_colored_sparkles: the same C, where expr 0.016666668f becomes 0.020000001f; scale math_random_int_range(g_two_color_sparkle_kind_ranges[1], g_two_color_sparkle_kind_ranges[2]); wrap math_random_int_range(g_two_color_sparkle_kind_min, g_two_color_sparkle_kind_ranges[0]) (((int. */

extern void *part_spawn_hero_relative(void *, void *, int, int, int, int, float);
extern float g_two_color_sparkle_speed_min __attribute__((sda));
extern float g_two_color_sparkle_speed_max;
extern float g_two_color_sparkle_param_a __attribute__((sda));
extern float g_two_color_sparkle_param_b;
extern int g_two_color_sparkle_colors[2][2] __attribute__((sda));
extern int g_two_color_sparkle_kind_min __attribute__((sda));
extern int g_two_color_sparkle_kind_ranges[] __attribute__((sda));

/* Spawns two small sparkles at a position, colored by the object's state. (PAL: 50 Hz timings) */
void part_spawn_two_colored_sparkles_pal(Moby *moby, void *position)
{
    float velocity[4];
    void *first = moby->pvars;
    unsigned char kind = PAL_FRAMES(math_random_int_range(g_two_color_sparkle_kind_min, g_two_color_sparkle_kind_ranges[0]));
    int *color = &g_two_color_sparkle_colors[(unsigned char)(s8)moby->command][0];
    int *second_color;
    unsigned char random = math_random_int_below(255);
    part_spawn_hero_relative(position, first, *color, kind, random, 0, g_two_color_sparkle_param_a);
    vec_random_direction(velocity, g_two_color_sparkle_speed_min * (0.020000001f), g_two_color_sparkle_speed_max * (0.020000001f));
    kind = PAL_FRAMES(math_random_int_range(g_two_color_sparkle_kind_ranges[1], g_two_color_sparkle_kind_ranges[2]));
    second_color = (int *)((char *)g_two_color_sparkle_colors + (((unsigned char)(s8)moby->command << 3) | 4));
    random = math_random_int_below(255);
    part_spawn_hero_relative(position, velocity, *second_color, kind, random, 0, g_two_color_sparkle_param_b);
}

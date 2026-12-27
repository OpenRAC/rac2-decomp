#include "common.h"
#include "pal_frames.h"
#include "vector_math.h"
/* part_spawn_goal_hit_pal, the PAL copy of part_spawn_goal_hit: the same C, where scale math_random_int_range(g_goal_hit_state_min, g_goal_hit_state_max); wrap (unsigned char)math_random_int_below(255) (((int)({e}) * 5 + 2); wrap math_random_int_range(g_goal_hit_state_alt_min, g_goal_hit_state_alt_max) (((int)({; rewrap part_spawn_hero_relative(position, data, entry[0], state, random. */
#include "structs/moby.h"

extern void *part_spawn_hero_relative(void *, void *, unsigned int, int, int, int, float);
extern int g_goal_hit_state_min SDATA(D_L00_001AEE38);
extern int g_goal_hit_state_max;
extern int g_goal_hit_state_alt_min;
extern int g_goal_hit_state_alt_max;
extern float g_goal_hit_speed_min SDATA(D_L00_001AEE10);
extern float g_goal_hit_speed_max;
extern float g_goal_hit_float_a SDATA(D_L00_001AEE20);
extern float g_goal_hit_float_b;
extern unsigned int g_goal_hit_particle_table[4] SDATA(D_L00_001AEE28);

/* Spawns the particles for a goal hit: one burst at the position and one flying out in a random direction (PAL: 50 Hz timings). */
void part_spawn_goal_hit_pal(Moby *moby, void *position)
{
    char velocity[16];
    unsigned int *colors = g_goal_hit_particle_table;
    void *data = moby->pvars;
    int state = (unsigned char)(PAL_FRAMES(math_random_int_range(g_goal_hit_state_min, g_goal_hit_state_max)));
    unsigned int *entry = colors + moby->command * 2;
    int random = (unsigned char)math_random_int_below(255);
    PAL_FRAMES(part_spawn_hero_relative(position, data, entry[0], state, random, 0, g_goal_hit_float_a));
    vec_random_direction(velocity, g_goal_hit_speed_min * 0.020000001f, g_goal_hit_speed_max * 0.020000001f);
    {
        int state2 = (unsigned char)(PAL_FRAMES(math_random_int_range(g_goal_hit_state_alt_min, g_goal_hit_state_alt_max)));
        unsigned int *second_color = (unsigned int *)((char *)colors + ((moby->command << 3) | 4));
        int random2 = (unsigned char)math_random_int_below(255);
        part_spawn_hero_relative(position, velocity, second_color[0], state2, random2, 0, g_goal_hit_float_b);
    }
}

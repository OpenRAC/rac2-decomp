#include "common.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "globals/active_pickup_object.h"
#include "globals/saved_special_mobys.h"

extern ActivePickupObject *g_active_pickup_object __attribute__((sda));

extern SavedSpecialMobys *g_saved_special_mobys[];

extern void *part_spawn_hero_relative(void *, void *, int, int, float, int, int);
extern int g_explosion_particle_count __attribute__((sda));
extern float g_explosion_l00_speed_min __attribute__((sda));
extern float g_explosion_l00_speed_max;
extern int g_sparkle_kind_ranges[] __attribute__((sda));
extern float g_sparkle_size_b;
extern int g_explosion_particle_colors[2] __attribute__((sda));

/* Throws out a burst of small coloured particles from a position, like an explosion. (PAL: 50 Hz
 * timings) */
void part_l00_spawn_explosion_particles_pal(char *object, float *position)
{
    float point[4], velocity[4];
    int i;
    for (i = 0; i < g_explosion_particle_count; i++) {
        unsigned char kind, random;
        int *color;
        vec_random_direction(point, 0.0f, 0.333f);
        FastVecAdd(point, point, position);
        vec_random_direction(velocity, g_explosion_l00_speed_min * (0.020000001f), g_explosion_l00_speed_max * (0.020000001f));
        kind = PAL_FRAMES(math_random_int_range(g_sparkle_kind_ranges[1], g_sparkle_kind_ranges[2]));
        color = &g_explosion_particle_colors[(unsigned char)object[0xbc]];
        random = math_random_int_below(255);
        part_spawn_hero_relative(point, velocity, *color, kind, g_sparkle_size_b, random, 0);
    }
}

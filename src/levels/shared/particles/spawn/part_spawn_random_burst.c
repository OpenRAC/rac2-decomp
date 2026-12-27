#include "structs/moby.h"
#include "names.h"
#include "structs/particle.h"
#include "vector_math.h"

#define LOOK_COUNT 2

/* The moby's own data. */
typedef struct {
    u8 unk_00[8];
    s32 colors[LOOK_COUNT];
} RandomBurstVars;

/* The names say "pitch", "x", "y" and "size"; they are the turning speed in degrees a second, the distance from the
   centre, the angle on the circle and the first size. The spread is the most that is added or taken away. */
extern f32 g_random_burst_pitch_deg __attribute__((sda));
extern f32 g_random_burst_pitch_spread __attribute__((sda));
extern f32 g_random_burst_x_base __attribute__((sda));
extern f32 g_random_burst_x_spread __attribute__((sda));
extern f32 g_random_burst_y_base __attribute__((sda));
extern f32 g_random_burst_y_spread __attribute__((sda));
extern s32 g_random_burst_count __attribute__((sda));
extern s32 g_orbit_effect_life_min __attribute__((sda));
extern s32 g_orbit_effect_life_max __attribute__((sda));
extern f32 g_random_burst_size_table[LOOK_COUNT] __attribute__((sda));
extern f32 g_orbit_effect_radius_table[LOOK_COUNT] __attribute__((sda)); /* the second size */
extern f32 g_random_burst_size_spread_table[LOOK_COUNT] __attribute__((sda));
extern s32 g_orbit_effect_name_table[LOOK_COUNT] __attribute__((sda)); /* not a name: whether it adds */
extern char g_burst_origin_position[] __attribute__((sda));

/* adds: PARTICLE_ADDS instead of PARTICLE_BLENDS. */
extern Particle *part_create_orbiting_effect(void *center, float radius, float angle, float angle_step, float size,
                                             float size_2, s16 life, s32 color, s32 picture, s32 adds);

/* Spawns particles that circle a fixed point, with a random distance, speed and one of two looks for each. */
void part_spawn_random_burst_l18(Moby *moby)
{
    RandomBurstVars *vars = moby->pvars;
    s32 i;
    s32 look;
    f32 radius;
    f32 angle;
    f32 angle_step;
    f32 size;

    for (i = 0; i < g_random_burst_count; i++) {
        look = math_random_int_below(LOOK_COUNT);
        radius = g_random_burst_x_base + math_random_float_range(-g_random_burst_x_spread, g_random_burst_x_spread);
        angle = g_random_burst_y_base + math_random_float_range(-g_random_burst_y_spread, g_random_burst_y_spread);
        /* 0.00029088825 is a degree a second in radians a frame. */
        angle_step = -((g_random_burst_pitch_deg + math_random_float_range(-g_random_burst_pitch_spread,
                                                                           g_random_burst_pitch_spread))
                       * 0.00029088825f);
        size = g_random_burst_size_table[look] + math_random_float_range(-g_random_burst_size_spread_table[look],
                                                                         g_random_burst_size_spread_table[look]);
        part_create_orbiting_effect(g_burst_origin_position, radius, angle, angle_step, size,
                                    g_orbit_effect_radius_table[look],
                                    g_orbit_effect_life_min
                                    + math_random_int_below(g_orbit_effect_life_max - g_orbit_effect_life_min),
                                    vars->colors[look], look, g_orbit_effect_name_table[look]);
    }
}

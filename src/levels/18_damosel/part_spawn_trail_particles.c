#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "globals/trail_particle_settings.h"

extern int g_trail_particle_count_max __attribute__((sda));
extern float g_trail_position_jitter __attribute__((sda));
extern float g_trail_speed_min_l18 __attribute__((sda));
extern float g_trail_speed_max_l18 __attribute__((sda));
/* The shared particle constructor reads this complete 24-byte settings record. */
extern TrailParticleSettings g_trail_particle_settings __attribute__((sda));

/* Spawns a random number of particles (one more than a draw bounded by g_trail_particle_count_max)
   around the object's position (+0x10): each from the position jittered by
   g_trail_position_jitter and a direction from the vector at +0xC0, scaled by minus a random
   value between g_trail_speed_min_l18 and g_trail_speed_max_l18 divided by 60, with two more draws. */
void part_spawn_trail_particles(Moby *object)
{
    float position[4] __attribute__((aligned(16)));
    float direction[4] __attribute__((aligned(16)));
    int count;
    int i;

    count = math_random_int_below(g_trail_particle_count_max) + 1;
    for (i = 0; i < count; i++) {
        qcopy(position, object->position);
        vec_add_random_offset(position, g_trail_position_jitter);
        vec_scale_to_length(direction, object->rot_rows,
                      -(math_random_float_range(g_trail_speed_min_l18, g_trail_speed_max_l18) * PER_SEC(1)));
        enemy_spawn_record(position, direction, &g_trail_particle_settings, math_random_int_below(2),
                          math_random_int_range(-2, 2));
    }
}

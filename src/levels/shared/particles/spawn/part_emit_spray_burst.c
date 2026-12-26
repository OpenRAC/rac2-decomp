#include "structs/particle.h"
#include "names.h"
#include "vector_math.h"

/* KEPT: built with -fno-gcse, which holds the two constants of the random offset in registers. */

typedef int Quad __attribute__((mode(TI)));

extern void add_vectors(void *out, void *a, void *b);
extern Particle *part_spawn_ground_effect(void *position, int life, int color, int turn, int spin_speed,
                                          void *velocity, int carry, f32 end_size, f32 start_size, f32 gravity);

/* The names say "dist", "life", "left", "right" and "type"; they are speeds in units a second, sizes, two colours and
   the life in frames. */
extern f32 g_spray_burst_gravity __attribute__((sda));
extern f32 g_spray_burst_dist_min __attribute__((sda));
extern f32 g_spray_burst_dist_max __attribute__((sda));
extern f32 g_spray_burst_life_min __attribute__((sda));
extern f32 g_spray_burst_life_max __attribute__((sda));
extern int g_spray_ground_effect_left __attribute__((sda));
extern int g_spray_ground_effect_right __attribute__((sda));
extern int g_spray_ground_effect_life __attribute__((sda));

/* Throws up count pairs of sparks, 40 to 88 degrees steep: a glow and a smaller one inside it that turns the other
   way. */
void part_emit_spray_burst(f32 *position, f32 *direction, int count)
{
    f32 velocity[4] __attribute__((aligned(16)));
    f32 point[4] __attribute__((aligned(16)));
    f32 scaled[4] __attribute__((aligned(16)));
    f32 size;
    f32 pitch;
    f32 yaw;
    int spin_side;

    if (count > 0) {
        f32 per_second = 0.016666668f;
        f32 offset_min = 0.0f;
        f32 offset_max = 0.0375f;
        int left = count;

        for (; left != 0; left--) {
            f32 total[4] __attribute__((aligned(16)));

            size = math_random_float_range(g_spray_burst_life_min, g_spray_burst_life_max);
            spin_side = math_random_int_below(2);
            if (spin_side == 0) {
                spin_side--;
            }
            yaw = math_random_angle();
            pitch = math_random_float_range(0.6981318f, 1.5358899f);
            vec_build_spherical_offset(velocity,
                                       math_random_float_range(g_spray_burst_dist_min * per_second,
                                                               g_spray_burst_dist_max * per_second), yaw, pitch);
            *(Quad *)scaled = *(Quad *)direction;
            FastVecScale(scaled, direction, math_random_float_range(0.75f, 0.95f));
            /* BUG: nothing uses this sum, so direction has no effect. */
            add_vectors(total, velocity, scaled);
            qcopy(point, position);
            point[0] += math_random_signed_float_range(offset_min, offset_max);
            point[1] += math_random_signed_float_range(offset_min, offset_max);
            point[2] += math_random_signed_float_range(offset_min, offset_max);
            part_spawn_ground_effect(point, g_spray_ground_effect_life, g_spray_ground_effect_left, 0, spin_side,
                                     velocity, 0, size * 0.1f, size, g_spray_burst_gravity);
            part_spawn_ground_effect(point, g_spray_ground_effect_life, g_spray_ground_effect_right, 1, -spin_side,
                                     velocity, 0, size * 0.07f, size * 0.7f, g_spray_burst_gravity);
        }
    }
}

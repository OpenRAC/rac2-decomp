#include "common.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "vector_math.h"


extern void add_vectors(void *out, void *a, void *b);
extern Particle *part_spawn_ground_effect(void *position, int life, int color, int turn, int spin_speed,
                                          void *velocity, int carry, float end_size, float start_size,
                                          float gravity);

/* The names say "life", but the first two are sizes. The speeds are in units a second. */
extern float g_spinning_spark_min_life __attribute__((sda));
extern float g_spinning_spark_max_life __attribute__((sda));
extern float g_spinning_spark_min_speed __attribute__((sda));
extern float g_spinning_spark_max_speed __attribute__((sda));
extern int g_spinning_spark_primary_color __attribute__((sda));
extern int g_spinning_spark_secondary_color __attribute__((sda));
extern float ref_L22_003FB9B8_06 __attribute__((sda)); /* the gravity */

/* Throws up count pairs of sparks, 40 to 88 degrees steep: a glow and a smaller one inside it that turns the other
   way. */
void part_l22_emit_spark_burst(float *position, float *direction, int count)
{
    float velocity[4] __attribute__((aligned(16)));
    float point[4] __attribute__((aligned(16)));
    float scaled[4] __attribute__((aligned(16)));
    float total[4] __attribute__((aligned(16)));
    float size, yaw, pitch, speed;
    int spin_side, i;

    for (i = 0; i < count; i++) {
        size = math_random_float_range(g_spinning_spark_min_life, g_spinning_spark_max_life);
        spin_side = math_random_int_below(2);
        if (spin_side == 0) {
            spin_side--;
        }
        yaw = math_random_angle();
        pitch = math_random_float_range(0.6981318f, 1.5358899f);
        speed = math_random_float_range(g_spinning_spark_min_speed * 0.016666668f,
                                        g_spinning_spark_max_speed * 0.016666668f);
        vec_build_spherical_offset(velocity, speed, yaw, pitch);
        *(VecQuad *)scaled = *(VecQuad *)direction;
        FastVecScale(scaled, direction, math_random_float_range(0.75f, 0.95f));
        /* BUG: nothing uses this sum, so direction has no effect. */
        add_vectors(total, velocity, scaled);
        qcopy(point, position);
        point[0] += math_random_signed_float_range(0.0f, 0.0375f);
        point[1] += math_random_signed_float_range(0.0f, 0.0375f);
        point[2] += math_random_signed_float_range(0.0f, 0.0375f);
        part_spawn_ground_effect(point, 30, g_spinning_spark_primary_color, 0, spin_side, velocity, 0, size * 0.1f,
                                 size, ref_L22_003FB9B8_06);
        part_spawn_ground_effect(point, 30, g_spinning_spark_secondary_color, 1, -spin_side, velocity, 0,
                                 size * 0.07f, size * 0.7f, ref_L22_003FB9B8_06);
    }
}

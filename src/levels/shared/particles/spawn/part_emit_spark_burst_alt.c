#include "structs/particle.h"
#include "vector_math.h"

typedef int Quad __attribute__((mode(TI)));

extern void add_vectors(void *out, void *a, void *b);
extern Particle *part_spawn_ground_effect(void *position, int life, int color, int turn, int spin_speed,
                                          void *velocity, int carry, float end_size, float start_size,
                                          float gravity);

/* The names say "life", but the first two are sizes, and the "type" is the life in frames. The speeds are in units a
   second. */
extern float g_spark_burst_alt_life_min __attribute__((sda));
extern float g_spark_burst_alt_life_max __attribute__((sda));
extern float g_spark_burst_alt_speed_min __attribute__((sda));
extern float g_spark_burst_alt_speed_max __attribute__((sda));
extern int g_spark_burst_alt_long_color __attribute__((sda));
extern int g_spark_burst_alt_short_color __attribute__((sda));
extern float g_spark_burst_alt_effect_arg __attribute__((sda)); /* the gravity */
extern int g_spark_burst_alt_effect_type __attribute__((sda));

/* Throws up count pairs of sparks, 40 to 88 degrees steep: a glow and a smaller one inside it that turns the other
   way. */
void part_emit_spark_burst_alt(float *position, float *direction, int count)
{
    float velocity[4] __attribute__((aligned(16)));
    float point[4] __attribute__((aligned(16)));
    float scaled[4] __attribute__((aligned(16)));
    float total[4] __attribute__((aligned(16)));
    float size, yaw, pitch, speed;
    int spin_side, i;

    for (i = 0; i < count; i++) {
        size = math_random_float_range(g_spark_burst_alt_life_min, g_spark_burst_alt_life_max);
        spin_side = math_random_int_below(2);
        if (spin_side == 0) {
            spin_side--;
        }
        yaw = math_random_angle();
        pitch = math_random_float_range(0.6981318f, 1.5358899f);
        speed = math_random_float_range(g_spark_burst_alt_speed_min * 0.016666668f,
                                        g_spark_burst_alt_speed_max * 0.016666668f);
        vec_build_spherical_offset(velocity, speed, yaw, pitch);
        *(Quad *)scaled = *(Quad *)direction;
        FastVecScale(scaled, direction, math_random_float_range(0.75f, 0.95f));
        /* BUG: nothing uses this sum, so direction has no effect. */
        add_vectors(total, velocity, scaled);
        qcopy(point, position);
        point[0] += math_random_signed_float_range(0.0f, 0.0375f);
        point[1] += math_random_signed_float_range(0.0f, 0.0375f);
        point[2] += math_random_signed_float_range(0.0f, 0.0375f);
        part_spawn_ground_effect(point, g_spark_burst_alt_effect_type, g_spark_burst_alt_long_color, 0, spin_side,
                                 velocity, 0, size * 0.1f, size, g_spark_burst_alt_effect_arg);
        part_spawn_ground_effect(point, g_spark_burst_alt_effect_type, g_spark_burst_alt_short_color, 1,
                                 -spin_side, velocity, 0, size * 0.05f, size * 0.5f, g_spark_burst_alt_effect_arg);
    }
}

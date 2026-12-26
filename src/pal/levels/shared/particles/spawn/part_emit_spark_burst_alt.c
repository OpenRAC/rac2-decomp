#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/gameplay.h"
/* part_emit_spark_burst_alt_pal, the PAL copy of part_emit_spark_burst_alt: the same C, where 0.016666668f becomes
   0.020000001f and the second argument of both part_spawn_ground_effect calls gets the 50 Hz scale. */
#include "structs/vector.h"
extern void *part_spawn_ground_effect(void *,int,int,int,int,void *,int,float,float,float);
extern float g_spark_burst_alt_life_min __attribute__((sda));
extern float g_spark_burst_alt_life_max __attribute__((sda));
extern float g_spark_burst_alt_speed_min __attribute__((sda));
extern float g_spark_burst_alt_speed_max __attribute__((sda));
extern int g_spark_burst_alt_long_color __attribute__((sda));
extern int g_spark_burst_alt_short_color __attribute__((sda));
extern float g_spark_burst_alt_gravity __attribute__((sda));
extern int g_spark_burst_alt_life __attribute__((sda));
/* Emits two ground-effect particles for each randomly perturbed point of a spark burst (PAL: 50 Hz timings). */
void part_emit_spark_burst_alt_pal(float *position, float *direction, int count) {
    float velocity[4] __attribute__((aligned(16)));
    float point[4] __attribute__((aligned(16)));
    float scaled[4] __attribute__((aligned(16)));
    float difference[4] __attribute__((aligned(16)));
    float life, yaw, tilt, speed;
    int sign, remaining;
    for (remaining = 0; remaining < count; remaining++) {
        life = math_random_float_range(g_spark_burst_alt_life_min, g_spark_burst_alt_life_max);
        sign = math_random_int_below(2);
        if (sign == 0) sign--;
        yaw = math_random_angle();
        tilt = math_random_float_range(DEG(40), DEG(88));
        speed = math_random_float_range(g_spark_burst_alt_speed_min * PAL_SPEED(PER_SEC(1)), g_spark_burst_alt_speed_max * PAL_SPEED(PER_SEC(1)));
        vec_build_spherical_offset(velocity, speed, yaw, tilt);
        vec_copy(scaled, direction);
        FastVecScale(scaled, direction, math_random_float_range(0.75f, 0.95f));
        add_vectors(difference, velocity, scaled);
        qcopy(point, position);
        point[0] += math_random_signed_float_range(0.0f, 0.0375f);
        point[1] += math_random_signed_float_range(0.0f, 0.0375f);
        point[2] += math_random_signed_float_range(0.0f, 0.0375f);
        part_spawn_ground_effect(point, PAL_FRAMES(g_spark_burst_alt_life), g_spark_burst_alt_long_color, 0, sign, velocity, 0, life * 0.1f, life, g_spark_burst_alt_gravity);
        part_spawn_ground_effect(point, PAL_FRAMES(g_spark_burst_alt_life), g_spark_burst_alt_short_color, 1, -sign, velocity, 0, life * 0.05f, life * 0.5f, g_spark_burst_alt_gravity);
    }
}

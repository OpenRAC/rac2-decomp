#include "common.h"
#include "pal_units.h"

#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
extern f32 g_ring_spark_outward_speed_min __attribute__((sda));
extern f32 g_ring_spark_outward_speed_max __attribute__((sda));
extern f32 g_ring_spark_up_speed_min __attribute__((sda));
extern f32 g_ring_spark_up_speed_max __attribute__((sda));
extern s32 g_ring_spark_record __attribute__((sda));

/* Spawns count sparks around a point in a ring, each with a random speed and spin (PAL: 50 Hz speeds). */
void part_spawn_ring_of_sparks_l18_pal(void *position, s32 count) {
    f32 radial_speed;
    f32 angle_step;
    f32 angle;
    s32 random_bit;
    s32 remaining;
    s32 random_offset;
    Vec3f velocity;

    angle_step = (2 * PI) / IntToFloat(count);
    angle = math_random_float_range(-PI, PI);
    if (count > 0) {
        remaining = count;
        do {
            remaining -= 1;
            radial_speed = math_random_float_range(g_ring_spark_outward_speed_min, g_ring_spark_outward_speed_max) * PAL_SPEED(PER_SEC(1));
            velocity.x = radial_speed * FastCos(angle);
            velocity.y = radial_speed * FastSin(angle);
            velocity.z = math_random_float_range(g_ring_spark_up_speed_min, g_ring_spark_up_speed_max) * PAL_SPEED(PER_SEC(1));
            random_bit = math_random_int_below(2);
            random_offset = math_random_int_range(-2, 2);
            enemy_spawn_record(position, &velocity, &g_ring_spark_record, random_bit, random_offset);
            angle = FastAddRotations(angle, angle_step);
        } while (remaining != 0);
    }
}

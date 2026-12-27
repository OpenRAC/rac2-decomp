#include "common.h"
#include "structs/hero.h"
#include "pal_units.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/moby.h"

extern char *part_spawn_drifting_2_pal(void *a, void *b, s32 c);
extern f32 g_spark_burst_scale __attribute__((sda));
extern f32 g_spark_burst_saved_value __attribute__((sda));

/* Runs the object's own 200 steps: each step advances the shared record's third
   float, then the three angles are computed and handed to the shared passes. */
/* Throws 200 sparks out of the object in random directions. */
void part_spawn_spark_burst_l07_pal(u8 *moby)
{
    f32 spark_velocity[4];
    f32 spark_pos[4];
    s32 i;
    f32 random_speed;
    f32 random_y;
    f32 random_x;

    g_spark_burst_saved_value = g_spark_burst_scale;
    g_spark_burst_scale = 0.99f;
    for (i = 0xC7; i >= 0; i--) {
        vec_random_direction(spark_pos, 0.020000001f, PAL_SPEED(PER_SEC(14)));
        spark_pos[2] = math_fabs(spark_pos[2]) + 0.10000001f;
        random_x = math_random_float_range(-5.0f, 5.0f);
        random_y = math_random_float_range(-5.0f, 5.0f);
        random_speed = math_random_float_range(10.0f, 25.0f);
        vec_local_offset_to_world(moby, spark_velocity, random_x, random_y, random_speed);
        part_spawn_drifting_2_pal(spark_velocity, spark_pos, 0x190);
    }
}

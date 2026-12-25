#include "structs/particle.h"
#include "structs/moby.h"
#include "vector_math.h"

/* The sparks come in two kinds; each table has a value for each kind. */
extern f32 g_spark_side_float_params[2] __attribute__((sda)); /* the sizes */
extern s32 g_spark_side_color_params[2] __attribute__((sda));
extern s32 g_spark_side_count_ranges[4] __attribute__((sda)); /* the least and most frames that they live */
extern f32 g_spark_spawn_chance __attribute__((sda)); /* of the second kind, 0 to 1 */
extern f32 g_spark_side_offsets[2][4] __attribute__((sda)); /* the two sides, as the moby sees them */

extern Particle *part_spawn_hero_relative(void *position, void *velocity, int color, int life, int spin,
                                          int follows_hero, float size);

/* Spawns a spark at one of the two sides of a moby that flies to the other side in its life. */
void part_spawn_spark_side(Moby *moby)
{
    f32 position[4] __attribute__((aligned(16)));
    f32 velocity[4] __attribute__((aligned(16)));
    s32 side;
    s32 kind;
    s32 life;

    side = math_random_int_below(2);
    kind = 1;
    if (!(math_random_float_range(0.0f, 1.0f) < g_spark_spawn_chance)) {
        kind = 0;
    }
    life = math_random_int_range(g_spark_side_count_ranges[kind * 2], g_spark_side_count_ranges[kind * 2 + 1]);
    matrix_mul_vec3(position, g_spark_side_offsets[side], moby->rot_rows);
    FastVecAdd(position, position, moby->position);
    FastVecSub(velocity, g_spark_side_offsets[(side + 1) & 1], g_spark_side_offsets[side]);
    matrix_mul_vec3(velocity, velocity, moby->rot_rows);
    FastVecScale(velocity, velocity, 1.0f / IntToFloat(life));
    {
        s32 *color = &g_spark_side_color_params[kind];
        f32 *size = &g_spark_side_float_params[kind];

        part_spawn_hero_relative(position, velocity, *color, life & 0xFF, math_random_int_below(255) & 0xFF, 0, *size);
    }
}

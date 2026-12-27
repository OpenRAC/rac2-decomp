#include "common.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "structs/moby.h"
/* part_spawn_spark_side_pal, the PAL copy of part_spawn_spark_side: the same C, where the particle count
   n gets the 50 Hz scale. Built with -g: the line label before the div.s gives retail's two nops. */

extern f32 g_spark_side_float_params[2] __attribute__((sda));
extern s32 g_spark_side_color_params[2] __attribute__((sda));
extern s32 g_spark_side_count_ranges[4] __attribute__((sda));
extern f32 g_spark_spawn_chance __attribute__((sda));
extern f32 g_spark_side_offsets[2][4] __attribute__((sda));

extern void *part_spawn_hero_relative(void *, void *, int, int, int, int, float);

/* Spawns a burst of sparks from a random side of the object (PAL: particle count scaled for
 * 50 Hz). */
void part_spawn_spark_side_pal(Moby *moby) {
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
    life = PAL_FRAMES(math_random_int_range(g_spark_side_count_ranges[kind * 2], g_spark_side_count_ranges[kind * 2 + 1]));
    matrix_mul_vec3(position, g_spark_side_offsets[side], moby->rot_rows[0]);
    FastVecAdd(position, position, moby->position);
    FastVecSub(velocity, g_spark_side_offsets[(side + 1) & 1], g_spark_side_offsets[side]);
    matrix_mul_vec3(velocity, velocity, moby->rot_rows[0]);
    FastVecScale(velocity, velocity, 1.0f / IntToFloat(life));
    {
        s32 *color = &g_spark_side_color_params[kind];
        f32 *fp = &g_spark_side_float_params[kind];
        part_spawn_hero_relative(position, velocity, *color, life & 0xFF, math_random_int_below(0xFF) & 0xFF, 0, *fp);
    }
}

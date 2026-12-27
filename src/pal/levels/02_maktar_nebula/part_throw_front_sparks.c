#include "common.h"
#include "structs/moby.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "structs/vector.h"
#include "vector_math.h"


/* The effect's tuning, four resident tables copied onto the stack: the spread and fall speed of
   the sparks, the two sizes, the two colours and the two byte ranges of the kind. */
typedef struct { float f[4]; } SparkRange;
typedef struct { float f[2]; } SparkSizes;
typedef struct { int i[2]; } SparkColours;
typedef struct { u8 b[4]; } SparkKinds;
extern SparkRange g_spark_range_2_l02;
extern SparkSizes g_spark_sizes;
extern SparkColours g_spark_colours;
extern SparkKinds g_spark_kinds;
extern void *part_spawn_hero_relative(void *, void *, int, int, int, int, float);

/* part_throw_front_sparks_pal, the PAL copy of part_throw_front_sparks: the same C, where the per-frame
   0.016666668f becomes 0.020000001f and the spark kind is scaled to 50 Hz. */
void part_throw_front_sparks_pal(Moby *moby) {
    SparkRange range = g_spark_range_2_l02;
    SparkSizes sizes = g_spark_sizes;
    SparkColours colours = g_spark_colours;
    SparkKinds kinds = g_spark_kinds;
    float velocity[4];
    float front[4];
    float spot[4];

    *(VecQuad *)front = 0;
    front[2] = 1.5f;
    matrix_mul_vec3(front, front, moby->rot_rows[0]);
    FastVecAdd(front, front, moby->position);
    vec_random_direction(velocity, range.f[0] * PAL_SPEED(PER_SEC(1)), range.f[1] * PAL_SPEED(PER_SEC(1)));
    part_spawn_hero_relative(front, velocity, colours.i[0],
                  (u8)(PAL_FRAMES(math_random_int_range(kinds.b[0], kinds.b[1]))),
                  (u8)math_random_int_below(0xFF), 0, sizes.f[0]);
    vec_clear_128(velocity);
    vec_random_direction(spot, 0.0f, 1.5f);
    FastVecAdd(spot, spot, front);
    velocity[2] = -(math_random_float_range(range.f[2], range.f[3]) * PAL_SPEED(PER_SEC(1)));
    part_spawn_hero_relative(spot, velocity, colours.i[1],
                  (u8)(PAL_FRAMES(math_random_int_range(kinds.b[2], kinds.b[3]))),
                  (u8)math_random_int_below(0xFF), 0, sizes.f[1]);
}

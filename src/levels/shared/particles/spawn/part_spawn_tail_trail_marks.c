/* KEPT: the qcopy options keep retail's 16-byte copies (config/cflags.txt). */
#include "structs/particle.h"
#include "structs/moby.h"
#include "structs/particles/owner_following_spark.h"
#include "vector_math.h"

typedef int TI128 __attribute__((mode(TI)));
typedef union {
    TI128 q;
    f32 f[4];
    s32 w[4];
} VecQuad;

/* What the sparks of each mark share: each is a SparkDef. KEPT: s32, as the object holds a size of 4 for them. */
extern s32 g_tail_trail_mark_first_params __attribute__((sda));
extern s32 g_tail_trail_mark_second_params __attribute__((sda));
extern s32 g_tail_trail_mark_third_params __attribute__((sda));

extern Particle *part_spawn_object_relative_particle(Moby *owner, void *position, void *velocity, SparkDef *def,
                                                     s32 adds);

/* Spawns three sparks at the tail of a moby that fly off backwards. */
void part_l05_spawn_tail_trail_marks(Moby *moby)
{
    VecQuad offset, velocity, tail, mark1, mark2, mark3;
    float speed_factor;

    offset.q = 0;
    offset.f[0] = -0.503f;
    offset.f[3] = 1.0f;
    velocity.q = 0;
    matrix_mul_vec3(&tail, &offset, moby->rot_rows);
    FastVecAdd(&tail, &tail, moby->position);
    speed_factor = 0.4f;
    tail.w[3] = 0;
    qcopy(&mark1, &tail);
    qcopy(&mark2, &tail);
    qcopy(&mark3, &tail);
    vec_add_random_offset(&tail, 0.1f); /* nothing uses it any more */
    vec_add_random_offset(&mark1, 0.1f);
    vec_add_random_offset(&mark2, 0.1f);
    vec_add_random_offset(&mark3, 0.1f);
    velocity.f[0] = -(math_random_float_range(30.0f, 40.0f) * (1.0f / 60.0f)) * speed_factor;
    part_spawn_object_relative_particle(moby, &mark1, &velocity, (SparkDef *)&g_tail_trail_mark_first_params, 1);
    velocity.f[0] = -(math_random_float_range(30.0f, 40.0f) * (1.0f / 60.0f)) * speed_factor;
    part_spawn_object_relative_particle(moby, &mark2, &velocity, (SparkDef *)&g_tail_trail_mark_second_params, 1);
    velocity.f[0] = -(math_random_float_range(30.0f, 40.0f) * (1.0f / 60.0f)) * speed_factor;
    part_spawn_object_relative_particle(moby, &mark3, &velocity, (SparkDef *)&g_tail_trail_mark_third_params, 1);
}

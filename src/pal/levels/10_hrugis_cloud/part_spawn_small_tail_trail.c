#include "common.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/particles.h"

#include "structs/vector.h"
extern s32 g_small_tail_particle_first __attribute__((sda));
extern s32 g_small_tail_particle_second __attribute__((sda));
extern s32 g_small_tail_particle_third __attribute__((sda));

/* Spawns three trail marks at the object's tail. */
void part_spawn_small_tail_trail_pal(Moby *obj)
{
    Vec4 dir, drift, tail, mark1, mark2, mark3;
    float drift_scale;

    dir.q = 0;
    dir.f[0] = -0.45f;
    dir.f[2] = 0.25f;
    dir.f[3] = 1.0f;
    drift.q = 0;
    matrix_mul_vec3(&tail, &dir, obj->rot_rows);
    FastVecAdd(&tail, &tail, obj->position);
    drift_scale = 0.5f;
    tail.i[3] = 0;
    qcopy(&mark1, &tail);
    qcopy(&mark2, &tail);
    qcopy(&mark3, &tail);
    vec_add_random_offset(&tail, 0.1f);
    vec_add_random_offset(&mark1, 0.1f);
    vec_add_random_offset(&mark2, 0.1f);
    vec_add_random_offset(&mark3, 0.1f);
    drift.f[0] = -(math_random_float_range(30.0f, 40.0f) * PAL_SPEED(PER_SEC(1))) * drift_scale;
    part_spawn_object_relative_particle(obj, &mark1, &drift, &g_small_tail_particle_first, 1);
    drift.f[0] = -(math_random_float_range(30.0f, 40.0f) * PAL_SPEED(PER_SEC(1))) * drift_scale;
    part_spawn_object_relative_particle(obj, &mark2, &drift, &g_small_tail_particle_second, 1);
    drift.f[0] = -(math_random_float_range(30.0f, 40.0f) * PAL_SPEED(PER_SEC(1))) * drift_scale;
    part_spawn_object_relative_particle(obj, &mark3, &drift, &g_small_tail_particle_third, 1);
}

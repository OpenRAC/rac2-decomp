#include "common.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/particles.h"

#include "structs/vector.h"
extern s32 g_tail_mark_a1_params __attribute__((sda));
extern s32 g_tail_mark_a2_params __attribute__((sda));
extern s32 g_tail_mark_a3_params __attribute__((sda));

extern s32 g_mark_particle_params_a __attribute__((sda));
extern s32 g_mark_particle_params_b __attribute__((sda));
extern s32 g_mark_particle_params_c __attribute__((sda));

/* Spawns three trail marks at the object's tail: copies the aimed vector three times, shrinks each and releases it with a random sideways drift. */
void tail_trail_spawn_marks_a_pal(Moby *moby)
{
    Vec4 dir, drift, tail, mark1, mark2, mark3;
    float sideways_scale;

    dir.q = 0;
    dir.f[0] = -0.31f;
    dir.f[3] = 1.0f;
    drift.q = 0;
    matrix_mul_vec3(&tail, &dir, moby->rot_rows);
    FastVecAdd(&tail, &tail, moby->position);
    sideways_scale = 0.4f;
    tail.i[3] = 0;
    qcopy(&mark1, &tail);
    qcopy(&mark2, &tail);
    qcopy(&mark3, &tail);
    vec_add_random_offset(&tail, 0.1f);
    vec_add_random_offset(&mark1, 0.1f);
    vec_add_random_offset(&mark2, 0.1f);
    vec_add_random_offset(&mark3, 0.1f);
    drift.f[0] = -(math_random_float_range(30.0f, 40.0f) * PAL_SPEED(PER_SEC(1))) * sideways_scale;
    part_spawn_object_relative_particle(moby, &mark1, &drift, &g_mark_particle_params_a, 1);
    drift.f[0] = -(math_random_float_range(30.0f, 40.0f) * PAL_SPEED(PER_SEC(1))) * sideways_scale;
    part_spawn_object_relative_particle(moby, &mark2, &drift, &g_mark_particle_params_b, 1);
    drift.f[0] = -(math_random_float_range(30.0f, 40.0f) * PAL_SPEED(PER_SEC(1))) * sideways_scale;
    part_spawn_object_relative_particle(moby, &mark3, &drift, &g_mark_particle_params_c, 1);
}

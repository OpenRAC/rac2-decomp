#include "common.h"
#include "game/particles.h"
#include "vector_math.h"

#include "structs/moby.h"
#include "structs/vector.h"
extern s32 g_tail_marks_particle_first __attribute__((sda));
extern s32 g_tail_marks_particle_second __attribute__((sda));
extern s32 g_tail_marks_particle_third __attribute__((sda));

/* Spawns three trail marks at the object's tail. */
void part_spawn_tail_trail_marks_l10_pal(Moby *moby)
{
    Vec4 offset, velocity, tail, mark1, mark2, mark3, near_offset;
    float speed_factor;

    offset.q = 0;
    offset.f[0] = -0.6f;
    offset.f[2] = 0.26f;
    offset.f[3] = 1.0f;
    velocity.q = 0;
    speed_factor = 0.5f;
    if (moby->state == 1) {
        near_offset.q = 0;
        near_offset.f[0] = -0.15f;
        near_offset.f[2] = 0.06f;
        near_offset.f[3] = 1.0f;
        qcopy(&offset, &near_offset);
    }
    matrix_mul_vec3(&tail, &offset, moby->rot_rows);
    FastVecAdd(&tail, &tail, moby->position);
    tail.i[3] = 0;
    qcopy(&mark1, &tail);
    qcopy(&mark2, &tail);
    qcopy(&mark3, &tail);
    vec_add_random_offset(&tail, 0.1f);
    vec_add_random_offset(&mark1, 0.1f);
    vec_add_random_offset(&mark2, 0.1f);
    vec_add_random_offset(&mark3, 0.1f);
    velocity.f[0] = -(math_random_float_range(30.0f, 40.0f) * 0.020000001f) * speed_factor;
    part_spawn_object_relative_particle(moby, &mark1, &velocity, &g_tail_marks_particle_first, 1);
    velocity.f[0] = -(math_random_float_range(30.0f, 40.0f) * 0.020000001f) * speed_factor;
    part_spawn_object_relative_particle(moby, &mark2, &velocity, &g_tail_marks_particle_second, 1);
    velocity.f[0] = -(math_random_float_range(30.0f, 40.0f) * 0.020000001f) * speed_factor;
    part_spawn_object_relative_particle(moby, &mark3, &velocity, &g_tail_marks_particle_third, 1);
}

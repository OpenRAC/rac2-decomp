#include "common.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/particles.h"

extern char g_tail_trail_particle_a __attribute__((sda));
extern char g_tail_trail_particle_b __attribute__((sda));
extern char g_tail_trail_particle_c __attribute__((sda));

/* Builds a unit vector pointing back along the object's -0.8 axis, rotated into the world, then
   fires three bursts, one from each of three copies of it, each with a random upward kick
   in the second vector's first word. */
void tail_trail_spawn_burst_pal(Moby *object)
{
    float dir[4];
    float drift[4];
    float tail[4];
    float mark1[4];
    float mark2[4];
    float mark3[4];
    float rand_speed;
    float half;

    *(VecQuad *)dir = 0;
    *(VecQuad *)drift = 0;
    dir[0] = -0.8f;
    dir[3] = 1.0f;
    matrix_mul_vec3(tail, dir, object->rot_rows);
    half = 0.5f;
    FastVecAdd(tail, tail, object->position);
    tail[3] = 0.0f;
    vec_copy(mark1, tail);
    vec_copy(mark2, tail);
    vec_copy(mark3, tail);
    vec_add_random_offset(tail, 0.1f);
    vec_add_random_offset(mark1, 0.1f);
    vec_add_random_offset(mark2, 0.1f);
    vec_add_random_offset(mark3, 0.1f);
    rand_speed = math_random_float_range(7.5f, 10.0f);
    drift[0] = -(rand_speed * PAL_SPEED(PER_SEC(1))) * half;
    part_spawn_object_relative_particle(object, mark1, drift, &g_tail_trail_particle_a, 1);
    rand_speed = math_random_float_range(7.5f, 10.0f);
    drift[0] = -(rand_speed * PAL_SPEED(PER_SEC(1))) * half;
    part_spawn_object_relative_particle(object, mark2, drift, &g_tail_trail_particle_b, 1);
    rand_speed = math_random_float_range(7.5f, 10.0f);
    drift[0] = -(rand_speed * PAL_SPEED(PER_SEC(1))) * half;
    part_spawn_object_relative_particle(object, mark3, drift, &g_tail_trail_particle_c, 1);
}

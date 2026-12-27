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
    float local_offset[4];
    float velocity[4];
    float origin[4];
    float spawn_a[4];
    float spawn_b[4];
    float spawn_c[4];
    float speed;
    float half;

    *(VecQuad *)local_offset = 0;
    *(VecQuad *)velocity = 0;
    local_offset[0] = -0.8f;
    local_offset[3] = 1.0f;
    matrix_mul_vec3(origin, local_offset, object->rot_rows);
    half = 0.5f;
    FastVecAdd(origin, origin, object->position);
    origin[3] = 0.0f;
    vec_copy(spawn_a, origin);
    vec_copy(spawn_b, origin);
    vec_copy(spawn_c, origin);
    vec_add_random_offset(origin, 0.1f);
    vec_add_random_offset(spawn_a, 0.1f);
    vec_add_random_offset(spawn_b, 0.1f);
    vec_add_random_offset(spawn_c, 0.1f);
    speed = math_random_float_range(7.5f, 10.0f);
    velocity[0] = -(speed * PAL_SPEED(PER_SEC(1))) * half;
    part_spawn_object_relative_particle(object, spawn_a, velocity, &g_tail_trail_particle_a, 1);
    speed = math_random_float_range(7.5f, 10.0f);
    velocity[0] = -(speed * PAL_SPEED(PER_SEC(1))) * half;
    part_spawn_object_relative_particle(object, spawn_b, velocity, &g_tail_trail_particle_b, 1);
    speed = math_random_float_range(7.5f, 10.0f);
    velocity[0] = -(speed * PAL_SPEED(PER_SEC(1))) * half;
    part_spawn_object_relative_particle(object, spawn_c, velocity, &g_tail_trail_particle_c, 1);
}

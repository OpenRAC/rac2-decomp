#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"


extern char g_tail_trail_particle_a __attribute__((sda));
extern char g_tail_trail_particle_b __attribute__((sda));
extern char g_tail_trail_particle_c __attribute__((sda));

extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void vec_add_random_offset(void *, float);
extern float math_random_float_range(float, float);
extern void *part_spawn_object_relative_particle(char *, void *, void *, void *, int);

/* Takes a point 0.8 units behind the object (along its own axes), makes three copies with small
   random offsets and spawns one particle of each of three kinds from them, each with a random
   negative speed in the first velocity component. */
void tail_trail_spawn_burst(Moby *object)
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
    *(VecQuad *)spawn_a = *(VecQuad *)origin;
    *(VecQuad *)spawn_b = *(VecQuad *)origin;
    *(VecQuad *)spawn_c = *(VecQuad *)origin;
    vec_add_random_offset(origin, 0.1f);
    vec_add_random_offset(spawn_a, 0.1f);
    vec_add_random_offset(spawn_b, 0.1f);
    vec_add_random_offset(spawn_c, 0.1f);
    speed = math_random_float_range(7.5f, 10.0f);
    velocity[0] = -(speed * 0.016666668f) * half;
    part_spawn_object_relative_particle(object, spawn_a, velocity, &g_tail_trail_particle_a, 1);
    speed = math_random_float_range(7.5f, 10.0f);
    velocity[0] = -(speed * 0.016666668f) * half;
    part_spawn_object_relative_particle(object, spawn_b, velocity, &g_tail_trail_particle_b, 1);
    speed = math_random_float_range(7.5f, 10.0f);
    velocity[0] = -(speed * 0.016666668f) * half;
    part_spawn_object_relative_particle(object, spawn_c, velocity, &g_tail_trail_particle_c, 1);
}

#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"


extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void vec_add_random_offset(void *, float);
extern float math_random_float_range(float, float);
extern void *part_spawn_object_relative_particle(void *, void *, void *, void *, int);
extern float g_particle_params_first[] SDATA(D_L05_001AFC60);
extern float g_particle_params_second[] SDATA(D_L05_001AFC70);
extern float g_particle_params_third[] SDATA(D_L05_001AFC80);

/* For each of two points in the object's frame, either side of it in Y, makes three copies of the
   point and passes each to func_L00_0033C0D0 with a random speed. */
/* Leaves exhaust trail marks at two points on either side of the object. */
void space_draw_exhaust_trails(Moby *moby)
{
    float offset_a[4] __attribute__((aligned(16)));
    float velocity[4] __attribute__((aligned(16)));
    float point[4] __attribute__((aligned(16)));
    float point_1[4] __attribute__((aligned(16)));
    float point_2[4] __attribute__((aligned(16)));
    float point_3[4] __attribute__((aligned(16)));
    float offset_b[4] __attribute__((aligned(16)));
    float speed_scale;
    float y;

    *(VecQuad *)offset_a = 0;
    offset_a[0] = -0.21f;
    offset_a[1] = 0.061f;
    *(VecQuad *)velocity = 0;
    offset_a[2] = 0.045f;
    offset_a[3] = 1.0f;
    matrix_mul_vec3(point, offset_a, moby->rot_rows);
    speed_scale = 0.4f;
    FastVecAdd(point, point, moby->position);
    point[3] = 0;
    qcopy(point_1, point);
    qcopy(point_2, point);
    qcopy(point_3, point);
    vec_add_random_offset(point, 0.1f);
    vec_add_random_offset(point_1, 0.1f);
    vec_add_random_offset(point_2, 0.1f);
    vec_add_random_offset(point_3, 0.1f);
    velocity[0] = -(math_random_float_range(30.0f, 40.0f) * (1.0f / 60.0f)) * speed_scale;
    part_spawn_object_relative_particle(moby, point_1, velocity, g_particle_params_first, 1);
    velocity[0] = -(math_random_float_range(30.0f, 40.0f) * (1.0f / 60.0f)) * speed_scale;
    part_spawn_object_relative_particle(moby, point_2, velocity, g_particle_params_second, 1);
    velocity[0] = -(math_random_float_range(30.0f, 40.0f) * (1.0f / 60.0f)) * speed_scale;
    part_spawn_object_relative_particle(moby, point_3, velocity, g_particle_params_third, 1);
    y = -0.061f;
    *(VecQuad *)offset_b = 0;
    offset_b[0] = -0.21f;
    offset_b[1] = y;
    offset_b[2] = 0.045f;
    offset_b[3] = 1.0f;
    matrix_mul_vec3(point, offset_b, moby->rot_rows);
    FastVecAdd(point, point, moby->position);
    point[3] = 0;
    qcopy(point_1, point);
    qcopy(point_2, point);
    qcopy(point_3, point);
    vec_add_random_offset(point, 0.1f);
    vec_add_random_offset(point_1, 0.1f);
    vec_add_random_offset(point_2, 0.1f);
    vec_add_random_offset(point_3, 0.1f);
    velocity[0] = -(math_random_float_range(30.0f, 40.0f) * (1.0f / 60.0f)) * speed_scale;
    part_spawn_object_relative_particle(moby, point_1, velocity, g_particle_params_first, 1);
    velocity[0] = -(math_random_float_range(30.0f, 40.0f) * (1.0f / 60.0f)) * speed_scale;
    part_spawn_object_relative_particle(moby, point_2, velocity, g_particle_params_second, 1);
    velocity[0] = -(math_random_float_range(30.0f, 40.0f) * (1.0f / 60.0f)) * speed_scale;
    part_spawn_object_relative_particle(moby, point_3, velocity, g_particle_params_third, 1);
}

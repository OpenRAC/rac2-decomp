/* KEPT: built with -G16 and the qcopy and zero options (config/cflags.txt): retail reaches the two records as small
   data. */
#include "structs/moby.h"
#include "structs/particles/owner_following_spark.h"
#include "vector_math.h"

typedef int Quad __attribute__((mode(TI)));
typedef union {
    Quad q;
    float f[4];
} Vector;

extern float g_twin_puff_height_offset_b __attribute__((sda));
extern float g_twin_puff_direction_length __attribute__((sda));
extern float g_twin_puff_speed_b_min __attribute__((sda));
extern float g_twin_puff_speed_b_max __attribute__((sda));
extern float g_twin_puff_height_offset_a __attribute__((sda));
extern float g_twin_puff_origin_offset __attribute__((sda));
extern float g_twin_puff_speed_a_min __attribute__((sda));
extern float g_twin_puff_speed_a_max __attribute__((sda));
extern SparkDef g_twin_puff_params_b __attribute__((sda));
extern SparkDef g_twin_puff_params_a __attribute__((sda));
extern char g_camera_l02_position[];
extern void *part_spawn_object_relative_particle(Moby *owner, void *position, void *velocity, void *def, int adds);

/* Spawns two small puffs near the moby that drift slowly upwards, the first one a little towards the camera. */
void part_spawn_twin_puffs(Moby *moby)
{
    Vector velocity, position, to_camera;
    int adds;

    velocity.q = 0;
    position.q = *(Quad *)moby->position;
    position.f[2] += g_twin_puff_height_offset_b;
    FastVecSub(&to_camera, g_camera_l02_position, &position);
    to_camera.f[2] = 0.0f;
    vec_scale_to_length(&to_camera, &to_camera, g_twin_puff_direction_length);
    FastVecAdd(&position, &position, &to_camera);
    velocity.f[2] = math_random_float_range(g_twin_puff_speed_b_min, g_twin_puff_speed_b_max)
                    * 0.016666668f; /* 1 / 60 */
    adds = math_random_int_below(2);
    part_spawn_object_relative_particle(moby, &position, &velocity, &g_twin_puff_params_b, adds);
    position.q = *(Quad *)moby->position;
    position.f[2] += g_twin_puff_height_offset_a;
    vec_add_random_offset(position.f, g_twin_puff_origin_offset);
    velocity.f[2] = math_random_float_range(g_twin_puff_speed_a_min, g_twin_puff_speed_a_max) * 0.016666668f;
    adds = math_random_int_below(2);
    part_spawn_object_relative_particle(moby, &position, &velocity, &g_twin_puff_params_a, adds);
}

#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/particles.h"
#include "vector_math.h"
#include "structs/particles/owner_following_spark.h"

extern float g_twin_puff_height_offset_b __attribute__((sda)),g_twin_puff_direction_length __attribute__((sda));
extern float g_twin_puff_speed_b_min __attribute__((sda)),g_twin_puff_speed_b_max __attribute__((sda));
extern float g_twin_puff_height_offset_a __attribute__((sda)),g_twin_puff_origin_offset __attribute__((sda));
extern float g_twin_puff_speed_a_min __attribute__((sda)),g_twin_puff_speed_a_max __attribute__((sda));
extern SparkDef g_twin_puff_params_b __attribute__((sda)),g_twin_puff_params_a __attribute__((sda));
extern CameraSystem g_camera_l02;

/* The child consumes five GPR inputs and deliberately returns a pointer. */
void part_spawn_twin_puffs_pal(Moby *object) {
    Vec4 velocity,origin,direction;
    int variant;
    velocity.q=0;
    origin.q=*(VecQuad *)object->position;
    origin.f[2]+=g_twin_puff_height_offset_b;
    FastVecSub(&direction,(char *)g_camera_l02.pos,&origin);
    direction.f[2]=0.0f;
    vec_scale_to_length(&direction,&direction,g_twin_puff_direction_length);
    FastVecAdd(&origin,&origin,&direction);
    velocity.f[2]=math_random_float_range(g_twin_puff_speed_b_min,g_twin_puff_speed_b_max)*PAL_SPEED(0.016666668f);
    variant=math_random_int_below(2);
    part_spawn_object_relative_particle(object,&origin,&velocity,&g_twin_puff_params_b,variant);
    origin.q=*(VecQuad *)object->position;
    origin.f[2]+=g_twin_puff_height_offset_a;
    vec_add_random_offset(origin.f,g_twin_puff_origin_offset);
    velocity.f[2]=math_random_float_range(g_twin_puff_speed_a_min,g_twin_puff_speed_a_max)*PAL_SPEED(PER_SEC(1));
    variant=math_random_int_below(2);
    part_spawn_object_relative_particle(object,&origin,&velocity,&g_twin_puff_params_a,variant);
}

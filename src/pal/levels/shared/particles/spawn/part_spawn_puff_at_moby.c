#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "structs/particles/keyframes.h"

extern int g_puff_skip_chance __attribute__((sda));
extern float g_puff_height_offset __attribute__((sda)),g_puff_direction_length __attribute__((sda));
extern float g_puff_origin_jitter __attribute__((sda)),g_puff_speed_min __attribute__((sda)),g_puff_speed_max __attribute__((sda));
extern ParticleKeyframes g_puff_spawn_record __attribute__((sda));
extern CameraSystem g_camera_l02;

/* Sometimes spawns a smoke puff in front of the object, towards the camera (PAL: 50 Hz speed). */
void part_spawn_puff_at_moby_pal(char *object) {
    Vec4 velocity,position,to_camera;
    float speed;
    int adds;
    if (math_random_int_below(g_puff_skip_chance)) return;
    velocity.q=0;
    vec_clear_128(&position.q);
    FastVecAdd(&position,&position,object+0x10);
    position.f[3]=0.0f;
    position.f[2]+=g_puff_height_offset;
    FastVecSub(&to_camera,(char *)g_camera_l02.pos,&position);
    to_camera.f[2]=0.0f;
    vec_scale_to_length(&to_camera,&to_camera,g_puff_direction_length);
    FastVecAdd(&position,&position,&to_camera);
    vec_add_random_offset(position.f,g_puff_origin_jitter);
    speed=math_random_float_range(g_puff_speed_min,g_puff_speed_max);
    velocity.f[2]=speed*PAL_SPEED(PER_SEC(1));
    adds=math_random_int_below(2);
    enemy_spawn_record(&position,&velocity,&g_puff_spawn_record,(void *)adds,1);
}

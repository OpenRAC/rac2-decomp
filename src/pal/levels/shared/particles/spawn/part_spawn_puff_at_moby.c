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
    Vec4 velocity,origin,direction;
    float speed;
    int variant;
    if (math_random_int_below(g_puff_skip_chance)) return;
    velocity.q=0;
    vec_clear_128(&origin.q);
    FastVecAdd(&origin,&origin,object+0x10);
    origin.f[3]=0.0f;
    origin.f[2]+=g_puff_height_offset;
    FastVecSub(&direction,(char *)g_camera_l02.pos,&origin);
    direction.f[2]=0.0f;
    vec_scale_to_length(&direction,&direction,g_puff_direction_length);
    FastVecAdd(&origin,&origin,&direction);
    vec_add_random_offset(origin.f,g_puff_origin_jitter);
    speed=math_random_float_range(g_puff_speed_min,g_puff_speed_max);
    velocity.f[2]=speed*PAL_SPEED(PER_SEC(1));
    variant=math_random_int_below(2);
    enemy_spawn_record(&origin,&velocity,&g_puff_spawn_record,(void *)variant,1);
}

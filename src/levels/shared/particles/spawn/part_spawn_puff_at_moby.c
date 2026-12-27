#include "names.h"
/* KEPT: built with -G32 and the qcopy and zero options (config/cflags.txt): retail reaches the keyframes as small
   data. */
#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/particles/keyframes.h"
#include "vector_math.h"


extern int g_puff_skip_chance __attribute__((sda)); /* one of so many calls spawns a puff */
extern float g_puff_height_offset __attribute__((sda));
extern float g_puff_direction_length __attribute__((sda));
extern float g_puff_origin_jitter __attribute__((sda));
extern float g_puff_speed_min __attribute__((sda));
extern float g_puff_speed_max __attribute__((sda));
extern ParticleKeyframes g_puff_spawn_record __attribute__((sda));
extern CameraSystem g_camera_l02;

/* Now and then spawns a small puff near the moby, a little towards the camera, that drifts upwards. */
void part_spawn_puff_at_moby(Moby *moby)
{
    Vec4 velocity, position, to_camera;
    float speed;
    int adds;

    if (math_random_int_below(g_puff_skip_chance)) {
        return;
    }
    velocity.q = 0;
    vec_clear_128(&position.q);
    FastVecAdd(&position, &position, moby->position);
    position.f[3] = 0.0f;
    position.f[2] += g_puff_height_offset;
    FastVecSub(&to_camera, g_camera_l02.pos, &position);
    to_camera.f[2] = 0.0f;
    vec_scale_to_length(&to_camera, &to_camera, g_puff_direction_length);
    FastVecAdd(&position, &position, &to_camera);
    vec_add_random_offset(position.f, g_puff_origin_jitter);
    speed = math_random_float_range(g_puff_speed_min, g_puff_speed_max);
    velocity.f[2] = speed * PER_SEC(1); /* 1 / 60 */
    adds = math_random_int_below(2);
    enemy_spawn_record(&position, &velocity, &g_puff_spawn_record, (void *)adds, 1);
}

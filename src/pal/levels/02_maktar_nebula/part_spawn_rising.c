#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"

extern float g_rising_particle_jitter __attribute__((sda));
extern float g_rising_particle_speed_min __attribute__((sda));
extern float g_rising_particle_speed_max __attribute__((sda));
extern float g_rising_particle_height_offset __attribute__((sda));
extern float g_rising_particle_push_length __attribute__((sda));
extern char g_rising_particle_spawn_record[4] __attribute__((sda));
extern CameraSystem g_camera_l02;

/* Spawns count particles at the point raised by g_rising_particle_height_offset and pushed along the vector
   from g_camera_eye_l02, each with a random upward speed (a sixtieth of the range g_rising_particle_speed_min ..
   g_rising_particle_speed_max) and the particle kind that math_random_int_below picks for 2. */
void part_spawn_rising_pal(char *point, int count) {
    float vel[4];
    float pos[4];
    float push[4];
    int i;

    *(VecQuad *)vel = 0;
    vec_copy(pos, point);
    pos[2] += g_rising_particle_height_offset;
    pos[3] = 0;
    FastVecSub(push, g_camera_l02.pos, pos);
    push[2] = 0;
    vec_scale_to_length(push, push, g_rising_particle_push_length);
    FastVecAdd(pos, pos, push);
    for (i = 0; i < count; i++) {
        vec_add_random_offset(pos, g_rising_particle_jitter);
        vel[2] = math_random_float_range(g_rising_particle_speed_min, g_rising_particle_speed_max) * PAL_SPEED(PER_SEC(1));
        enemy_spawn_record(pos, vel, g_rising_particle_spawn_record, (void *)math_random_int_below(2), 1);
    }
}

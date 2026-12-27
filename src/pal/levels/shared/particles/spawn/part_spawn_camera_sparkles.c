#include "common.h"
#include "structs/vector.h"
#include "structs/camera.h"
#include "pal_frames.h"
#include "vector_math.h"

/* part_spawn_camera_sparkles_pal, the PAL copy of part_spawn_camera_sparkles: the same C, where 1.0f / 60.0f becomes 0.020000001f and both
   math_random_int_range results are scaled to 50 Hz. The loop's result has a local of its own, so it stays in one block. */

extern void *part_spawn_hero_relative(void *, void *, int, int, int, int, float);
extern float g_explosion_speed_min_l00 __attribute__((sda));
extern float g_explosion_speed_max_l00;
extern float g_sparkle_size_a __attribute__((sda));
extern float g_sparkle_size_b;
extern int g_sparkle_color_a __attribute__((sda));
extern int g_sparkle_color_b;
extern int g_sparkle_kind_min __attribute__((sda));
extern int g_sparkle_kind_ranges[] __attribute__((sda));
extern int g_sparkle_count __attribute__((sda));
extern float g_sparkle_camera_offset[4] __attribute__((sda));
extern CameraSystem g_camera_l00;
extern Vec4 g_zero_vector_l00;

/* Spawns a few sparkles near the camera. (PAL: 50 Hz timings) */
void part_spawn_camera_sparkles_pal(void)
{
    float center[4], velocity[4], position[4];
    int i = 0;
    unsigned char kind, kind2, random;
    matrix_mul_vec3(center, g_sparkle_camera_offset, g_camera_l00.matrix[0]);
    FastVecAdd(center, center, g_camera_l00.pos);
    kind = PAL_FRAMES(math_random_int_range(g_sparkle_kind_min, g_sparkle_kind_ranges[0]));
    random = math_random_int_below(255);
    part_spawn_hero_relative(center, &g_zero_vector_l00, g_sparkle_color_a, kind, random, 0, g_sparkle_size_a);
    vec_random_direction(velocity, g_explosion_speed_min_l00 * 0.020000001f, g_explosion_speed_max_l00 * 0.020000001f);
    while (i < g_sparkle_count) {
        i++;
        vec_random_direction(position, 0.0f, 0.25f);
        FastVecAdd(position, position, center);
        kind2 = PAL_FRAMES(math_random_int_range(g_sparkle_kind_ranges[1], g_sparkle_kind_ranges[2]));
        random = math_random_int_below(255);
        part_spawn_hero_relative(position, velocity, g_sparkle_color_b, kind2, random, 0, g_sparkle_size_b);
    }
}

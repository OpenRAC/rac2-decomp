#include "common.h"
#include "structs/vector.h"
#include "structs/camera.h"
#include "structs/particle.h"
#include "structs/moby.h"
#include "vector_math.h"

#define CAMERA_MATRIX_OFFSET 0x230 /* from the position of the camera */

extern Particle *part_spawn_hero_relative(void *position, void *velocity, int color, float size, int life, int spin, int follows_hero);
extern float g_explosion_speed_min_l00 __attribute__((sda)); /* units per second */
extern float g_explosion_speed_max_l00;
extern float g_sparkle_size_a __attribute__((sda)); /* the size of the first one */
extern float g_sparkle_size_b; /* and of the others */
extern int g_sparkle_color_a __attribute__((sda));
extern int g_sparkle_color_b;
/* How long they live, in frames: the least for the first one, then its most, and the least and most of the others. */
extern int g_sparkle_kind_min __attribute__((sda));
extern int g_sparkle_kind_ranges[] __attribute__((sda));
extern int g_sparkle_count __attribute__((sda));
extern float g_sparkle_camera_offset[4] __attribute__((sda));
extern CameraSystem g_camera_l00;
extern Vec4 g_zero_vector_l00;

/* Spawns a sparkle at a fixed place in front of the camera and a few more around it, which all fly the same way. */
void part_spawn_camera_sparkles(void)
{
    float center[4], velocity[4], position[4];
    int i = 0;
    u8 life, spin;

    matrix_mul_vec3(center, g_sparkle_camera_offset, (char *)((u8 *)&g_camera_l00 + 0x140 + (CAMERA_MATRIX_OFFSET) * 1));
    FastVecAdd(center, center, g_camera_l00.pos);
    life = math_random_int_range(g_sparkle_kind_min, g_sparkle_kind_ranges[0]);
    spin = math_random_int_below(255);
    part_spawn_hero_relative(center, &g_zero_vector_l00, g_sparkle_color_a, g_sparkle_size_a, life, spin, 0);
    vec_random_direction(velocity, g_explosion_speed_min_l00 * (1.0f / 60.0f),
                         g_explosion_speed_max_l00 * (1.0f / 60.0f));
    while (i < g_sparkle_count) {
        i++;
        vec_random_direction(position, 0.0f, 0.25f);
        FastVecAdd(position, position, center);
        life = math_random_int_range(g_sparkle_kind_ranges[1], g_sparkle_kind_ranges[2]);
        spin = math_random_int_below(255);
        part_spawn_hero_relative(position, velocity, g_sparkle_color_b, g_sparkle_size_b, life, spin, 0);
    }
}

extern float g_two_color_sparkle_speed_min __attribute__((sda)); /* units per second */
extern float g_two_color_sparkle_speed_max;
/* The sizes of the two. */
extern float g_two_color_sparkle_param_a __attribute__((sda));
extern float g_two_color_sparkle_param_b;
extern int g_two_color_sparkle_colors[2][2] __attribute__((sda)); /* two for each value of unk_BC */
/* How long they live, in the same order as for the camera sparkles. */
extern int g_two_color_sparkle_kind_min __attribute__((sda));
extern int g_two_color_sparkle_kind_ranges[] __attribute__((sda));

/* Spawns two sparkles at a position in the colours of a moby, which unk_BC picks. The first one moves with the
   velocity at the start of the moby's pvars, the second one in a random direction. */
void part_spawn_two_colored_sparkles(Moby *moby, void *position)
{
    float velocity[4];
    void *moby_velocity = moby->pvars;
    u8 life = math_random_int_range(g_two_color_sparkle_kind_min, g_two_color_sparkle_kind_ranges[0]);
    int *color = g_two_color_sparkle_colors[moby->command];
    int *second_color;
    u8 spin = math_random_int_below(255);

    part_spawn_hero_relative(position, moby_velocity, *color, g_two_color_sparkle_param_a, life, spin, 0);
    vec_random_direction(velocity, g_two_color_sparkle_speed_min * (1.0f / 60.0f),
                         g_two_color_sparkle_speed_max * (1.0f / 60.0f));
    life = math_random_int_range(g_two_color_sparkle_kind_ranges[1], g_two_color_sparkle_kind_ranges[2]);
    /* KEPT: the offset by hand, for the or: &g_two_color_sparkle_colors[unk_BC][1]. */
    second_color = (int *)((char *)g_two_color_sparkle_colors + ((moby->command << 3) | 4));
    spin = math_random_int_below(255);
    part_spawn_hero_relative(position, velocity, *second_color, g_two_color_sparkle_param_b, life, spin, 0);
}

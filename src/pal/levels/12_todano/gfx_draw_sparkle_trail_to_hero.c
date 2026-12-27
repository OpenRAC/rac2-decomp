#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/particles.h"
/* gfx_draw_sparkle_trail_to_hero_pal, the PAL copy of gfx_draw_sparkle_trail_to_hero: the same C at 50 Hz (0.02f steps, the
   0-255 phase scaled by 5/6 so its range is 212). */
#include "structs/moby.h"
extern CameraSystem g_camera_l12;
extern float g_sparkle_trail_velocity_a __attribute__((sda)),g_sparkle_trail_velocity_b __attribute__((sda)),g_sparkle_trail_delta_a __attribute__((sda)),g_sparkle_trail_delta_b __attribute__((sda));
extern u8 g_sparkle_trail_spawn_flag __attribute__((sda));
extern int g_sparkle_trail_part_type_a __attribute__((sda)),g_sparkle_trail_part_type_b __attribute__((sda));
extern float g_sparkle_trail_scale_a __attribute__((sda)),g_sparkle_trail_scale_b __attribute__((sda));
extern int g_sparkle_trail_color_a __attribute__((sda)),g_sparkle_trail_color_b __attribute__((sda));
extern float g_sparkle_trail_base_offset __attribute__((sda)),g_sparkle_trail_step __attribute__((sda));
extern int g_sparkle_trail_fade_param_a __attribute__((sda)),g_sparkle_trail_fade_param_b __attribute__((sda));
extern float g_sparkle_trail_local_offset[4] __attribute__((sda));
extern int g_level_frame_count_l12 MACRO_ADDR;
extern void *part_spawn_hero_relative(void *,void *,int,int,int,int,float);

/* Spawns the sparkle trail of a collectible: occasional random sparks at its tip and four fading glows stepping toward the hero (PAL: 50 Hz). */
void gfx_draw_sparkle_trail_to_hero_pal(Moby *moby) {
    float pos[4], velocity[4], delta[4], toward[4], step[4];
    int i, j;

    matrix_mul_vec3(pos, g_sparkle_trail_local_offset, moby->rot_rows);
    FastVecAdd(pos, pos, moby->position);
    if (!math_random_int_below(4)) {
        vec_random_direction(velocity, g_sparkle_trail_velocity_a * PAL_SPEED(PER_SEC(1)),
                     g_sparkle_trail_velocity_b * PAL_SPEED(PER_SEC(1)));
        part_spawn_hero_relative(pos, velocity, g_sparkle_trail_part_type_a, g_sparkle_trail_spawn_flag,
                     (u8)math_random_int_below(255), 0, g_sparkle_trail_scale_a);
        for (j = 2; j >= 0; j--) {
            vec_random_direction(delta, g_sparkle_trail_delta_a * PAL_SPEED(PER_SEC(1)),
                         g_sparkle_trail_delta_b * PAL_SPEED(PER_SEC(1)));
            FastVecAdd(velocity, velocity, delta);
            part_spawn_hero_relative(pos, velocity, g_sparkle_trail_part_type_b, g_sparkle_trail_spawn_flag,
                         (u8)math_random_int_below(255), 0, g_sparkle_trail_scale_b);
        }
    }
    FastVecSub(toward, g_camera_l12.pos, pos);
    vec_scale_to_length(toward, toward, -0.3f);
    vec_scale_to_length(step, toward, 0.1f);
    FastVecAdd(toward, toward, pos);
    for (i = 0; i < 4; i++) {
        int color, alpha;

        color = FastTweenColor(g_sparkle_trail_color_a, g_sparkle_trail_color_b,
            math_fabs(0.5f - IntToFloat(
                212 - PAL_FRAMES((g_level_frame_count_l12 + i * 20) & 255)) * 0.004716981f));
        alpha = *(u8 *)&g_level_frame_count_l12;
        if (i & 2) alpha *= 2;
        if (i & 1) alpha = 255 - alpha;
        part_spawn_fading(toward, color, (u8)alpha, g_sparkle_trail_fade_param_b,
                     g_sparkle_trail_fade_param_a, 2, 0,
                     (g_sparkle_trail_base_offset + IntToFloat(i) * g_sparkle_trail_step) *
                     (moby->scale /
                      moby->pclass->scale));
        FastVecAdd(toward, toward, step);
    }
}

#include "common.h"
#include "pal_frames.h"
#include "game/particles.h"
#include "vector_math.h"

#include "pvars/hover_tank.h"
#include "structs/vector.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern int coll_sweep_from_object(void *owner, void *start, int queryMode, int first, int second, int mode,
                         f32 radius, f32 distance, f32 scale);
extern float g_falling_part_hero_range __attribute__((sda));
extern float g_falling_part_drop_l09 __attribute__((sda));
extern float g_falling_part_sweep_radius __attribute__((sda));
extern float g_draw_frame_time_ratio_l09 MACRO_ADDR;
extern float g_frame_time_scale_l09 MACRO_ADDR;
extern int g_level_frame_count_l09 MACRO_ADDR;

/* For joints 5 to 7: queries near g_hero.motion.pos when close enough, then spawns falling particles
   (two colours by the toggle word, then a third). While neither level weight is above 0.95
   and +0x31 is set, joints 3 and 4 also spawn particles along the +0xC0 vector. */
void part_spawn_falling_pal(Moby *moby) {
    HoverTankVars *data = moby->pvars;
    Vec4 position, velocity, down;
    int i, j, life, size;

    for (i = 5; i < 8; i++) {
        moby_transform_joint_to_world(moby, i, &position);
        if (vec_distance_xy(&position, g_hero.motion.pos) < g_falling_part_hero_range) {
            qcopy(&velocity, &position);
            velocity.f[2] -= g_falling_part_drop_l09;
            coll_sweep_from_object(moby, &velocity, 0x10001, 0, 1, 0, g_falling_part_sweep_radius,
                          (float)data->info.attack_damage[0], 2.0f);
        }
        if ((!(g_draw_frame_time_ratio_l09 > 0.95f) && !(g_frame_time_scale_l09 > 0.95f) && moby->in_view)
            || math_random_int_below(2)) {
            down.q = 0;
            down.f[2] = -(math_random_float_range(4.5f, 5.5f) * (0.020000001f));
            velocity.q = (VecQuad)down.q;
            if (g_level_frame_count_l09 & 1)
                part_spawn_scaling(&position, &velocity, 0xCF0000FF, 207, PAL_FRAMES(math_random_int_range(18, 22)), 180, -10, 1);
            else
                part_spawn_scaling(&position, &velocity, 0x6000FFFF, 128, PAL_FRAMES(math_random_int_range(20, 24)), 350, -10, 1);
            size = math_random_int_range(20, 90);
            life = PAL_FRAMES(math_random_int_range(10, 15));
            part_spawn_scaling(&position, &velocity, 0xEFFF7F4F, 0xFF0000, life, size, -size, 1);
        }
    }
    if (!(g_draw_frame_time_ratio_l09 > 0.95f) && !(g_frame_time_scale_l09 > 0.95f) && moby->in_view) {
        for (j = 3; j < 5; j++) {
            vec_scale_to_length(&velocity, moby->rot_rows, -(math_random_float_range(4.5f, 5.5f) * (0.020000001f)));
            moby_transform_joint_to_world(moby, j, &position);
            if (g_level_frame_count_l09 & 1)
                part_spawn_scaling(&position, &velocity, 0xCF0000FF, 207, PAL_FRAMES(math_random_int_range(18, 22)), 50, -10, 1);
            else
                part_spawn_scaling(&position, &velocity, 0x6000FFFF, 128, PAL_FRAMES(math_random_int_range(20, 24)), 100, -10, 1);
            size = math_random_int_range(10, 25);
            life = PAL_FRAMES(math_random_int_range(10, 15));
            part_spawn_scaling(&position, &velocity, 0xEFFF7F4F, 0xFF0000, life, size, -size, 1);
        }
    }
}

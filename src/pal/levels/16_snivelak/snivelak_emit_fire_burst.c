#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/particles.h"
#include "game/moby.h"


extern float g_snivelak_fire_speed_min __attribute__((sda));
extern float g_snivelak_fire_speed_max;
extern u32 g_snivelak_fire_big_param_a __attribute__((sda));
extern u32 g_snivelak_fire_big_param_b;
extern u32 g_snivelak_fire_mid_param_a;
extern u32 g_snivelak_fire_mid_param_b;
extern u32 g_snivelak_fire_small_param_a;
extern u32 g_snivelak_fire_small_param_b;
extern u32 g_snivelak_fire_big_end_param __attribute__((sda));
extern u32 g_snivelak_fire_mid_end_param;
extern u32 g_snivelak_fire_small_end_param;
extern s32 g_level_frame_count_l16;


/* snivelak_emit_fire_burst_pal, the PAL copy of snivelak_emit_fire_burst: the same C, where the 60 Hz rate
   becomes 0.02 in the loop and the three random lifetimes take the 50 Hz scale. The burst of
   part_spawn_spark_bursts, from the object's two attachment points (moby_transform_joint_to_world) instead of a fixed
   pair of vectors. This unit is built with -fno-sched-interblock: retail keeps i++ and the first
   call's arguments in their own blocks. */
void snivelak_emit_fire_burst_pal(char *moby) {
    float position[4];
    float velocity[4];
    float down_velocity[4];
    s32 i;
    float speed;

    for (i = 0; i < 2; i++) {
        *(VecQuad *)down_velocity = 0;
        speed = math_random_float_range(g_snivelak_fire_speed_min, g_snivelak_fire_speed_max);
        down_velocity[2] = -(speed * PAL_SPEED(PER_SEC(1)));
        vec_copy(velocity, down_velocity);
        moby_transform_joint_to_world(moby, i, position);
        if (g_level_frame_count_l16 & 1) {
            part_spawn_scaling(position, velocity, g_snivelak_fire_big_param_a, g_snivelak_fire_big_param_b, PAL_FRAMES(math_random_int_range(0x12, 0x16)), g_snivelak_fire_big_end_param, -10, 1);
        } else {
            part_spawn_scaling(position, velocity, g_snivelak_fire_mid_param_a, g_snivelak_fire_mid_param_b, PAL_FRAMES(math_random_int_range(0x14, 0x18)), g_snivelak_fire_mid_end_param, -10, 1);
        }
        part_spawn_scaling(position, velocity, g_snivelak_fire_small_param_a, g_snivelak_fire_small_param_b, PAL_FRAMES(math_random_int_range(0xA, 0xF)), g_snivelak_fire_small_end_param, -10, 1);
    }
}

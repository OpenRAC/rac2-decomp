#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "vector_math.h"

/* gfx_draw_glowing_spark_rings_pal, the PAL copy of gfx_draw_glowing_spark_rings: the same C, where 0.016666668f becomes
   0.020000001f and the ring colour's 0xFF becomes its 50 Hz scale, 0xD4 = PAL_FRAMES(0xFF), with
   the counter scaled the same way and 1/255 becoming 1/212. The longer loop keeps its float
   constants and 0xFF inside; the 20 in a local keeps k * 20 a reduced counter. */
#include "structs/moby.h"
#include "structs/vector.h"

/* Tuning words read by gfx_draw_glowing_spark_rings_pal. */
extern float g_spark_velocity_min __attribute__((sda));
extern float g_spark_velocity_max __attribute__((sda));
extern float g_spark_step_min __attribute__((sda));
extern float g_spark_step_max __attribute__((sda));
extern unsigned char g_spark_angle_byte __attribute__((sda));
extern int g_spark_hero_type_a __attribute__((sda));
extern int g_spark_hero_type_b __attribute__((sda));
extern float g_spark_hero_scale_a __attribute__((sda));
extern float g_spark_hero_scale_b __attribute__((sda));
extern int g_spark_ring_color_a __attribute__((sda));
extern int g_spark_ring_color_b __attribute__((sda));
extern int g_spark_fade_param __attribute__((sda));
extern int g_spark_ring_particle_param __attribute__((sda));
/* The frame counter: absolute loads, $gp in a delay slot. */
extern int g_level_frame_count_l08 MACRO_ADDR;
extern CameraSystem g_camera_l08;

extern void *part_spawn_hero_relative(void *, void *, int, unsigned char, unsigned char, int, float);
extern unsigned char *part_spawn_fading(void *, int, unsigned char, int, int, int, int, float);

/* After a one-in-four roll, spawns four particles from joint 0 whose velocity grows by a
   random step each time; then draws four rings between the moby and the point at
   D_L08_001B9B00, laid out as RAC1's update_gold_bolt_glow_rings lays out its rings: each
   ring's colour follows the frame counter, and its byte argument (the ring angle in RAC1)
   is the counter's low byte, doubled and/or inverted by the ring index. */
void gfx_draw_glowing_spark_rings_pal(Moby *moby)
{
    VecQuad joint, velocity, step, ring, ring_step;
    int spark_index;
    int ring_index;
    int spacing = 20;
    int angle_byte;
    float t;
    int ring_color;

    moby_transform_joint_to_world(moby, 0, &joint);
    if (math_random_int_below(4) == 0) {
        vec_random_direction(&velocity, g_spark_velocity_min * PAL_SPEED(PER_SEC(1)), g_spark_velocity_max * PAL_SPEED(PER_SEC(1)));
        angle_byte = g_spark_angle_byte;
        part_spawn_hero_relative(&joint, &velocity, g_spark_hero_type_a, angle_byte, math_random_int_below(255), 0, g_spark_hero_scale_a);
        for (spark_index = 2; spark_index >= 0; spark_index--) {
            vec_random_direction(&step, g_spark_step_min * PAL_SPEED(PER_SEC(1)), g_spark_step_max * PAL_SPEED(PER_SEC(1)));
            FastVecAdd(&velocity, &velocity, &step);
            angle_byte = g_spark_angle_byte;
            part_spawn_hero_relative(&joint, &velocity, g_spark_hero_type_b, angle_byte, math_random_int_below(255), 0, g_spark_hero_scale_b);
        }
    }
    FastVecSub(&ring, g_camera_l08.pos, &joint);
    vec_scale_to_length(&ring, &ring, -0.3f);
    vec_scale_to_length(&ring_step, &ring, 0.1f);
    FastVecAdd(&ring, &ring, &joint);
    for (ring_index = 0; ring_index < 4; ring_index++) {
        t = IntToFloat(0xD4 - PAL_FRAMES((g_level_frame_count_l08 + ring_index * spacing) & 0xFF));
        ring_color = FastTweenColor(g_spark_ring_color_a, g_spark_ring_color_b, math_fabs(0.5f - t * 0.004716981f));
        angle_byte = g_level_frame_count_l08 & 0xFF;
        if (ring_index & 2)
            angle_byte = angle_byte * 2;
        if (ring_index & 1)
            angle_byte = 0xFF - angle_byte;
        part_spawn_fading(&ring, ring_color, angle_byte, g_spark_ring_particle_param, g_spark_fade_param, 2, 0,
                      (IntToFloat(ring_index) + 3.0f)
                          * (moby->scale / moby->pclass->scale));
        FastVecAdd(&ring, &ring, &ring_step);
    }
}

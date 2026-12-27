#include "common.h"
#include "structs/camera.h"
#include "pal_frames.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"


/* Tuning words read by spawn_particles_and_draw_glow_rings_pal. */
extern float g_seesaw_spark_speed_min __attribute__((sda));
extern float g_seesaw_spark_speed_max __attribute__((sda));
extern float g_seesaw_step_speed_min __attribute__((sda));
extern float g_seesaw_step_speed_max __attribute__((sda));
extern unsigned char g_seesaw_spark_angle_byte __attribute__((sda));
extern int g_seesaw_spark_color_a __attribute__((sda));
extern int g_seesaw_spark_color_b __attribute__((sda));
extern float g_seesaw_spark_size_a __attribute__((sda));
extern float g_seesaw_spark_size_b __attribute__((sda));
extern int g_seesaw_ring_color_start __attribute__((sda));
extern int g_seesaw_ring_color_end __attribute__((sda));
extern int g_seesaw_ring_fade_param __attribute__((sda));
extern int g_seesaw_ring_size_param __attribute__((sda));
/* The frame counter: absolute loads, $gp in a delay slot. */
extern int g_level_frame_count_l08 MACRO_ADDR;
extern CameraSystem g_camera_l08;

extern void *part_spawn_hero_relative(void *, void *, int, unsigned char, unsigned char, int, float);
extern unsigned char *part_spawn_fading(void *, int, unsigned char, int, int, int, int, float);

/* spawn_particles_and_draw_glow_rings_pal, the PAL copy of SpawnParticlesAndDrawGlowRings: the same C, where 1/60 becomes
   0.02 and the ring colour's frame phase takes the 50 Hz scale, so its 255 becomes 212 and
   1/255 becomes 1/212. The ring constants stay in the loop here: the scale makes it too long
   for loop.c to hoist them. Only the spacing, a local whose life spans the frame load, leaves. */
/* Spawns sparks and draws four glowing rings around the object that pulse with the frame counter (PAL: 50 Hz timings). */
void spawn_particles_and_draw_glow_rings_pal(Moby *obj)
{
    VecQuad joint, velocity, step, ring, ring_step;
    int count;
    int k;
    int spacing;
    int frame;
    int b;
    float t;
    int color;

    moby_transform_joint_to_world(obj, 0, &joint);
    if (math_random_int_below(4) == 0) {
        vec_random_direction(&velocity, g_seesaw_spark_speed_min * 0.020000001f, g_seesaw_spark_speed_max * 0.020000001f);
        b = g_seesaw_spark_angle_byte;
        part_spawn_hero_relative(&joint, &velocity, g_seesaw_spark_color_a, b, math_random_int_below(255), 0, g_seesaw_spark_size_a);
        for (count = 2; count >= 0; count--) {
            vec_random_direction(&step, g_seesaw_step_speed_min * 0.020000001f, g_seesaw_step_speed_max * 0.020000001f);
            FastVecAdd(&velocity, &velocity, &step);
            b = g_seesaw_spark_angle_byte;
            part_spawn_hero_relative(&joint, &velocity, g_seesaw_spark_color_b, b, math_random_int_below(255), 0, g_seesaw_spark_size_b);
        }
    }
    FastVecSub(&ring, g_camera_l08.pos, &joint);
    vec_scale_to_length(&ring, &ring, -0.3f);
    vec_scale_to_length(&ring_step, &ring, 0.1f);
    FastVecAdd(&ring, &ring, &joint);
    for (k = 0; k < 4; k++) {
        spacing = 20;
        frame = g_level_frame_count_l08;
        t = IntToFloat(PAL_FRAMES(0xFF)
                          - PAL_FRAMES((frame + k * spacing) & 0xFF));
        color = FastTweenColor(g_seesaw_ring_color_start, g_seesaw_ring_color_end, math_fabs(0.5f - t * 0.004716981f));
        b = g_level_frame_count_l08 & 0xFF;
        if (k & 2)
            b = b * 2;
        if (k & 1)
            b = 0xFF - b;
        part_spawn_fading(&ring, color, b, g_seesaw_ring_size_param, g_seesaw_ring_fade_param, 2, 0,
                      (IntToFloat(k) + 3.0f)
                          * (obj->scale / obj->pclass->scale));
        FastVecAdd(&ring, &ring, &ring_step);
    }
}

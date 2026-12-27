#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "structs/particle.h"
#include "vector_math.h"
/* part_spawn_spark_spray_l00_pal, the PAL copy of part_spawn_spark_spray_l00: the same C, where 60 frames become 50,
 * 1/60 becomes 0.020000001f and both particles scale brightness by 1.44f. */
#include "structs/hero.h"
#include "structs/vector.h"

/* The unsized macro-address view preserves the absolute flag load at -G8. */
extern CameraSystem g_camera_l00;
extern int g_spherical_world_l00[] MACRO_ADDR;
extern float g_spark_speed_min_l00 __attribute__((sda));
extern float g_spark_speed_max_l00 __attribute__((sda));
extern float g_spark_up_speed_min_l00 __attribute__((sda));
extern float g_spark_up_speed_max_l00 __attribute__((sda));
extern float g_spark_size_min_l00 __attribute__((sda));
extern float g_spark_size_max_l00 __attribute__((sda));
extern char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, float, int);

/* Spray paired particles perpendicular to the viewing direction. */
void part_spawn_spark_spray_l00_pal(void *position, int count, float brightness)
{
    float velocity[4], to_camera[4], axis[4], view[4];
    FastVecSub(to_camera, g_camera_l00.pos, position);
    if (g_spherical_world_l00[0] == 0) {
        to_camera[2] = 0.0f;
        axis[0] = 0.0f;
        axis[1] = 0.0f;
        axis[3] = axis[2] = 1.0f;
    } else {
        FastVecSub(view, position, g_hero.motion.gravity_point);
        vec_scale_to_length(axis, view, 1.0f);
        FastVecScale(view, axis, FastVecDot(axis, to_camera));
        FastVecSub(to_camera, to_camera, view);
    }
    if (count > 0) {
        do {
            Particle *particle;
            float angle;
            float size = math_random_float_range(g_spark_size_min_l00, g_spark_size_max_l00);
            int side = math_random_int_below(2);
            if (!side)
                side--;
            angle = math_random_float_range(-DEG(60), DEG(60));
            math_apply_axis_rotation_to_quat(velocity, to_camera, axis, angle);
            vec_scale_to_length(velocity, velocity, math_random_float_range(g_spark_speed_min_l00, g_spark_speed_max_l00) * 0.020000001f);
            velocity[2] = math_random_float_range(g_spark_up_speed_min_l00, g_spark_up_speed_max_l00) * 0.020000001f;
            vec_clear_128((VecQuad *)velocity);
            particle = part_spawn_ground_effect(position, 50, size * 0.1f, size,
                                     0x7F7F2020, 0, side, velocity, brightness * 1.44f, 1);
            if (particle)
                particle->draw_range = FloatToInt(4.0f) + 0x70;
            particle = part_spawn_ground_effect(position, 50, size * 0.07f, size * 0.7f,
                                     0x7FFF4040, 1, -side, velocity, brightness * 1.44f, 1);
            if (particle)
                particle->draw_range = FloatToInt(4.0f) + 0x70;
        } while (--count);
    }
}

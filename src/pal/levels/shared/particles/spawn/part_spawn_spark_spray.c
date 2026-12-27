#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "structs/particle.h"
#include "vector_math.h"
/* part_l00_spawn_spark_spray_pal, the PAL copy of part_l00_spawn_spark_spray: the same C, where 60 frames become 50,
 * 1/60 becomes 0.020000001f and both particles scale brightness by 1.44f. */
#include "structs/hero.h"
#include "structs/vector.h"

/* The unsized macro-address view preserves the absolute flag load at -G8. */
extern CameraSystem g_camera_l00;
extern int g_spherical_world_l00[] MACRO_ADDR;
extern float g_spark_l00_speed_min __attribute__((sda));
extern float g_spark_l00_speed_max __attribute__((sda));
extern float g_spark_l00_up_speed_min __attribute__((sda));
extern float g_spark_l00_up_speed_max __attribute__((sda));
extern float g_spark_l00_size_min __attribute__((sda));
extern float g_spark_l00_size_max __attribute__((sda));
extern char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, float, int);

/* Spray paired particles perpendicular to the viewing direction. */
void part_l00_spawn_spark_spray_pal(void *position, int count, float brightness)
{
    float velocity[4], lateral[4], axis[4], projected[4];
    FastVecSub(lateral, g_camera_l00.pos, position);
    if (g_spherical_world_l00[0] == 0) {
        lateral[2] = 0.0f;
        axis[0] = 0.0f;
        axis[1] = 0.0f;
        axis[3] = axis[2] = 1.0f;
    } else {
        FastVecSub(projected, position, g_hero.motion.gravity_point);
        vec_scale_to_length(axis, projected, 1.0f);
        FastVecScale(projected, axis, FastVecDot(axis, lateral));
        FastVecSub(lateral, lateral, projected);
    }
    if (count > 0) {
        do {
            Particle *particle;
            float angle;
            float size = math_random_float_range(g_spark_l00_size_min, g_spark_l00_size_max);
            int spin = math_random_int_below(2);
            if (!spin)
                spin--;
            angle = math_random_float_range(-DEG(60), DEG(60));
            math_apply_axis_rotation_to_quat(velocity, lateral, axis, angle);
            vec_scale_to_length(velocity, velocity, math_random_float_range(g_spark_l00_speed_min, g_spark_l00_speed_max) * 0.020000001f);
            velocity[2] = math_random_float_range(g_spark_l00_up_speed_min, g_spark_l00_up_speed_max) * 0.020000001f;
            vec_clear_128((VecQuad *)velocity);
            particle = part_spawn_ground_effect(position, 50, size * 0.1f, size,
                                     0x7F7F2020, 0, spin, velocity, brightness * 1.44f, 1);
            if (particle)
                particle->draw_range = FloatToInt(4.0f) + 0x70;
            particle = part_spawn_ground_effect(position, 50, size * 0.07f, size * 0.7f,
                                     0x7FFF4040, 1, -spin, velocity, brightness * 1.44f, 1);
            if (particle)
                particle->draw_range = FloatToInt(4.0f) + 0x70;
        } while (--count);
    }
}

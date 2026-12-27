#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "structs/particle.h"
#include "vector_math.h"
/* part_spawn_sparks_pal, the PAL copy of part_spawn_sparks: the same C, where the lifetime 60 becomes 50, 1/60 becomes 0.020000001f and the brightness is scaled by 1.44. */
#include "structs/hero.h"
#include "structs/vector.h"

/* The unsized macro-address view preserves the absolute flag load at -G8. */
extern CameraSystem g_camera_l00;
extern int g_spherical_world_l00[] MACRO_ADDR;
extern float g_spark_l00_speed_min_2 __attribute__((sda));
extern float g_spark_l00_speed_max_2 __attribute__((sda));
extern float g_spark_vertical_speed_min __attribute__((sda));
extern float g_spark_vertical_speed_max __attribute__((sda));
extern float g_spark_l00_size_min_2 __attribute__((sda));
extern float g_spark_l00_size_max_2 __attribute__((sda));
extern char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, float, int);


/* Throws out paired sparks sideways from a point, facing the camera (PAL: 50 Hz timings, brightness scaled by 1.44). */
void part_spawn_sparks_pal(void *position, int count, float brightness)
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
            float scaled;
            float size = math_random_float_range(g_spark_l00_size_min_2, g_spark_l00_size_max_2);
            int spin = math_random_int_below(2);
            if (!spin)
                spin--;
            angle = math_random_float_range(-DEG(60), DEG(60));
            math_apply_axis_rotation_to_quat(velocity, lateral, axis, angle);
            vec_scale_to_length(velocity, velocity, math_random_float_range(g_spark_l00_speed_min_2, g_spark_l00_speed_max_2) * 0.020000001f);
            velocity[2] = math_random_float_range(g_spark_vertical_speed_min, g_spark_vertical_speed_max) * 0.020000001f;
            vec_clear_128((VecQuad *)velocity);
            scaled = brightness * 1.44f;
            particle = part_spawn_ground_effect(position, 50, size * 0.1f, size,
                                     0x7F7F2020, 0, spin, velocity, scaled, 1);
            if (particle)
                particle->draw_range = FloatToInt(4.0f) + 0x70;
            particle = part_spawn_ground_effect(position, 50, size * 0.07f, size * 0.7f,
                                     0x7FFF4040, 1, -spin, velocity, scaled, 1);
            if (particle)
                particle->draw_range = FloatToInt(4.0f) + 0x70;
        } while (--count);
    }
}

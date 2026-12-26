#include "common.h"
#include "units.h"
#include "pal_frames.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"

/* part_spawn_beam_hit_sparks_pal, the PAL copy of part_spawn_beam_hit_sparks: 1/60 becomes 0.02f, the particle lifetimes take the 50 Hz scale, and g_joba_spark_ground_effect_param is scaled by 1.44f. */

extern float g_camera_l11_position[];

extern u8 *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, int, float);


extern float g_joba_spark_speed_min __attribute__((sda));
extern float g_joba_spark_speed_max __attribute__((sda));
extern float g_joba_spark_velocity_z_min __attribute__((sda));
extern float g_joba_spark_velocity_z_max __attribute__((sda));
extern float g_joba_spark_ground_effect_param __attribute__((sda));
extern float g_joba_spark_size_min __attribute__((sda));
extern float g_joba_spark_size_max __attribute__((sda));

void part_spawn_beam_hit_sparks_pal(char *pos, int count) {
    float velocity[4] __attribute__((aligned(16)));
    float point[4] __attribute__((aligned(16)));
    float direction[4] __attribute__((aligned(16)));
    float axis[4] __attribute__((aligned(16)));
    float extra[4] __attribute__((aligned(16)));
    int i, sign;
    float size, angle, speed;
    Particle *particle;

    *(VecQuad *)axis = 0;
    axis[2] = 1.0f;
    FastVecSub(direction, g_camera_l11_position, (float *)pos);
    direction[2] = 0.0f;
    for (i = 0; i < count; i++) {
        size = math_random_float_range(g_joba_spark_size_min, g_joba_spark_size_max);
        sign = math_random_int_below(2);
        if (sign == 0)
            sign--;
        angle = math_random_float_range(-DEG(60), DEG(60));
        math_apply_axis_rotation_to_quat(velocity, direction, axis, angle);
        speed = math_random_float_range(g_joba_spark_speed_min, g_joba_spark_speed_max) * 0.020000001f;
        vec_scale_to_length((char *)velocity, (char *)velocity, speed);
        velocity[2] = math_random_float_range(g_joba_spark_velocity_z_min, g_joba_spark_velocity_z_max) * 0.020000001f;
        qcopy(point, pos);
        point[0] += math_random_signed_float_range(0.0f, 0.15f);
        point[1] += math_random_signed_float_range(0.0f, 0.15f);
        point[2] += math_random_signed_float_range(0.0f, 0.15f);
        if (!(rand() & 1)) {
            FastVecScale(velocity, velocity, 1.5f);
            particle = part_spawn_ground_effect(point, PAL_FRAMES(60), size * 0.35f, size, 0x7F800000, 0, sign, velocity, 0, g_joba_spark_ground_effect_param * 1.44f);
            if (particle)
                particle->draw_range = FloatToInt(4.0f) + 0x70;
            particle = part_spawn_ground_effect(point, PAL_FRAMES(60), size * 0.245f, size * 0.7f, 0x7F7F7F7F, 1, -sign, velocity, 0, g_joba_spark_ground_effect_param * 1.44f);
        } else {
            FastVecSub(extra, g_camera_l11_position, point);
            vec_scale_to_length((char *)extra, (char *)extra, speed);
            FastVecAdd((char *)velocity, (char *)velocity, (char *)extra);
            particle = part_spawn_ground_effect(point, PAL_FRAMES(40), size * 2.05f, size, 0x7F800000, 0, sign, velocity, 0, g_joba_spark_ground_effect_param * 1.44f);
            if (particle)
                particle->draw_range = FloatToInt(4.0f) + 0x70;
            particle = part_spawn_ground_effect(point, PAL_FRAMES(40), size * 1.4350001f, size * 0.7f, 0x7F7F7F7F, 1, -sign, velocity, 0, g_joba_spark_ground_effect_param * 1.44f);
        }
        if (particle)
            particle->draw_range = FloatToInt(4.0f) + 0x70;
    }
}

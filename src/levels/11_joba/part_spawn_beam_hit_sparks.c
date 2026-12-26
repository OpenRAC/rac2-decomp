#include "common.h"
#include "units.h"
#include "structs/particle.h"
#include "structs/voice.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/math.h"


extern float g_camera_l11_position[];


extern u8 *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, float, int);


extern void part_spawn_beam_hit_sparks(char *,int);


extern float g_joba_spark_speed_min __attribute__((sda));
extern float g_joba_spark_speed_max __attribute__((sda));
extern float g_joba_spark_velocity_z_min __attribute__((sda));
extern float g_joba_spark_velocity_z_max __attribute__((sda));
extern float g_joba_spark_ground_effect_param __attribute__((sda));
extern float g_joba_spark_size_min __attribute__((sda));
extern float g_joba_spark_size_max __attribute__((sda));

/* Sprays a burst of spark particles from a point, flying away from the object in random directions. */
void part_spawn_beam_hit_sparks(char *pos, int count) {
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
        speed = math_random_float_range(g_joba_spark_speed_min, g_joba_spark_speed_max) * (1.0f / 60.0f);
        vec_scale_to_length((char *)velocity, (char *)velocity, speed);
        velocity[2] = math_random_float_range(g_joba_spark_velocity_z_min, g_joba_spark_velocity_z_max) * (1.0f / 60.0f);
        qcopy(point, pos);
        point[0] += math_random_signed_float_range(0.0f, 0.15f);
        point[1] += math_random_signed_float_range(0.0f, 0.15f);
        point[2] += math_random_signed_float_range(0.0f, 0.15f);
        if (!(rand() & 1)) {
            FastVecScale(velocity, velocity, 1.5f);
            particle = part_spawn_ground_effect(point, 60, size * 0.35f, size, 0x7F800000, 0, sign, velocity, g_joba_spark_ground_effect_param, 0);
            if (particle)
                particle->draw_range = FloatToInt(4.0f) + 0x70;
            particle = part_spawn_ground_effect(point, 60, size * 0.245f, size * 0.7f, 0x7F7F7F7F, 1, -sign, velocity, g_joba_spark_ground_effect_param, 0);
        } else {
            FastVecSub(extra, g_camera_l11_position, point);
            vec_scale_to_length((char *)extra, (char *)extra, speed);
            FastVecAdd((char *)velocity, (char *)velocity, (char *)extra);
            particle = part_spawn_ground_effect(point, 40, size * 2.05f, size, 0x7F800000, 0, sign, velocity, g_joba_spark_ground_effect_param, 0);
            if (particle)
                particle->draw_range = FloatToInt(4.0f) + 0x70;
            particle = part_spawn_ground_effect(point, 40, size * 1.4350001f, size * 0.7f, 0x7F7F7F7F, 1, -sign, velocity, g_joba_spark_ground_effect_param, 0);
        }
        if (particle)
            particle->draw_range = FloatToInt(4.0f) + 0x70;
    }
}

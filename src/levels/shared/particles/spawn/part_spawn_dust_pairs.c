#include "structs/particle.h"

/* KEPT: not from vector_math.h, because the angle comes first here: retail works it out before the other arguments. */
extern void math_apply_axis_rotation_to_quat(float angle, void *out, void *vector, void *axis);
extern void FastVecAdd(void *out, void *a, void *b);
extern void FastVecSub(void *out, void *a, void *b);
extern void vec_scale_to_length(void *out, void *vector, float length);
extern float math_random_float_range(float low, float high);
extern float math_random_signed_float_range(float low, float high);
extern int math_random_int_below(int limit);
extern int FloatToInt(float value);

#define ANGLE_60 1.0471977f /* 60 degrees */
#define PER_FRAME (1.0f / 60.0f) /* the speeds are in units a second */
#define SPARK_LIFE 60 /* frames */

extern float g_dust_pair_scale_min __attribute__((sda));
extern float g_dust_pair_scale_max __attribute__((sda));
extern float g_dust_pair_speed_min __attribute__((sda));
extern float g_dust_pair_speed_max __attribute__((sda));
extern float g_dust_pair_rise_min __attribute__((sda));
extern float g_dust_pair_rise_max __attribute__((sda));
extern float g_dust_pair_ground_param __attribute__((sda)); /* the gravity */
extern float g_camera_l02_position[];
extern Particle *part_spawn_ground_effect(float end_size, void *position, int life, float start_size, int color,
                                          int turn, int spin_speed, void *velocity, int carry, float gravity);

/* Throws count pairs of green sparks up and towards the camera, a large one and a smaller one that spins the other way.
   The caller's position moves a little with each pair. */
void part_spawn_dust_pairs(float *position, int count)
{
    float velocity[4] __attribute__((aligned(16)));
    float point[4] __attribute__((aligned(16)));
    float to_camera[4] __attribute__((aligned(16)));
    float axis[4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    float size;
    int i, side;
    Particle *particle;

    FastVecSub(to_camera, g_camera_l02_position, position);
    vec_scale_to_length(offset, to_camera, 0.3f);
    to_camera[2] = 0.0f;
    axis[0] = 0.0f;
    axis[1] = 0.0f;
    axis[2] = 1.0f;
    axis[3] = 1.0f;
    for (i = 0; i < count; i++) {
        size = math_random_float_range(g_dust_pair_scale_min, g_dust_pair_scale_max);
        side = math_random_int_below(2);
        if (!side) {
            side--;
        }
        math_apply_axis_rotation_to_quat(math_random_float_range(-ANGLE_60, ANGLE_60), velocity, to_camera, axis);
        vec_scale_to_length(velocity, velocity,
                            math_random_float_range(g_dust_pair_speed_min, g_dust_pair_speed_max) * PER_FRAME);
        velocity[2] = math_random_float_range(g_dust_pair_rise_min, g_dust_pair_rise_max) * PER_FRAME;
        FastVecAdd(point, position, offset);
        position[0] += math_random_signed_float_range(0.0f, 0.15f);
        position[1] += math_random_signed_float_range(0.0f, 0.15f);
        position[2] += math_random_signed_float_range(0.0f, 0.15f);
        particle = part_spawn_ground_effect(size * 0.1f, point, SPARK_LIFE, size, 0x7F007F40, 0, side, velocity, 0,
                                            g_dust_pair_ground_param);
        if (particle) {
            particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 7);
        }
        particle = part_spawn_ground_effect(size * 0.07f, point, SPARK_LIFE, size * 0.7f, 0x047F047F, 1, -side,
                                            velocity, 0, g_dust_pair_ground_param);
        if (particle) {
            particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 7);
        }
    }
}

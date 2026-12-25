#include "structs/particle.h"
#include "structs/camera_view.h"
#include "vector_math.h"

#define ANGLE_60 1.0471977f /* 60 degrees */
#define PER_FRAME (1.0f / 60.0f) /* the speeds are in units a second */
#define BLUE 0x7F800000
#define WHITE 0x7F7F7F7F

/* One record. KEPT: an array, because the compiler writes the size of a plain one into its output. */
extern CameraPosition g_scalar_transition_state[];
extern char g_camera_position[]; /* the middle of a round world (assumed) */
extern int g_hero_locked_flag; /* set on a round world (assumed) */
extern float g_spark_l00_speed_min_3 __attribute__((sda));
extern float g_spark_l00_speed_max_3 __attribute__((sda));
extern float g_spark_velocity_z_min __attribute__((sda));
extern float g_spark_velocity_z_max __attribute__((sda));
extern float g_spark_l00_size_max_3 __attribute__((sda));
extern float g_spark_ground_effect_param __attribute__((sda)); /* the gravity */
extern float g_spark_l00_size_min_3 __attribute__((sda));
extern int func_001163B0(void); /* rand */
extern Particle *part_spawn_ground_effect(void *position, int life, float end_size, float start_size,
                                          unsigned int color, int turn, int spin_speed, void *velocity, int carry,
                                          float gravity);

/* Throws count pairs of sparks from a position, a blue one and a smaller white one that spins the other way. Half of
   the pairs fly up to 60 degrees off the way to the camera, the other half also come towards it. In mode 0 they end
   larger. */
void part_emit_spark_particle_pairs(char *position, int count, int mode)
{
    float velocity[4] __attribute__((aligned(16)));
    float point[4] __attribute__((aligned(16)));
    float direction[4] __attribute__((aligned(16)));
    float axis[4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    int i, side;
    float size, angle, speed;
    Particle *particle;

    /* The way to the camera without its part along the axis, which is up (assumed). */
    FastVecSub(direction, g_scalar_transition_state->position, position);
    if (g_hero_locked_flag == 0) {
        direction[2] = 0.0f;
        axis[0] = 0.0f;
        axis[1] = 0.0f;
        axis[2] = 1.0f;
        axis[3] = 1.0f;
    } else {
        FastVecSub(offset, position, g_camera_position);
        vec_scale_to_length(axis, offset, 1.0f);
        FastVecScale(offset, axis, FastVecDot(axis, direction));
        FastVecSub(direction, direction, offset);
    }
    for (i = 0; i < count; i++) {
        size = math_random_float_range(g_spark_l00_size_min_3, g_spark_l00_size_max_3);
        side = math_random_int_below(2);
        if (side == 0) {
            side--;
        }
        angle = math_random_float_range(-ANGLE_60, ANGLE_60);
        math_apply_axis_rotation_to_quat(velocity, direction, axis, angle);
        speed = math_random_float_range(g_spark_l00_speed_min_3, g_spark_l00_speed_max_3) * PER_FRAME;
        vec_scale_to_length(velocity, velocity, speed);
        velocity[2] = math_random_float_range(g_spark_velocity_z_min, g_spark_velocity_z_max) * PER_FRAME;
        qcopy(point, position);
        point[0] += math_random_signed_float_range(0.0f, 0.15f);
        point[1] += math_random_signed_float_range(0.0f, 0.15f);
        point[2] += math_random_signed_float_range(0.0f, 0.15f);
        if (mode == 0) {
            if (!(func_001163B0() & 1)) {
                FastVecScale(velocity, velocity, 1.5f);
                particle = part_spawn_ground_effect(point, 60, size * 0.35f, size, BLUE, 0, side, velocity, 0,
                                                    g_spark_ground_effect_param);
                if (particle) {
                    particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 7);
                }
                particle = part_spawn_ground_effect(point, 60, size * 0.245f, size * 0.7f, WHITE, 1, -side,
                                                    velocity, 0, g_spark_ground_effect_param);
            } else {
                FastVecSub(offset, g_scalar_transition_state->position, point);
                vec_scale_to_length(offset, offset, speed);
                FastVecAdd(velocity, velocity, offset);
                particle = part_spawn_ground_effect(point, 40, size * 2.05f, size, BLUE, 0, side, velocity, 0,
                                                    g_spark_ground_effect_param);
                if (particle) {
                    particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 7);
                }
                particle = part_spawn_ground_effect(point, 40, size * 1.4350001f, size * 0.7f, WHITE, 1, -side,
                                                    velocity, 0, g_spark_ground_effect_param);
            }
        } else {
            if (!(func_001163B0() & 1)) {
                FastVecScale(velocity, velocity, 1.5f);
                particle = part_spawn_ground_effect(point, 60, size * 0.3f, size, BLUE, 0, side, velocity, 0,
                                                    g_spark_ground_effect_param);
                if (particle) {
                    particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 7);
                }
                particle = part_spawn_ground_effect(point, 60, size * 0.21000001f, size * 0.7f, WHITE, 1, -side,
                                                    velocity, 0, g_spark_ground_effect_param);
            } else {
                FastVecSub(offset, g_scalar_transition_state->position, point);
                vec_scale_to_length(offset, offset, speed);
                FastVecAdd(velocity, velocity, offset);
                particle = part_spawn_ground_effect(point, 40, size * 0.25f, size, BLUE, 0, side, velocity, 0,
                                                    g_spark_ground_effect_param);
                if (particle) {
                    particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 7);
                }
                particle = part_spawn_ground_effect(point, 40, size * 0.175f, size * 0.7f, WHITE, 1, -side,
                                                    velocity, 0, g_spark_ground_effect_param);
            }
        }
        if (particle) {
            particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 7);
        }
    }
}

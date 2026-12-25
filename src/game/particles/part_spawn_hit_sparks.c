#include "structs/particle.h"
#include "vector_math.h"

extern float g_camera_eye_state[];
extern char g_camera_position[];
extern int g_ground_check_inhibit;
extern float g_hit_sparks_speed_min __attribute__((sda)); /* speeds are in units a second */
extern float g_hit_sparks_speed_max __attribute__((sda));
extern float g_hit_sparks_velocity_z_min __attribute__((sda));
extern float g_hit_sparks_velocity_z_max __attribute__((sda));
extern float g_hit_sparks_ground_param __attribute__((sda));
extern float g_hit_sparks_size_min __attribute__((sda));
extern float g_hit_sparks_size_max __attribute__((sda));
extern int func_001163B0(void); /* rand */
extern void math_apply_axis_rotation_to_quat(void *out, void *vector, void *axis, float angle);
extern Particle *part_spawn_ground_effect(void *position, int life, float size_start, float size_end,
                                          unsigned int color, int picture, int spin_side, void *velocity,
                                          int position_w, float gravity);

#define ANGLE_60 1.0471977f /* 60 degrees */
#define BLUE 0x7F800000
#define WHITE 0x7F7F7F7F

/* Spawns count sparks at a position, each a blue particle with a smaller white one that spins the other way. Half of
   them fly up to 60 degrees off the way to the camera, the other half also come towards it. In mode 0 they start
   larger. */
void part_spawn_hit_sparks(char *position, int count, int mode)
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
    FastVecSub(direction, g_camera_eye_state, position);
    if (g_ground_check_inhibit == 0) {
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
        size = math_random_float_range(g_hit_sparks_size_min, g_hit_sparks_size_max);
        side = math_random_int_below(2);
        if (side == 0) {
            side--;
        }
        angle = math_random_float_range(-ANGLE_60, ANGLE_60);
        math_apply_axis_rotation_to_quat(velocity, direction, axis, angle);
        speed = math_random_float_range(g_hit_sparks_speed_min, g_hit_sparks_speed_max) * (1.0f / 60.0f);
        vec_scale_to_length(velocity, velocity, speed);
        velocity[2] = math_random_float_range(g_hit_sparks_velocity_z_min, g_hit_sparks_velocity_z_max)
            * (1.0f / 60.0f);
        qcopy(point, position);
        point[0] += math_random_signed_float_range(0.0f, 0.15f);
        point[1] += math_random_signed_float_range(0.0f, 0.15f);
        point[2] += math_random_signed_float_range(0.0f, 0.15f);
        if (mode == 0) {
            if (!(func_001163B0() & 1)) {
                FastVecScale(velocity, velocity, 1.5f);
                particle = part_spawn_ground_effect(point, 60, size * 0.35f, size, BLUE, 0, side, velocity, 1,
                                                    g_hit_sparks_ground_param);
                if (particle) {
                    particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 7);
                }
                particle = part_spawn_ground_effect(point, 60, size * 0.245f, size * 0.7f, WHITE, 1, -side,
                                                    velocity, 1, g_hit_sparks_ground_param);
            } else {
                FastVecSub(offset, g_camera_eye_state, point);
                vec_scale_to_length(offset, offset, speed);
                FastVecAdd(velocity, velocity, offset);
                particle = part_spawn_ground_effect(point, 40, size * 2.05f, size, BLUE, 0, side, velocity, 1,
                                                    g_hit_sparks_ground_param);
                if (particle) {
                    particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 7);
                }
                particle = part_spawn_ground_effect(point, 40, size * 1.4350001f, size * 0.7f, WHITE, 1, -side,
                                                    velocity, 1, g_hit_sparks_ground_param);
            }
        } else {
            if (!(func_001163B0() & 1)) {
                FastVecScale(velocity, velocity, 1.5f);
                particle = part_spawn_ground_effect(point, 60, size * 0.3f, size, BLUE, 0, side, velocity, 1,
                                                    g_hit_sparks_ground_param);
                if (particle) {
                    particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 7);
                }
                particle = part_spawn_ground_effect(point, 60, size * 0.21000001f, size * 0.7f, WHITE, 1, -side,
                                                    velocity, 1, g_hit_sparks_ground_param);
            } else {
                FastVecSub(offset, g_camera_eye_state, point);
                vec_scale_to_length(offset, offset, speed);
                FastVecAdd(velocity, velocity, offset);
                particle = part_spawn_ground_effect(point, 40, size * 0.25f, size, BLUE, 0, side, velocity, 1,
                                                    g_hit_sparks_ground_param);
                if (particle) {
                    particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 7);
                }
                particle = part_spawn_ground_effect(point, 40, size * 0.175f, size * 0.7f, WHITE, 1, -side,
                                                    velocity, 1, g_hit_sparks_ground_param);
            }
        }
        if (particle) {
            particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 7);
        }
    }
}

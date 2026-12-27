#include "common.h"
#include "pal_units.h"
#include "structs/particle.h"
#include "vector_math.h"
#include "game/math.h"
/* part_spawn_hit_sparks_pal, the PAL copy of part_spawn_hit_sparks: the same C, where the 60 Hz step 1/60 becomes 0.020000001f, the lifetimes 60 and 40 become 50 and 33, and the last particle argument gains a * 1.44f. */
#include "structs/hero.h"
#include "structs/camera.h"

#define ANGLE_60 DEG(60) /* 60 degrees */
#define BLUE 0x7F800000
#define WHITE 0x7F7F7F7F
extern float g_camera_eye[]; extern char g_camera_position[];
extern int g_spherical_world;
extern float g_hit_sparks_speed_min __attribute__((sda));
extern float g_hit_sparks_speed_max __attribute__((sda));
extern float g_hit_sparks_velocity_z_min __attribute__((sda));
extern float g_hit_sparks_velocity_z_max __attribute__((sda));
extern float g_hit_sparks_ground_param __attribute__((sda));
extern float g_hit_sparks_size_min __attribute__((sda));
extern float g_hit_sparks_size_max __attribute__((sda));
extern unsigned char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, int, float);

/* Emit paired particles, either outward or toward the camera. */
void part_spawn_hit_sparks_pal(char *pos, int count, int mode) {
    float velocity[4] __attribute__((aligned(16)));
    float point[4] __attribute__((aligned(16)));
    float direction[4] __attribute__((aligned(16)));
    float axis[4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    int i, side;
    float size, angle, speed;
    Particle *particle;

    FastVecSub(direction, g_camera_eye, (float *)pos);
    if (g_spherical_world == 0) {
        direction[2] = 0.0f;
        axis[0] = 0.0f;
        axis[1] = 0.0f;
        axis[2] = 1.0f;
        axis[3] = 1.0f;
    } else {
        FastVecSub(offset, pos, g_camera_position);
        vec_scale_to_length(axis, offset, 1.0f);
        FastVecScale(offset, axis, FastVecDot(axis, direction));
        FastVecSub(direction, direction, offset);
    }
    for (i = 0; i < count; i++) {
        size = math_random_float_range(g_hit_sparks_size_min, g_hit_sparks_size_max);
        side = math_random_int_below(2);
        if (side == 0)
            side--;
        angle = math_random_float_range(-1.0471977f, 1.0471977f);
        math_apply_axis_rotation_to_quat(velocity, direction, axis, angle);
        speed = math_random_float_range(g_hit_sparks_speed_min, g_hit_sparks_speed_max) * 0.020000001f;
        vec_scale_to_length(velocity, velocity, speed);
        velocity[2] = math_random_float_range(g_hit_sparks_velocity_z_min, g_hit_sparks_velocity_z_max) * 0.020000001f;
        qcopy(point, pos);
        point[0] += math_random_signed_float_range(0.0f, 0.15f);
        point[1] += math_random_signed_float_range(0.0f, 0.15f);
        point[2] += math_random_signed_float_range(0.0f, 0.15f);
        if (mode == 0) {
            if (!(rand() & 1)) {
                FastVecScale(velocity, velocity, 1.5f);
                particle = part_spawn_ground_effect(point, 50, size * 0.35f, size, 0x7F800000, 0, side, velocity, 1, g_hit_sparks_ground_param * 1.44f);
                if (particle)
                    particle->draw_range = FloatToInt(4.0f) + 0x70;
                particle = part_spawn_ground_effect(point, 50, size * 0.245f, size * 0.7f, 0x7F7F7F7F, 1, -side, velocity, 1, g_hit_sparks_ground_param * 1.44f);
            } else {
                FastVecSub(offset, g_camera_eye, point);
                vec_scale_to_length(offset, offset, speed);
                FastVecAdd(velocity, velocity, offset);
                particle = part_spawn_ground_effect(point, 33, size * 2.05f, size, 0x7F800000, 0, side, velocity, 1, g_hit_sparks_ground_param * 1.44f);
                if (particle)
                    particle->draw_range = FloatToInt(4.0f) + 0x70;
                particle = part_spawn_ground_effect(point, 33, size * 1.4350001f, size * 0.7f, 0x7F7F7F7F, 1, -side, velocity, 1, g_hit_sparks_ground_param * 1.44f);
            }
        } else {
            if (!(rand() & 1)) {
                FastVecScale(velocity, velocity, 1.5f);
                particle = part_spawn_ground_effect(point, 50, size * 0.3f, size, 0x7F800000, 0, side, velocity, 1, g_hit_sparks_ground_param * 1.44f);
                if (particle)
                    particle->draw_range = FloatToInt(4.0f) + 0x70;
                particle = part_spawn_ground_effect(point, 50, size * PAL_SPEED(0.175f), size * 0.7f, 0x7F7F7F7F, 1, -side, velocity, 1, g_hit_sparks_ground_param * 1.44f);
            } else {
                FastVecSub(offset, g_camera_eye, point);
                vec_scale_to_length(offset, offset, speed);
                FastVecAdd(velocity, velocity, offset);
                particle = part_spawn_ground_effect(point, 33, size * 0.25f, size, 0x7F800000, 0, side, velocity, 1, g_hit_sparks_ground_param * 1.44f);
                if (particle)
                    particle->draw_range = FloatToInt(4.0f) + 0x70;
                particle = part_spawn_ground_effect(point, 33, size * 0.175f, size * 0.7f, 0x7F7F7F7F, 1, -side, velocity, 1, g_hit_sparks_ground_param * 1.44f);
            }
        }
        if (particle) {
            particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 7);
        }
    }
}

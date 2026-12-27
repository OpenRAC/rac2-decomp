#include "common.h"
#include "structs/camera.h"
#include "structs/particle.h"
#include "vector_math.h"

extern CameraSystem g_camera_l04;
extern char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, int, float);

/* Emits paired particles with opposite spin and randomized velocities. */
void part_spawn_paired_sparks_l04_pal(float *position, int count) {
    float velocity[4], point[4], to_camera[4], axis[4], offset[4];
    float size, angle;
    int i;
    int side;
    Particle *particle;
    FastVecSub(to_camera, g_camera_l04.pos, position);
    vec_scale_to_length(offset, to_camera, 0.3f);
    to_camera[2] = 0;
    axis[0] = 0;
    axis[1] = 0;
    axis[2] = 1.0f;
    axis[3] = 1.0f;
    for (i = 0; i < count; i++) {
        size = math_random_float_range(0.5f, 2.0f);
        side = math_random_int_below(2);
        if (!side) side--;
        angle = math_random_float_range(-1.0471977f, 1.0471977f);
        math_apply_axis_rotation_to_quat(velocity, to_camera, axis, angle);
        vec_scale_to_length(velocity, velocity, math_random_float_range(0.05f, 3.0f) * 0.020000001f);
        velocity[2] = math_random_float_range(1.0f, 5.0f) * 0.020000001f;
        FastVecAdd(point, position, offset);
        position[0] += math_random_signed_float_range(0, 0.15f);
        position[1] += math_random_signed_float_range(0, 0.15f);
        position[2] += math_random_signed_float_range(0, 0.15f);
        particle = part_spawn_ground_effect(point, 50, size * 0.1f, size, 0x80CA00CB, 0, side, velocity, 0, 0.0028800003f);
        if (particle) particle->draw_range = FloatToInt(4.0f) + 0x70;
        particle = part_spawn_ground_effect(point, 50, size * 0.07f, size * 0.7f, 0x7F7F7F7F, 1, -side, velocity, 0, 0.0028800003f);
        if (particle) particle->draw_range = FloatToInt(4.0f) + 0x70;
    }
}

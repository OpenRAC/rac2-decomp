#include "common.h"
#include "pal_units.h"
#include "structs/particle.h"
#include "vector_math.h"
/* part_l11_spawn_paired_sparks_pal, the PAL copy of part_l11_spawn_paired_sparks: the same C, where template sibling part_l04_spawn_spinning_pairs_pal. */

extern char g_camera_l04_position[];
extern char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, int, float);

/* Emits paired particles with opposite spin and randomized velocities. */
void part_l11_spawn_paired_sparks_pal(float *pos, int count) {
    float velocity[4], origin[4], direction[4], axis[4], offset[4];
    float size, angle;
    int i;
    int sign;
    Particle *particle;
    FastVecSub(direction, (float *)g_camera_l04_position, pos);
    vec_scale_to_length((char *)offset, (char *)direction, 0.3f);
    direction[2] = 0;
    axis[0] = 0;
    axis[1] = 0;
    axis[2] = 1.0f;
    axis[3] = 1.0f;
    for (i = 0; i < count; i++) {
        size = math_random_float_range(0.5f, 2.0f);
        sign = math_random_int_below(2);
        if (!sign) sign--;
        angle = math_random_float_range(-DEG(60), DEG(60));
        math_apply_axis_rotation_to_quat(velocity, direction, axis, angle);
        vec_scale_to_length((char *)velocity, (char *)velocity, math_random_float_range(0.05f, 3.0f) * PAL_SPEED(PER_SEC(1)));
        velocity[2] = math_random_float_range(1.0f, 5.0f) * PAL_SPEED(PER_SEC(1));
        FastVecAdd(origin, pos, offset);
        pos[0] += math_random_signed_float_range(0, 0.15f);
        pos[1] += math_random_signed_float_range(0, 0.15f);
        pos[2] += math_random_signed_float_range(0, 0.15f);
        particle = part_spawn_ground_effect(origin, 50, size * 0.1f, size, 0x7F207F7F, 0, sign, velocity, 0, PAL_ACCEL(0.002f));
        if (particle) particle->draw_range = FloatToInt(4.0f) + 0x70;
        particle = part_spawn_ground_effect(origin, 50, size * 0.07f, size * 0.7f, 0x7F7F7F7F, 1, -sign, velocity, 0, PAL_ACCEL(0.002f));
        if (particle) particle->draw_range = FloatToInt(4.0f) + 0x70;
    }
}

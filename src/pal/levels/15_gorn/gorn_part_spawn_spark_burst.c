#include "common.h"
#include "pal_units.h"
#include "structs/particle.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/math.h"

#include "structs/hero.h"
extern char g_camera_l15_position[];
extern s32 g_ship_damage_effect_count[] __attribute__((sda));
extern s32 g_gorn_ship_damage_joints[] SDATA(g_gorn_ship_damage_joints);
extern s32 g_gorn_ship_part_joints[] SDATA(g_gorn_ship_part_joints);
extern u8 g_ship_sound_slots[];
extern int g_tether_l15_active[] __attribute__((sda));
extern unsigned char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, int, float);

/* Spawns a burst of count sparks at pos, thrown out around the camera-facing axis with random size, speed and spin (PAL). */
void gorn_part_spawn_spark_burst_pal(char *pos, int count, int mode) {
    float velocity[4] __attribute__((aligned(16)));
    float point[4] __attribute__((aligned(16)));
    float direction[4] __attribute__((aligned(16)));
    float axis[4] __attribute__((aligned(16)));
    float extra[4] __attribute__((aligned(16)));
    int i, sign;
    float size, angle, speed;
    Particle *particle;

    FastVecSub(direction, g_camera_l15_position, (float *)pos);
    if (g_tether_l15_active[0] == 0) {
        direction[2] = 0.0f;
        axis[0] = 0.0f; axis[1] = 0.0f; axis[2] = 1.0f; axis[3] = 1.0f;
    } else {
        FastVecSub(extra, pos, g_hero.motion.gravity_point);
        vec_scale_to_length(axis, extra, 1.0f);
        FastVecScale(extra, axis, FastVecDot(axis, direction));
        FastVecSub(direction, direction, extra);
    }
    for (i = 0; i < count; i++) {
        size = math_random_float_range(0.75f, 2.0f);
        sign = math_random_int_below(2);
        if (sign == 0)
            sign--;
        angle = math_random_float_range(-DEG(60), DEG(60));
        math_apply_axis_rotation_to_quat(velocity, direction, axis, angle);
        speed = math_random_float_range(0.05f, 3.0f) * (0.020000001f);
        vec_scale_to_length((char *)velocity, (char *)velocity, speed);
        velocity[2] = math_random_float_range(1.0f, 5.0f) * (0.020000001f);
        qcopy(point, pos);
        point[0] += math_random_signed_float_range(0.0f, 0.15f);
        point[1] += math_random_signed_float_range(0.0f, 0.15f);
        point[2] += math_random_signed_float_range(0.0f, 0.15f);
        if (mode == 0) {
            if (!(rand() & 1)) {
                FastVecScale(velocity, velocity, 1.5f);
                particle = part_spawn_ground_effect(point, 50, size * 0.35f, size, 0x7F800000, 0, sign, velocity, 0, PAL_ACCEL(0.002f));
                if (particle)
                    particle->draw_range = FloatToInt(4.0f) + 0x70;
                particle = part_spawn_ground_effect(point, 50, size * 0.245f, size * 0.7f, 0x7F7F7F7F, 1, -sign, velocity, 0, PAL_ACCEL(0.002f));
            } else {
                FastVecSub(extra, g_camera_l15_position, point);
                vec_scale_to_length((char *)extra, (char *)extra, speed);
                FastVecAdd((char *)velocity, (char *)velocity, (char *)extra);
                particle = part_spawn_ground_effect(point, 33, size * 2.05f, size, 0x7F800000, 0, sign, velocity, 0, PAL_ACCEL(0.002f));
                if (particle)
                    particle->draw_range = FloatToInt(4.0f) + 0x70;
                particle = part_spawn_ground_effect(point, 33, size * 1.4350001f, size * 0.7f, 0x7F7F7F7F, 1, -sign, velocity, 0, PAL_ACCEL(0.002f));
            }
        } else {
            if (!(rand() & 1)) {
                FastVecScale(velocity, velocity, 1.5f);
                particle = part_spawn_ground_effect(point, 50, size * 0.3f, size, 0x7F800000, 0, sign, velocity, 0, PAL_ACCEL(0.002f));
                if (particle)
                    particle->draw_range = FloatToInt(4.0f) + 0x70;
                particle = part_spawn_ground_effect(point, 50, size * PAL_SPEED(0.175f), size * 0.7f, 0x7F7F7F7F, 1, -sign, velocity, 0, PAL_ACCEL(0.002f));
            } else {
                FastVecSub(extra, g_camera_l15_position, point);
                vec_scale_to_length((char *)extra, (char *)extra, speed);
                FastVecAdd((char *)velocity, (char *)velocity, (char *)extra);
                particle = part_spawn_ground_effect(point, 33, size * 0.25f, size, 0x7F800000, 0, sign, velocity, 0, PAL_ACCEL(0.002f));
                if (particle)
                    particle->draw_range = FloatToInt(4.0f) + 0x70;
                particle = part_spawn_ground_effect(point, 33, size * 0.175f, size * 0.7f, 0x7F7F7F7F, 1, -sign, velocity, 0, PAL_ACCEL(0.002f));
            }
        }
        if (particle)
            particle->draw_range = FloatToInt(4.0f) + 0x70;
    }
}

/* part_spawn_fragment_fan_and_smoke_pal, the PAL copy of part_spawn_fragment_fan_and_smoke: the same C, where expr 0.016666668f becomes 0.020000001f; scale g_fragment_cloud_life; rename part_spawn_cloud becomes part_spawn_cloud_pal. */
#include "common.h"
#include "structs/particle.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"
typedef float Vector[4] __attribute__((aligned(16)));

extern float g_fragment_fan_angle __attribute__((sda));
extern float g_fragment_jitter_range __attribute__((sda));
extern int g_fragment_cloud_alpha __attribute__((sda));
extern int g_fragment_cloud_color __attribute__((sda));
extern unsigned int g_fragment_cloud_life __attribute__((sda));
extern float g_fragment_spawn_param_b __attribute__((sda));
extern float g_fragment_speed_min __attribute__((sda));
extern float g_fragment_speed_max __attribute__((sda));
extern float g_fragment_size_min __attribute__((sda));
extern float g_fragment_size_max __attribute__((sda));
extern float g_fragment_spawn_param_a __attribute__((sda));
extern char *part_spawn_cloud_pal(void *, void *, unsigned int, int, int, int, float, float, float, float, float);

/* Emit a rotating fan of fragments followed by smoke particles. */
void part_spawn_fragment_fan_and_smoke_pal(Moby *moby)
{
    Vector rotation, direction, base, origin, velocity, jitter, drift;
    float angle = 0.0f;
    int count;
    *(VecQuad *)base = 0;
    base[0] = 0.3f;
    base[1] = -1.0f;
    base[3] = 1.0f;
    matrix_mul_vec3(base, base, moby->rot_rows);
    FastVecAdd(origin, moby->position, base);
    moby->command = 5;
    math_apply_axis_rotation_to_quat(base, g_hero.basis, g_hero.basis[1], DEG(20));
    qcopy(direction, base);
    for (count = 0; count < 20; count++) {
        Particle *fragment;
        angle = FastAddRotations(angle, math_random_float_range(0.0f, DEG(36)));
        FastVecScale(velocity, direction, math_random_float_range(0.120000005f, PAL_SPEED(0.3f)));
        fragment = part_spawn_streak_effect(origin, velocity);
        if (fragment) {
            char *tail = &fragment->data[16];
            float duration = 2.0f;
            float rate = 0.05f;
            float scale = 0.5f;
            FastVecScale(velocity, direction, 0.75f);
            FastVecAdd((char *)fragment->position, origin, velocity);
            qcopy((char *)fragment->data, origin);
            *(float *)(tail + 0xC) = duration;
            fragment->position[3] = rate;
            *(float *)&fragment->data[12] = scale;
            fragment->color = 0x307F7F7F;
            *(int *)&fragment->size = 0x307F7F7F;
        }
        if (math_fabs(angle) > 0.00001f) {
            math_build_axis_angle_quat(rotation, g_hero.basis, angle);
            vec_rotate_by_quaternion(direction, base, rotation);
        }
    }
    angle = 0.0f;
    math_apply_axis_rotation_to_quat(base, g_hero.basis, g_hero.basis[1], g_fragment_fan_angle * DEG(1));
    qcopy(direction, base);
    qzero_nc(drift);
    if (g_hero.grounded_frames)
        FastVecScale(drift, g_hero.motion.displacement, 1.7f);
    for (count = 0; count < 20; count++) {
        unsigned int color;
        int spin;
        float size;
        angle = FastAddRotations(angle, math_random_float_range(0.0f, DEG(36)));
        FastVecScale(velocity, direction, math_random_float_range(g_fragment_speed_min * (0.020000001f),
                                                       g_fragment_speed_max * (0.020000001f)));
        FastVecAdd(velocity, velocity, drift);
        color = PAL_FRAMES(g_fragment_cloud_life);
        spin = FloatToInt(math_random_signed_float_range(1.0f, 2.0f));
        jitter[0] = origin[0] + math_random_signed_float_range(0.0f, g_fragment_jitter_range);
        jitter[1] = origin[1] + math_random_signed_float_range(0.0f, g_fragment_jitter_range);
        jitter[2] = origin[2] + math_random_signed_float_range(0.0f, g_fragment_jitter_range);
        size = math_random_float_range(g_fragment_size_min, g_fragment_size_max) * 210000.0f;
        FastVecSub(jitter, jitter, velocity);
        part_spawn_cloud_pal(jitter, velocity, color, g_fragment_cloud_alpha, g_fragment_cloud_color, spin,
                      size, g_fragment_spawn_param_a, g_fragment_spawn_param_b, 0.0f, 0.0f);
        if (math_fabs(angle) > 0.00001f) {
            math_build_axis_angle_quat(rotation, g_hero.basis, angle);
            vec_rotate_by_quaternion(direction, base, rotation);
        }
    }
}

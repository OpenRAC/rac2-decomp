#include "common.h"
#include "pvars/gorn_armed_enemy.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern short g_part_channel_timers[] MACRO_ADDR, g_part_channel_counters[] MACRO_ADDR, g_part_channel_reload_values[] MACRO_ADDR;
extern Vec4 g_part_channel_points[4][10] NOT_SDA;
extern float g_gorn_effect_jitter_small __attribute__((sda)), g_gorn_effect_jitter_large __attribute__((sda)), g_gorn_effect_tangent_length __attribute__((sda));
extern int FastDecTimer(short *);
extern float math_random_float_range(float, float), math_random_signed_float_range(float, float);
extern void FastVecSub(void *, void *, void *), FastVecAdd(void *, void *, void *), vec_scale_to_length(void *, void *, float);
extern void math_l00_interpolate_cubic_vector(void *, void *, void *, void *, void *, float);
/* For each of four channels whose timer expired: rearms it and rebuilds its jittered ten-point curves. */
void RebuildExpiredChannelCurves(Moby *moby)
{
    Vec4 origin, tangent, point;
    GornArmedEnemyVars *vars = moby->pvars;
    int channel;
    for (channel = 0; channel < 4; channel++) {
        if (!FastDecTimer(&g_part_channel_timers[channel]))
            continue;
        g_part_channel_counters[channel] = 0;
        g_part_channel_timers[channel] = g_part_channel_reload_values[channel];
        qcopy(&origin, vars->end);
        origin.f[0] += math_random_float_range(-30, 30);
        origin.f[1] += math_random_float_range(-30, 30);
        origin.f[2] += math_random_float_range(-30, 30);
        qcopy(vars->control_1, vars->end);
        qcopy(vars->control_2, vars->end);
        qcopy(vars->control_3, vars->end);
        {
            float positive = 60.0f, negative = -60.0f;
            vars->control_1[0] += math_random_float_range(negative, positive);
            vars->control_1[1] += math_random_float_range(negative, positive);
            vars->control_1[2] += math_random_float_range(negative, positive);
            vars->control_2[0] += math_random_float_range(negative, positive);
            vars->control_2[1] += math_random_float_range(negative, positive);
            vars->control_2[2] += math_random_float_range(negative, positive);
            vars->control_3[0] += math_random_float_range(negative, positive);
            vars->control_3[1] += math_random_float_range(negative, positive);
            vars->control_3[2] += math_random_float_range(negative, positive);
        }
        FastVecSub(&tangent, &origin, vars);
        vec_scale_to_length(&tangent, &tangent, g_gorn_effect_tangent_length);
        FastVecAdd(&tangent, &origin, &tangent);
        {
            int i;

            for (i = 0; i < 10; i++) {
                float t = i * 0.1f;
                if (i == 9) t = 1.0f;
                math_l00_interpolate_cubic_vector(&point, vars, &origin, &tangent, &tangent, t);
                qcopy(&g_part_channel_points[channel][i], &point);
            }
        }
        {
            int i;

            for (i = 1; i < 9; i++) {
                qcopy(&point, &g_part_channel_points[0][i]);
                point.f[0] += math_random_signed_float_range(0, g_gorn_effect_jitter_small);
                point.f[1] += math_random_signed_float_range(0, g_gorn_effect_jitter_small);
                point.f[2] += math_random_signed_float_range(0, g_gorn_effect_jitter_small);
                qcopy(&g_part_channel_points[0][i], &point);
            }
        }
        {
            int i;

            for (i = 1; i < 9; i++) {
                qcopy(&point, &g_part_channel_points[0][i]);
                point.f[0] += math_random_signed_float_range(0, g_gorn_effect_jitter_large);
                point.f[1] += math_random_signed_float_range(0, g_gorn_effect_jitter_large);
                point.f[2] += math_random_signed_float_range(0, g_gorn_effect_jitter_large);
                qcopy(&g_part_channel_points[1][i], &point);
            }
        }
        {
            int i;

            for (i = 3; i < 10; i++) {
                float t = i * 0.1f;
                if (i == 9) t = 1.0f;
                math_l00_interpolate_cubic_vector(&point, vars, vars->control_1, &tangent, &tangent, t);
                qcopy(&g_part_channel_points[channel][i], &point);
            }
        }
        {
            int i;

            for (i = 1; i < 9; i++) {
                qcopy(&point, &g_part_channel_points[0][i]);
                point.f[0] += math_random_signed_float_range(0, g_gorn_effect_jitter_large);
                point.f[1] += math_random_signed_float_range(0, g_gorn_effect_jitter_large);
                point.f[2] += math_random_signed_float_range(0, g_gorn_effect_jitter_large);
                qcopy(&g_part_channel_points[2][i], &point);
            }
        }
        {
            int i;

            for (i = 6; i < 10; i++) {
                float t = i * 0.1f;
                if (i == 9) t = 1.0f;
                math_l00_interpolate_cubic_vector(&point, vars, vars->control_2, &tangent, &tangent, t);
                qcopy(&g_part_channel_points[channel][i], &point);
            }
        }
        {
            int i;

            for (i = 1; i < 9; i++) {
                qcopy(&point, &g_part_channel_points[0][i]);
                point.f[0] += math_random_signed_float_range(0, g_gorn_effect_jitter_large);
                point.f[1] += math_random_signed_float_range(0, g_gorn_effect_jitter_large);
                point.f[2] += math_random_signed_float_range(0, g_gorn_effect_jitter_large);
                qcopy(&g_part_channel_points[3][i], &point);
            }
        }
        {
            int i;

            for (i = 8; i < 10; i++) {
                float t = i * 0.1f;
                if (i == 9) t = 1.0f;
                math_l00_interpolate_cubic_vector(&point, vars, vars->control_3, &tangent, &tangent, t);
                qcopy(&g_part_channel_points[channel][i], &point);
            }
        }
    }
}

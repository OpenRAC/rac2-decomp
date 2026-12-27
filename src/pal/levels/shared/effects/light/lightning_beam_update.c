#include "common.h"
#include "structs/moby_blocks.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "structs/collision.h"
#include "structs/particle.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/collision.h"
/* lightning_beam_update_l00_pal, the PAL copy of lightning_beam_update_l00: the same C, where the spark timers get
 * the 50 Hz scale, the spawn step and its reach are scaled by 1.2f, the spawn lifetime drops from 30
 * to 25 and the per-frame 1/60 becomes 1/50. Spill slots follow gcse's expression-table order, which
 * depends on the insn count at gcse and on i's pseudo number: the locals' initialisers and the
 * function-scope declarations of color, count, a and b are part of that. The spawn copies use
 * qcopy_nc: the call that follows reads the copied vector itself. */
#include "pvars/sheepinator_gun.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/particles.h"
#include "game/render.h"

typedef struct { int c[5]; } Colors;

extern Colors g_lightning_beam_colors NOT_SDA;

extern CollisionHit g_collision_hit_l00;
extern Vec4 g_zero_vector_l00;
extern unsigned char *g_part_tex_fading_drift_table_l00[];
extern signed char g_lightning_spark_alpha;

extern float g_aim_target_max_distance __attribute__((sda));
extern float g_lightning_beam_step __attribute__((sda));
extern float g_lightning_beam_angle_step __attribute__((sda));
extern float g_lightning_beam_segment_angle __attribute__((sda));
extern float g_lightning_beam_roll_step __attribute__((sda));
extern float g_lightning_beam_radius_start __attribute__((sda));
extern float g_lightning_beam_radius_end __attribute__((sda));
extern float g_lightning_spark_radius_start __attribute__((sda));
extern float g_lightning_spark_radius_end __attribute__((sda));
extern float g_lightning_segment_length_l00 __attribute__((sda));
extern float g_lightning_jitter_range __attribute__((sda));
extern float g_lightning_sideways_length __attribute__((sda));
extern int g_lightning_beam_segment_limit __attribute__((sda));
extern int g_lightning_beam_flag_value __attribute__((sda));
extern int g_lightning_spark_lifetime __attribute__((sda));
extern int g_lightning_spark_fade_time __attribute__((sda));
extern float g_lightning_step_speed __attribute__((sda));
extern float g_lightning_spark_size_end __attribute__((sda));
extern float g_lightning_spark_size_start __attribute__((sda));
extern float g_lightning_spark_fade_rate __attribute__((sda));

extern float g_lightning_segment_length_2_l00;
extern float g_lightning_spin_angle;
extern Vec4 g_lightning_spark_positions[3];
extern Vec4 g_lightning_spark_directions[3];
extern int g_lightning_spark_timers[3];
extern float g_lightning_spark_alphas[3];
extern float g_lightning_spark_ages[3];
extern float g_lightning_spark_sizes[3];
extern int g_lightning_spark_active[3];
extern int g_lightning_spark_cooldown;

extern Vec4 g_lightning_beam_points[];
extern Vec4 g_lightning_ribbon_inner_points[];
extern Vec4 g_lightning_ribbon_outer_points[];
extern Vec4 g_lightning_ribbon_surface_a[][20];

extern void DrawBeamRingAndRailEffects_pal();
extern Particle *part_spawn_ground_effect(void *, int, float, float, int, int, int, void *, float, int);
extern Particle *part_spawn_owned_particle(float, float, void *, int, int, int, int, void *, Moby *);

void lightning_beam_update_l00_pal(Moby *moby)
{
    float pull[4], segment[4], spin[4], end_point[4], scratch[4];
    char *disabled[128];
    float delta[4], sideways[4];
    SheepinatorGunVars *vars;
    TargetInfo *target_pvars = 0;
    float dist, fraction = 0.0f, blend, radius, angle, along, seg_length = 0.0f, scale;
    int disabled_count, tries, j = 0, spark_slot = 0, spark_index = 0, index = 0, sign = 0, segment_index = 0;
    Particle *particle = 0;
    int color, count;
    float tilt_jitter, turn_jitter;

    spin[3] = 1.0f;
    vars = moby->pvars;
    *(int *)spin = 0;
    ResetBeamChainAndPulseState(moby);
    g_lightning_spin_angle = math_wrap_angle_to_pi(g_lightning_spin_angle + g_lightning_beam_angle_step);
    vec_scale_to_length(pull, moby->rot_rows[1], -g_lightning_segment_length_2_l00);
    if ((void *)vars->target != 0 && (target_pvars = moby_get_target_info(vars->target)) != 0) {
        FastVecScale(scratch, vars->target->rot_rows[2], target_pvars->aim_height);
        FastVecAdd(end_point, vars->target->position, scratch);
    } else {
        float x = vars->aim_x, y = vars->aim_y;
        vec_build_spherical_offset(end_point, g_aim_target_max_distance, x, y);
        FastVecAdd(end_point, end_point, vars);
    }
    disabled_count = 0;
    dist = g_aim_target_max_distance;
    tries = 0;
    if ((void *)vars->target == 0) {
        qcopy(scratch, vars);
        while (CollLine(scratch, end_point, 0x14, g_hero.moby, 0)) {
            CollisionHit *col;
            char *hit;
            if (++tries >= 7) break;
            if (g_collision_hit_l00.moby != 0 && (((Moby *)g_collision_hit_l00.moby)->oclass == MOBY_CLASS_SHEEP || ((Moby *)g_collision_hit_l00.moby)->oclass == MOBY_CLASS_DARK_SHEEP)) {
                disabled[disabled_count++] = g_collision_hit_l00.moby;
                ((Moby *)g_collision_hit_l00.moby)->collision = 0;
                if (disabled_count < 128) {
                    qcopy(scratch, &g_collision_hit_l00.point);
                    continue;
                }
            }
            {
                float off_axis[4];
                FastVecSub(delta, vars, &g_collision_hit_l00.point);
                along = FastVecDot(g_hero.moby->rot_rows[2], delta);
                FastVecScale(sideways, g_hero.moby->rot_rows[2], along);
                FastVecSub(off_axis, delta, sideways);
                dist = FastVecLength(off_axis);
            }
            break;
        }
        for (index = 0; index < disabled_count; index++) {
            *(int *)(disabled[index] + 0x98) = ((Moby *)disabled[index])->pclass->collision;
        }
    } else {
        FastVecSub(scratch, vars, vars->target->position);
        along = FastVecDot(g_hero.moby->rot_rows[2], scratch);
        FastVecScale(delta, g_hero.moby->rot_rows[2], along);
        FastVecSub(sideways, scratch, delta);
        dist = FastVecLength(sideways);
    }
    g_lightning_segment_length_2_l00 = dist * g_lightning_beam_step;
    qcopy(g_lightning_beam_points, vars);
    qcopy(g_lightning_ribbon_inner_points, vars);
    qcopy(g_lightning_ribbon_outer_points, vars);
    {
    int i;
    for (i = 1; i < 12; i++) {
        vec_transform_or_copy(&g_lightning_beam_points[i], &g_lightning_beam_points[i]);
        FastVecSub(segment, &g_lightning_beam_points[i], &g_lightning_beam_points[i - 1]);
        fraction = IntToFloat(i) * g_lightning_beam_step;
        blend = fraction * -0.49999997f + 0.9f;
        if (g_lightning_beam_segment_limit < i && (void *)vars->target != 0) {
            FastVecSub(scratch, vars->target->position, &g_lightning_beam_points[i]);
            vec_scale_to_length(scratch, scratch, g_lightning_segment_length_2_l00);
            lerp_vector(pull, pull, scratch, 0.2f);
        }
        lerp_vector(scratch, segment, pull, blend);
        seg_length = FastVecLength(scratch);
        if (seg_length == 0.0f) {
            qcopy(&g_lightning_beam_points[i], &g_lightning_beam_points[i - 1]);
        } else {
            FastVecScale(scratch, scratch, g_lightning_segment_length_2_l00 / seg_length);
            FastVecAdd(&g_lightning_beam_points[i], &g_lightning_beam_points[i - 1], scratch);
        }
        FastVecSub(delta, &g_lightning_beam_points[i], &g_lightning_beam_points[i - 1]);
        FastVecCross(sideways, delta, g_hero.gravity_dir);
        vec_scale_to_length(sideways, sideways, g_lightning_beam_radius_start + (g_lightning_beam_radius_end - g_lightning_beam_radius_start) * fraction);
        {
        float off_axis[4];
        float ribbon_matrix[4][4];
        for (j = 0; j < 20; j++) {
            math_apply_axis_rotation_to_quat(off_axis, sideways, delta, (float)j * g_lightning_beam_roll_step);
            FastVecAdd(&g_lightning_ribbon_surface_a[i][j], off_axis, &g_lightning_beam_points[i]);
        }
        qcopy(ribbon_matrix[3], &g_lightning_beam_points[i]);
        vec_scale_to_length(ribbon_matrix[0], delta, 1.0f);
        vec_scale_to_length(ribbon_matrix[1], sideways, 1.0f);
        FastVecCross(ribbon_matrix[2], ribbon_matrix[1], ribbon_matrix[0]);
        radius = g_lightning_spark_radius_start + (g_lightning_spark_radius_end - g_lightning_spark_radius_start) * fraction;
        angle = math_wrap_angle_to_pi(g_lightning_spin_angle + g_lightning_beam_segment_angle * IntToFloat(i));
        spin[1] = radius * FastSin(angle);
        spin[2] = radius * FastCos(angle);
        transform_vector(&g_lightning_ribbon_inner_points[i], spin, ribbon_matrix);
        spin[2] = -spin[2];
        transform_vector(&g_lightning_ribbon_outer_points[i], spin, ribbon_matrix);
        }
    }
    }
    gfx_register_overlay_draw_callback(DrawBeamRingAndRailEffects_pal, moby);
    scale = math_random_float_range(0.1f, 1.7f);
    sign = math_random_int_below(2);
    if (sign == 0) sign = sign - 1;
    if (math_random_int_below(2) == 0) {
        qcopy_nc(scratch, &g_lightning_ribbon_inner_points[11]);
        particle = part_spawn_ground_effect(scratch, 0x19, scale * 0.1f, scale, 0x7F10107F, 0, sign, &g_zero_vector_l00, 0.003f, 1);
        if (particle) particle->texture = g_part_tex_fading_drift_table_l00[0][7];
        sign = -sign;
        particle = part_spawn_ground_effect(scratch, 0x19, scale * 0.07f, scale * 0.7f, 0x7F7F7F7F, 1, sign, &g_zero_vector_l00, 0.003f, 1);
        if (particle) particle->texture = g_part_tex_fading_drift_table_l00[0][7];
    }
    if (math_random_int_below(2) == 0) {
        qcopy_nc(scratch, &g_lightning_ribbon_outer_points[11]);
        particle = part_spawn_ground_effect(scratch, 0x19, scale * 0.1f, scale, 0x7F104FFF, 0, sign, &g_zero_vector_l00, 0.003f, 1);
        if (particle) particle->texture = g_part_tex_fading_drift_table_l00[0][7];
        sign = -sign;
        particle = part_spawn_ground_effect(scratch, 0x19, scale * 0.07f, scale * 0.7f, 0x7F7F7F7F, 1, sign, &g_zero_vector_l00, 0.003f, 1);
        if (particle) particle->texture = g_part_tex_fading_drift_table_l00[0][7];
    }
    FastVecSub(delta, &g_lightning_beam_points[1], g_lightning_beam_points);
    vec_scale_to_length(delta, delta, g_lightning_segment_length_l00 * 1.2f);
    if (math_random_int_below(2) == 0) {
        vec_scale_to_length(sideways, moby->rot_rows[1], g_lightning_sideways_length);
        FastVecAdd(scratch, g_lightning_beam_points, sideways);
        {
            Colors colors = g_lightning_beam_colors;
            float up[4], side[4];
            int color, count;
            float tilt_jitter, turn_jitter;
        color = colors.c[math_random_int_below(5)];
        tilt_jitter = math_random_signed_float_range(0.0f, g_lightning_jitter_range);
        turn_jitter = math_random_signed_float_range(0.0f, g_lightning_jitter_range);
        math_apply_axis_rotation_to_quat(up, delta, g_hero.gravity_dir, turn_jitter);
        FastVecCross(side, delta, g_hero.gravity_dir);
        math_apply_axis_rotation_to_quat(up, up, side, tilt_jitter);
        count = FloatToInt(dist * 1.2f / (g_lightning_segment_length_l00 * 1.2f));
        if ((void *)vars->target != 0) count *= 3;
        particle = part_spawn_owned_particle(scale * 0.1f, scale, scratch, count, color, 0, sign, up, vars->target);
        if (particle) particle->texture = g_part_tex_fading_drift_table_l00[0][6];
        particle = part_spawn_owned_particle(scale * 0.07f, scale * 0.7f, scratch, count, 0x7F7F7F7F, 1, -sign, up, vars->target);
        if (particle) particle->texture = g_part_tex_fading_drift_table_l00[0][6];
        }
    }
    if (fast_dec_word_timer(&g_lightning_spark_cooldown)) {
        g_lightning_spark_cooldown = PAL_FRAMES(g_lightning_beam_flag_value);
        for (spark_slot = 0; spark_slot < 3; spark_slot++) {
            if (g_lightning_spark_active[spark_slot] == 0) {
                g_lightning_spark_active[spark_slot] = 1;
                g_lightning_spark_timers[spark_slot] = PAL_FRAMES(g_lightning_spark_lifetime);
                g_lightning_spark_ages[spark_slot] = 0;
                g_lightning_spark_sizes[spark_slot] = g_lightning_spark_size_start;
                g_lightning_spark_alphas[spark_slot] = IntToFloat(g_lightning_spark_alpha);
                qcopy(&g_lightning_spark_positions[spark_slot], vars);
                FastVecSub(sideways, &g_lightning_beam_points[1], g_lightning_beam_points);
                vec_scale_to_length(&g_lightning_spark_directions[spark_slot], sideways, 1.0f);
                break;
            }
        }
    }
    {
    for (spark_index = 0; spark_index < 3; spark_index++) {
        if (g_lightning_spark_active[spark_index] != 0) {
            if (fast_dec_word_timer(&g_lightning_spark_timers[spark_index]) != 0) {
                g_lightning_spark_active[spark_index] = 0;
            } else {
                float step, travel_fraction, segment_remainder, inv_length;
                float off_axis[4];
                if (g_lightning_spark_timers[spark_index] < g_lightning_spark_fade_time) g_lightning_spark_alphas[spark_index] -= g_lightning_spark_fade_rate;
                step = g_lightning_step_speed * PAL_SPEED(PER_SEC(1));
                g_lightning_spark_ages[spark_index] += step;
                travel_fraction = g_lightning_spark_ages[spark_index] / g_aim_target_max_distance;
                if (travel_fraction > 1.0f) travel_fraction = 1.0f;
                g_lightning_spark_sizes[spark_index] = g_lightning_spark_size_start + (g_lightning_spark_size_end - g_lightning_spark_size_start) * travel_fraction;
                if (g_lightning_spark_ages[spark_index] >= g_aim_target_max_distance) {
                    FastVecScale(sideways, &g_lightning_spark_directions[spark_index], step);
                    FastVecAdd(&g_lightning_spark_positions[spark_index], &g_lightning_spark_positions[spark_index], sideways);
                } else {
                    segment_index = FloatToInt(g_lightning_spark_ages[spark_index] / g_lightning_segment_length_2_l00);
                    segment_remainder = g_lightning_spark_ages[spark_index] - IntToFloat(segment_index) * g_lightning_segment_length_2_l00;
                    qcopy(&g_lightning_spark_positions[spark_index], &g_lightning_beam_points[segment_index]);
                    if (segment_index == 11) FastVecSub(sideways, &g_lightning_beam_points[segment_index], &g_lightning_beam_points[segment_index + -1]);
                    else FastVecSub(sideways, &g_lightning_beam_points[segment_index + 1], &g_lightning_beam_points[segment_index]);
                    inv_length = FastVecLength(sideways);
                    if (inv_length != 0.0f) {
                        inv_length = 1.0f / inv_length;
                        FastVecScale(off_axis, sideways, segment_remainder * inv_length);
                        FastVecAdd(&g_lightning_spark_positions[spark_index], &g_lightning_spark_positions[spark_index], off_axis);
                        vec_scale_to_length(off_axis, sideways, inv_length);
                        lerp_vector(&g_lightning_spark_directions[spark_index], &g_lightning_spark_directions[spark_index], off_axis, 0.1f);
                        vec_scale_to_length(&g_lightning_spark_directions[spark_index], &g_lightning_spark_directions[spark_index], 1.0f);
                    }
                }
            }
        }
    }
    }
}

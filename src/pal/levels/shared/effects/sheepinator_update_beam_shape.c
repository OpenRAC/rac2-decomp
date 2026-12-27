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
/* sheepinator_update_beam_shape_pal, the PAL copy of sheepinator_update_beam_shape: the same C, where the spark timers get
 * the 50 Hz scale, the spawn step and its reach are scaled by 1.2f, the spawn lifetime drops from 30
 * to 25 and the per-frame 1/60 becomes 1/50. Twin of lightning_beam_update_l00_pal. Spill slots follow gcse's
 * expression-table order, which depends on the insn count at gcse and on i's pseudo number: the
 * locals' initialisers and the function-scope declarations of color, count, a and b are part of
 * that. The spawn copies use qcopy_nc: the call that follows reads the copied vector itself. */
#include "pvars/sheepinator_gun.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/particles.h"
#include "game/render.h"

typedef struct { int c[5]; } Colors;

extern Colors g_sheepinator_beam_colors NOT_SDA;

extern CollisionHit g_collision_hit_l00;
extern Vec4 g_zero_vector_l00;
extern unsigned char *g_part_tex_fading_drift_table_l00[];
extern signed char g_sheepinator_beam_byte_param;

extern float g_sheepinator_beam_range __attribute__((sda));
extern float g_sheepinator_beam_step_scale __attribute__((sda));
extern float g_sheepinator_beam_twist_rate __attribute__((sda));
extern float g_sheepinator_beam_twist_step __attribute__((sda));
extern float g_sheepinator_beam_sample_angle __attribute__((sda));
extern float g_sheepinator_beam_side_start __attribute__((sda));
extern float g_sheepinator_beam_side_end __attribute__((sda));
extern float g_sheepinator_beam_radius_start __attribute__((sda));
extern float g_sheepinator_beam_radius_end __attribute__((sda));
extern float g_sheepinator_beam_segment_length __attribute__((sda));
extern float g_sheepinator_beam_jitter __attribute__((sda));
extern float g_sheepinator_beam_offset_length __attribute__((sda));
extern int g_sheepinator_beam_min_segments __attribute__((sda));
extern int g_sheepinator_beam_particle_init __attribute__((sda));
extern int g_sheepinator_beam_particle_life __attribute__((sda));
extern int g_sheepinator_beam_fade_threshold __attribute__((sda));
extern float g_sheepinator_beam_particle_speed __attribute__((sda));
extern float g_sheepinator_beam_size_end __attribute__((sda));
extern float g_sheepinator_beam_size_start __attribute__((sda));
extern float g_sheepinator_beam_fade_step __attribute__((sda));

extern float g_sheepinator_segment_length;
extern float g_sheepinator_spin_angle;
extern Vec4 g_sheepinator_spark_positions[3];
extern Vec4 g_sheepinator_spark_directions[3];
extern int g_sheepinator_spark_timers[3];
extern float g_sheepinator_spark_alphas[3];
extern float g_sheepinator_spark_ages[3];
extern float g_sheepinator_spark_sizes[3];
extern int g_sheepinator_spark_active[3];
extern int g_sheepinator_spark_cooldown;

extern Vec4 g_sheepinator_beam_points[];
extern Vec4 g_sheepinator_ribbon_inner_points[];
extern Vec4 g_sheepinator_ribbon_outer_points[];
extern Vec4 g_sheepinator_ribbon_surface_a[][20];

extern void DrawScrollingRingMesh_pal();
extern Particle *part_spawn_ground_effect(void *, int, float, float, int, int, int, void *, float, int);
extern Particle *part_spawn_owned_particle(float, float, void *, int, int, int, int, void *, Moby *);

/* Moves and bends the Sheepinator beam toward its target, adds sparks along it, and moves three travelling sparks. (PAL: 50 Hz timings) */
void sheepinator_update_beam_shape_pal(Moby *object)
{
    float sag[4], segment[4], ring_offset[4], beam_end[4], temp[4];
    char *disabled[128];
    float edge[4], axis_b[4];
    SheepinatorGunVars *obj;
    TargetInfo *target_info = 0;
    float beam_length, progress = 0.0f, pull, radius, angle, dot, len = 0.0f, scale;
    int disabled_count, tries, j = 0, k = 0, kk = 0, disabled_index = 0, sign = 0, seg = 0;
    Particle *particle = 0;
    int color, count;
    float side_jitter, up_jitter;

    ring_offset[3] = 1.0f;
    obj = object->pvars;
    *(int *)ring_offset = 0;
    sheepinator_reset_beam(object);
    g_sheepinator_spin_angle = math_wrap_angle_to_pi(g_sheepinator_spin_angle + g_sheepinator_beam_twist_rate);
    FastVecScale(sag, object->rot_rows[1], -g_sheepinator_segment_length);
    if ((void *)obj->target != 0 && (target_info = moby_get_target_info(obj->target)) != 0) {
        FastVecScale(temp, obj->target->rot_rows[2], target_info->aim_height);
        FastVecAdd(beam_end, obj->target->position, temp);
    } else {
        float x = obj->aim_x, y = obj->aim_y;
        vec_build_spherical_offset(beam_end, g_sheepinator_beam_range, x, y);
        FastVecAdd(beam_end, beam_end, obj);
    }
    disabled_count = 0;
    beam_length = g_sheepinator_beam_range;
    tries = 0;
    if ((void *)obj->target == 0) {
        qcopy(temp, obj);
        while (CollLine(temp, beam_end, 0x14, g_hero.moby, 0)) {
            CollisionHit *col;
            char *hit;
            if (++tries >= 7) break;
            if (g_collision_hit_l00.moby != 0 && (((Moby *)g_collision_hit_l00.moby)->oclass == MOBY_CLASS_SHEEP || ((Moby *)g_collision_hit_l00.moby)->oclass == MOBY_CLASS_DARK_SHEEP)) {
                disabled[disabled_count++] = g_collision_hit_l00.moby;
                ((Moby *)g_collision_hit_l00.moby)->collision = 0;
                if (disabled_count < 128) {
                    qcopy(temp, &g_collision_hit_l00.point);
                    continue;
                }
            }
            {
                float sample[4];
                FastVecSub(edge, obj, &g_collision_hit_l00.point);
                dot = FastVecDot(g_hero.moby->rot_rows[2], edge);
                FastVecScale(axis_b, g_hero.moby->rot_rows[2], dot);
                FastVecSub(sample, edge, axis_b);
                beam_length = FastVecLength(sample);
            }
            break;
        }
        for (disabled_index = 0; disabled_index < disabled_count; disabled_index++) {
            *(int *)(disabled[disabled_index] + 0x98) = ((Moby *)disabled[disabled_index])->pclass->collision;
        }
    } else {
        FastVecSub(temp, obj, obj->target->position);
        dot = FastVecDot(g_hero.moby->rot_rows[2], temp);
        FastVecScale(edge, g_hero.moby->rot_rows[2], dot);
        FastVecSub(axis_b, temp, edge);
        beam_length = FastVecLength(axis_b);
    }
    g_sheepinator_segment_length = beam_length * g_sheepinator_beam_step_scale;
    qcopy(g_sheepinator_beam_points, obj);
    qcopy(g_sheepinator_ribbon_inner_points, obj);
    qcopy(g_sheepinator_ribbon_outer_points, obj);
    {
    int i;
    for (i = 1; i < 12; i++) {
        vec_transform_or_copy(&g_sheepinator_beam_points[i], &g_sheepinator_beam_points[i]);
        FastVecSub(segment, &g_sheepinator_beam_points[i], &g_sheepinator_beam_points[i - 1]);
        progress = IntToFloat(i) * g_sheepinator_beam_step_scale;
        pull = progress * -0.49999997f + 0.9f;
        if (g_sheepinator_beam_min_segments < i && (void *)obj->target != 0) {
            FastVecSub(temp, obj->target->position, &g_sheepinator_beam_points[i]);
            vec_scale_to_length(temp, temp, g_sheepinator_segment_length);
            lerp_vector(sag, sag, temp, 0.2f);
        }
        lerp_vector(temp, segment, sag, pull);
        len = FastVecLength(temp);
        if (len == 0.0f) {
            qcopy(&g_sheepinator_beam_points[i], &g_sheepinator_beam_points[i - 1]);
        } else {
            FastVecScale(temp, temp, g_sheepinator_segment_length / len);
            FastVecAdd(&g_sheepinator_beam_points[i], &g_sheepinator_beam_points[i - 1], temp);
        }
        FastVecSub(edge, &g_sheepinator_beam_points[i], &g_sheepinator_beam_points[i - 1]);
        FastVecCross(axis_b, edge, g_hero.gravity_dir);
        vec_scale_to_length(axis_b, axis_b, g_sheepinator_beam_side_start + (g_sheepinator_beam_side_end - g_sheepinator_beam_side_start) * progress);
        {
        float sample[4];
        float ring_basis[4][4];
        for (j = 0; j < 20; j++) {
            math_apply_axis_rotation_to_quat(sample, axis_b, edge, (float)j * g_sheepinator_beam_sample_angle);
            FastVecAdd(&g_sheepinator_ribbon_surface_a[i][j], sample, &g_sheepinator_beam_points[i]);
        }
        qcopy(ring_basis[3], &g_sheepinator_beam_points[i]);
        vec_scale_to_length(ring_basis[0], edge, 1.0f);
        vec_scale_to_length(ring_basis[1], axis_b, 1.0f);
        FastVecCross(ring_basis[2], ring_basis[1], ring_basis[0]);
        radius = g_sheepinator_beam_radius_start + (g_sheepinator_beam_radius_end - g_sheepinator_beam_radius_start) * progress;
        angle = math_wrap_angle_to_pi(g_sheepinator_spin_angle + g_sheepinator_beam_twist_step * IntToFloat(i));
        ring_offset[1] = radius * FastSin(angle);
        ring_offset[2] = radius * FastCos(angle);
        transform_vector(&g_sheepinator_ribbon_inner_points[i], ring_offset, ring_basis);
        ring_offset[2] = -ring_offset[2];
        transform_vector(&g_sheepinator_ribbon_outer_points[i], ring_offset, ring_basis);
        }
    }
    }
    gfx_register_overlay_draw_callback(DrawScrollingRingMesh_pal, object);
    scale = math_random_float_range(0.1f, 1.7f);
    sign = math_random_int_below(2);
    if (sign == 0) sign = sign - 1;
    if (math_random_int_below(2) == 0) {
        qcopy_nc(temp, &g_sheepinator_ribbon_inner_points[11]);
        particle = part_spawn_ground_effect(temp, 0x19, scale * 0.1f, scale, 0x7F103FFF, 0, sign, &g_zero_vector_l00, 0.003f, 1);
        if (particle) particle->texture = g_part_tex_fading_drift_table_l00[0][7];
        sign = -sign;
        particle = part_spawn_ground_effect(temp, 0x19, scale * 0.07f, scale * 0.7f, 0x80808080, 1, sign, &g_zero_vector_l00, 0.003f, 1);
        if (particle) particle->texture = g_part_tex_fading_drift_table_l00[0][7];
    }
    if (math_random_int_below(2) == 0) {
        qcopy_nc(temp, &g_sheepinator_ribbon_outer_points[11]);
        particle = part_spawn_ground_effect(temp, 0x19, scale * 0.1f, scale, 0x80FF4F10, 0, sign, &g_zero_vector_l00, 0.003f, 1);
        if (particle) particle->texture = g_part_tex_fading_drift_table_l00[0][7];
        sign = -sign;
        particle = part_spawn_ground_effect(temp, 0x19, scale * 0.07f, scale * 0.7f, 0x80808080, 1, sign, &g_zero_vector_l00, 0.003f, 1);
        if (particle) particle->texture = g_part_tex_fading_drift_table_l00[0][7];
    }
    FastVecSub(edge, &g_sheepinator_beam_points[1], g_sheepinator_beam_points);
    vec_scale_to_length(edge, edge, g_sheepinator_beam_segment_length * 1.2f);
    if (math_random_int_below(2) == 0) {
        vec_scale_to_length(axis_b, object->rot_rows[1], g_sheepinator_beam_offset_length);
        FastVecAdd(temp, g_sheepinator_beam_points, axis_b);
        {
            Colors colors = g_sheepinator_beam_colors;
            float up[4], side[4];
            int color, count;
            float side_jitter, up_jitter;
        color = colors.c[math_random_int_below(5)];
        side_jitter = math_random_signed_float_range(0.0f, g_sheepinator_beam_jitter);
        up_jitter = math_random_signed_float_range(0.0f, g_sheepinator_beam_jitter);
        math_apply_axis_rotation_to_quat(up, edge, g_hero.gravity_dir, up_jitter);
        FastVecCross(side, edge, g_hero.gravity_dir);
        math_apply_axis_rotation_to_quat(up, up, side, side_jitter);
        count = FloatToInt(beam_length * 1.2f / (g_sheepinator_beam_segment_length * 1.2f));
        if ((void *)obj->target != 0) count *= 3;
        particle = part_spawn_owned_particle(scale * 0.1f, scale, temp, count, color, 0, sign, up, obj->target);
        if (particle) particle->texture = g_part_tex_fading_drift_table_l00[0][6];
        particle = part_spawn_owned_particle(scale * 0.07f, scale * 0.7f, temp, count, 0x7F7F7F7F, 1, -sign, up, obj->target);
        if (particle) particle->texture = g_part_tex_fading_drift_table_l00[0][6];
        }
    }
    if (fast_dec_word_timer(&g_sheepinator_spark_cooldown)) {
        g_sheepinator_spark_cooldown = PAL_FRAMES(g_sheepinator_beam_particle_init);
        for (k = 0; k < 3; k++) {
            if (g_sheepinator_spark_active[k] == 0) {
                g_sheepinator_spark_active[k] = 1;
                g_sheepinator_spark_timers[k] = PAL_FRAMES(g_sheepinator_beam_particle_life);
                g_sheepinator_spark_ages[k] = 0;
                g_sheepinator_spark_sizes[k] = g_sheepinator_beam_size_start;
                g_sheepinator_spark_alphas[k] = IntToFloat(g_sheepinator_beam_byte_param);
                qcopy(&g_sheepinator_spark_positions[k], obj);
                FastVecSub(axis_b, &g_sheepinator_beam_points[1], g_sheepinator_beam_points);
                vec_scale_to_length(&g_sheepinator_spark_directions[k], axis_b, 1.0f);
                break;
            }
        }
    }
    {
    for (kk = 0; kk < 3; kk++) {
        if (g_sheepinator_spark_active[kk] != 0) {
            if (fast_dec_word_timer(&g_sheepinator_spark_timers[kk]) != 0) {
                g_sheepinator_spark_active[kk] = 0;
            } else {
                float step, travel_fraction, rem, inv;
                float sample[4];
                if (g_sheepinator_spark_timers[kk] < g_sheepinator_beam_fade_threshold) g_sheepinator_spark_alphas[kk] -= g_sheepinator_beam_fade_step;
                step = g_sheepinator_beam_particle_speed * PAL_SPEED(PER_SEC(1));
                g_sheepinator_spark_ages[kk] += step;
                travel_fraction = g_sheepinator_spark_ages[kk] / g_sheepinator_beam_range;
                if (travel_fraction > 1.0f) travel_fraction = 1.0f;
                g_sheepinator_spark_sizes[kk] = g_sheepinator_beam_size_start + (g_sheepinator_beam_size_end - g_sheepinator_beam_size_start) * travel_fraction;
                if (g_sheepinator_spark_ages[kk] >= g_sheepinator_beam_range) {
                    FastVecScale(axis_b, &g_sheepinator_spark_directions[kk], step);
                    FastVecAdd(&g_sheepinator_spark_positions[kk], &g_sheepinator_spark_positions[kk], axis_b);
                } else {
                    seg = FloatToInt(g_sheepinator_spark_ages[kk] / g_sheepinator_segment_length);
                    rem = g_sheepinator_spark_ages[kk] - IntToFloat(seg) * g_sheepinator_segment_length;
                    qcopy(&g_sheepinator_spark_positions[kk], &g_sheepinator_beam_points[seg]);
                    if (seg == 11) FastVecSub(axis_b, &g_sheepinator_beam_points[seg], &g_sheepinator_beam_points[seg + -1]);
                    else FastVecSub(axis_b, &g_sheepinator_beam_points[seg + 1], &g_sheepinator_beam_points[seg]);
                    inv = FastVecLength(axis_b);
                    if (inv != 0.0f) {
                        inv = 1.0f / inv;
                        FastVecScale(sample, axis_b, rem * inv);
                        FastVecAdd(&g_sheepinator_spark_positions[kk], &g_sheepinator_spark_positions[kk], sample);
                        vec_scale_to_length(sample, axis_b, inv);
                        lerp_vector(&g_sheepinator_spark_directions[kk], &g_sheepinator_spark_directions[kk], sample, 0.1f);
                        vec_scale_to_length(&g_sheepinator_spark_directions[kk], &g_sheepinator_spark_directions[kk], 1.0f);
                    }
                }
            }
        }
    }
    }
}

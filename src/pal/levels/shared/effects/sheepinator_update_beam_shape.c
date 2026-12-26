#include "names.h"
/* func_PAL_L00_0040AB80, the PAL copy of func_L00_00406150: the same C, where the spark timers get
 * the 50 Hz scale, the spawn step and its reach are scaled by 1.2f, the spawn lifetime drops from 30
 * to 25 and the per-frame 1/60 becomes 1/50. Twin of func_PAL_L00_003CA9E0. Spill slots follow gcse's
 * expression-table order, which depends on the insn count at gcse and on i's pseudo number: the
 * locals' initialisers and the function-scope declarations of color, count, a and b are part of
 * that. The spawn copies use qcopy_nc: the call that follows reads the copied vector itself. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SheepinatorUpdateBeamShapeVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ void *owner;
    /* 0x14 */ u8 pad_14[0x34];
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
} SheepinatorUpdateBeamShapeVars;

typedef int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; } Vec;
typedef struct {
    unsigned char b0, b1, b2, b3;
} Particle;
typedef struct { char pad[0x18]; char *hit; int count; Vec point; Vec normal; char rest[0x30]; } Collision;
typedef struct { int c[5]; } Colors;

extern Colors g_sheepinator_beam_colors NOT_SDA;

extern Collision g_collision_result;
extern float g_default_vector;
extern unsigned char *g_lightning_particle_bytes[];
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
extern Vec g_sheepinator_spark_positions[3];
extern Vec g_sheepinator_spark_directions[3];
extern int g_sheepinator_spark_timers[3];
extern float g_sheepinator_spark_alphas[3];
extern float g_sheepinator_spark_ages[3];
extern float g_sheepinator_spark_sizes[3];
extern int g_sheepinator_spark_active[3];
extern int g_sheepinator_spark_cooldown;

extern Vec g_sheepinator_beam_points[];
extern Vec g_sheepinator_ribbon_inner_points[];
extern Vec g_sheepinator_ribbon_outer_points[];
extern Vec g_sheepinator_ribbon_surface_a[][20];

extern void sheepinator_reset_beam(char *);
extern void scrolling_ring_mesh_draw_pal();
extern void ref_L00_00406150_00(void *, void *);
extern Particle *part_spawn_ground_effect(void *, int, float, float, int, int, int, void *, float, int);
extern Particle *part_spawn_owned_particle(float, float, void *, int, int, int, int, void *, int);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern int math_random_int_below(int);
extern float IntToFloat(int);
extern float FastVecLength(void *);
extern void math_apply_axis_rotation_to_quat(void *, void *, void *, float);
extern void FastVecCross(void *, void *, void *);
extern void lerp_vector(void *, void *, void *, float);
extern float math_wrap_angle_to_pi(float);
extern float math_random_signed_float_range(float, float);
extern int FloatToInt(float);
extern void transform_vector(void *, void *, void *);
extern float FastVecDot(void *, void *);
extern int fast_dec_word_timer(void *);
extern void vec_transform_or_copy(void *, void *);
extern void vec_build_spherical_offset(void *, float, float, float);
extern char *moby_get_private_value_0(char *);
extern float math_random_float_range(float, float);
extern float FastSin(float);
extern float FastCos(float);
extern int CollLine(void *, void *, int, void *, void *);

/* Moves and bends the Sheepinator beam toward its target, adds sparks along it, and moves three travelling sparks. (PAL: 50 Hz timings) */
void sheepinator_update_beam_shape_pal(Moby *moby)
{
    float bend_direction[4], segment_delta[4], twist_offset[4], beam_end[4], scratch_a[4];
    char *disabled[128];
    float axis_a[4], axis_b[4];
    SheepinatorUpdateBeamShapeVars *state;
    char *target_info = 0;
    float dist, t = 0.0f, blend, radius, angle, projection, len = 0.0f, scale;
    int n, tries, j = 0, k = 0, kk = 0, q = 0, sign = 0, seg = 0;
    Particle *particle = 0;
    int color, count;
    float a, b;

    twist_offset[3] = 1.0f;
    state = moby->pvars;
    *(int *)twist_offset = 0;
    sheepinator_reset_beam(moby);
    g_sheepinator_spin_angle = math_wrap_angle_to_pi(g_sheepinator_spin_angle + g_sheepinator_beam_twist_rate);
    FastVecScale(bend_direction, moby->rot_rows[1], -g_sheepinator_segment_length);
    if (state->owner != 0 && (target_info = moby_get_private_value_0(state->owner)) != 0) {
        FastVecScale(scratch_a, ((char *)state->owner) + 0xE0, *(float *)(target_info + 0x10));
        FastVecAdd(beam_end, ((char *)state->owner) + 0x10, scratch_a);
    } else {
        float x = state->unk_48, y = state->unk_4C;
        vec_build_spherical_offset(beam_end, g_sheepinator_beam_range, x, y);
        FastVecAdd(beam_end, beam_end, state);
    }
    n = 0;
    dist = g_sheepinator_beam_range;
    tries = 0;
    if (state->owner == 0) {
        qcopy(scratch_a, state);
        while (CollLine(scratch_a, beam_end, 0x14, g_hero.moby, 0)) {
            Collision *col;
            char *hit;
            if (++tries >= 7) break;
            col = &g_collision_result;
            if (g_collision_result.hit != 0 && (*(short *)(g_collision_result.hit + 0xAA) == 0xE7D || *(short *)(g_collision_result.hit + 0xAA) == 0xEB0)) {
                disabled[n++] = g_collision_result.hit;
                *(int *)(g_collision_result.hit + 0x98) = 0;
                if (n < 128) {
                    qcopy(scratch_a, &g_collision_result.point);
                    continue;
                }
            }
            {
                float axis_c[4];
                FastVecSub(axis_a, state, &g_collision_result.point);
                projection = FastVecDot(g_hero.moby->rot_rows[2], axis_a);
                FastVecScale(axis_b, g_hero.moby->rot_rows[2], projection);
                FastVecSub(axis_c, axis_a, axis_b);
                dist = FastVecLength(axis_c);
            }
            break;
        }
        for (q = 0; q < n; q++) {
            *(int *)(disabled[q] + 0x98) = *(int *)(*(char **)(disabled[q] + 0x24) + 0x10);
        }
    } else {
        FastVecSub(scratch_a, state, ((char *)state->owner) + 0x10);
        projection = FastVecDot(g_hero.moby->rot_rows[2], scratch_a);
        FastVecScale(axis_a, g_hero.moby->rot_rows[2], projection);
        FastVecSub(axis_b, scratch_a, axis_a);
        dist = FastVecLength(axis_b);
    }
    g_sheepinator_segment_length = dist * g_sheepinator_beam_step_scale;
    qcopy(&g_sheepinator_beam_points[0], state);
    qcopy(&g_sheepinator_ribbon_inner_points[0], state);
    qcopy(&g_sheepinator_ribbon_outer_points[0], state);
    {
    int i;
    for (i = 1; i < 12; i++) {
        vec_transform_or_copy(&g_sheepinator_beam_points[i], &g_sheepinator_beam_points[i]);
        FastVecSub(segment_delta, &g_sheepinator_beam_points[i], &g_sheepinator_beam_points[i - 1]);
        t = IntToFloat(i) * g_sheepinator_beam_step_scale;
        blend = t * -0.49999997f + 0.9f;
        if (g_sheepinator_beam_min_segments < i && state->owner != 0) {
            FastVecSub(scratch_a, ((char *)state->owner) + 0x10, &g_sheepinator_beam_points[i]);
            vec_scale_to_length(scratch_a, scratch_a, g_sheepinator_segment_length);
            lerp_vector(bend_direction, bend_direction, scratch_a, 0.2f);
        }
        lerp_vector(scratch_a, segment_delta, bend_direction, blend);
        len = FastVecLength(scratch_a);
        if (len == 0.0f) {
            qcopy(&g_sheepinator_beam_points[i], &g_sheepinator_beam_points[i - 1]);
        } else {
            FastVecScale(scratch_a, scratch_a, g_sheepinator_segment_length / len);
            FastVecAdd(&g_sheepinator_beam_points[i], &g_sheepinator_beam_points[i - 1], scratch_a);
        }
        FastVecSub(axis_a, &g_sheepinator_beam_points[i], &g_sheepinator_beam_points[i - 1]);
        FastVecCross(axis_b, axis_a, g_hero.gravity_dir);
        vec_scale_to_length(axis_b, axis_b, g_sheepinator_beam_side_start + (g_sheepinator_beam_side_end - g_sheepinator_beam_side_start) * t);
        {
        float axis_c[4];
        float m[4][4];
        for (j = 0; j < 20; j++) {
            math_apply_axis_rotation_to_quat(axis_c, axis_b, axis_a, (float)j * g_sheepinator_beam_sample_angle);
            FastVecAdd(&g_sheepinator_ribbon_surface_a[i][j], axis_c, &g_sheepinator_beam_points[i]);
        }
        qcopy(m[3], &g_sheepinator_beam_points[i]);
        vec_scale_to_length(m[0], axis_a, 1.0f);
        vec_scale_to_length(m[1], axis_b, 1.0f);
        FastVecCross(m[2], m[1], m[0]);
        radius = g_sheepinator_beam_radius_start + (g_sheepinator_beam_radius_end - g_sheepinator_beam_radius_start) * t;
        angle = math_wrap_angle_to_pi(g_sheepinator_spin_angle + g_sheepinator_beam_twist_step * IntToFloat(i));
        twist_offset[1] = radius * FastSin(angle);
        twist_offset[2] = radius * FastCos(angle);
        transform_vector(&g_sheepinator_ribbon_inner_points[i], twist_offset, m);
        twist_offset[2] = -twist_offset[2];
        transform_vector(&g_sheepinator_ribbon_outer_points[i], twist_offset, m);
        }
    }
    }
    ref_L00_00406150_00(scrolling_ring_mesh_draw_pal, moby);
    scale = math_random_float_range(0.1f, 1.7f);
    sign = math_random_int_below(2);
    if (sign == 0) sign = sign - 1;
    if (math_random_int_below(2) == 0) {
        qcopy_nc(scratch_a, &g_sheepinator_ribbon_inner_points[11]);
        particle = part_spawn_ground_effect(scratch_a, 0x19, scale * 0.1f, scale, 0x7F103FFF, 0, sign, &g_default_vector, 0.003f, 1);
        if (particle) particle->b2 = g_lightning_particle_bytes[0][7];
        sign = -sign;
        particle = part_spawn_ground_effect(scratch_a, 0x19, scale * 0.07f, scale * 0.7f, 0x80808080, 1, sign, &g_default_vector, 0.003f, 1);
        if (particle) particle->b2 = g_lightning_particle_bytes[0][7];
    }
    if (math_random_int_below(2) == 0) {
        qcopy_nc(scratch_a, &g_sheepinator_ribbon_outer_points[11]);
        particle = part_spawn_ground_effect(scratch_a, 0x19, scale * 0.1f, scale, 0x80FF4F10, 0, sign, &g_default_vector, 0.003f, 1);
        if (particle) particle->b2 = g_lightning_particle_bytes[0][7];
        sign = -sign;
        particle = part_spawn_ground_effect(scratch_a, 0x19, scale * 0.07f, scale * 0.7f, 0x80808080, 1, sign, &g_default_vector, 0.003f, 1);
        if (particle) particle->b2 = g_lightning_particle_bytes[0][7];
    }
    FastVecSub(axis_a, &g_sheepinator_beam_points[1], &g_sheepinator_beam_points[0]);
    vec_scale_to_length(axis_a, axis_a, g_sheepinator_beam_segment_length * 1.2f);
    if (math_random_int_below(2) == 0) {
        vec_scale_to_length(axis_b, moby->rot_rows[1], g_sheepinator_beam_offset_length);
        FastVecAdd(scratch_a, &g_sheepinator_beam_points[0], axis_b);
        {
            Colors colors = g_sheepinator_beam_colors;
            float up[4], side[4];
        color = colors.c[math_random_int_below(5)];
        a = math_random_signed_float_range(0.0f, g_sheepinator_beam_jitter);
        b = math_random_signed_float_range(0.0f, g_sheepinator_beam_jitter);
        math_apply_axis_rotation_to_quat(up, axis_a, g_hero.gravity_dir, b);
        FastVecCross(side, axis_a, g_hero.gravity_dir);
        math_apply_axis_rotation_to_quat(up, up, side, a);
        count = FloatToInt(dist * 1.2f / (g_sheepinator_beam_segment_length * 1.2f));
        if (state->owner != 0) count *= 3;
        particle = part_spawn_owned_particle(scale * 0.1f, scale, scratch_a, count, color, 0, sign, up, (int)state->owner);
        if (particle) particle->b2 = g_lightning_particle_bytes[0][6];
        particle = part_spawn_owned_particle(scale * 0.07f, scale * 0.7f, scratch_a, count, 0x7F7F7F7F, 1, -sign, up, (int)state->owner);
        if (particle) particle->b2 = g_lightning_particle_bytes[0][6];
        }
    }
    if (fast_dec_word_timer(&g_sheepinator_spark_cooldown)) {
        g_sheepinator_spark_cooldown = ((s32)(g_sheepinator_beam_particle_init) * 5 + 2) / 6;
        for (k = 0; k < 3; k++) {
            if (g_sheepinator_spark_active[k] == 0) {
                g_sheepinator_spark_active[k] = 1;
                g_sheepinator_spark_timers[k] = ((s32)(g_sheepinator_beam_particle_life) * 5 + 2) / 6;
                g_sheepinator_spark_ages[k] = 0;
                g_sheepinator_spark_sizes[k] = g_sheepinator_beam_size_start;
                g_sheepinator_spark_alphas[k] = IntToFloat(g_sheepinator_beam_byte_param);
                qcopy(&g_sheepinator_spark_positions[k], state);
                FastVecSub(axis_b, &g_sheepinator_beam_points[1], &g_sheepinator_beam_points[0]);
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
                float step, u, rem, inv;
                float axis_c[4];
                if (g_sheepinator_spark_timers[kk] < g_sheepinator_beam_fade_threshold) g_sheepinator_spark_alphas[kk] -= g_sheepinator_beam_fade_step;
                step = g_sheepinator_beam_particle_speed * 0.020000001f;
                g_sheepinator_spark_ages[kk] += step;
                u = g_sheepinator_spark_ages[kk] / g_sheepinator_beam_range;
                if (u > 1.0f) u = 1.0f;
                g_sheepinator_spark_sizes[kk] = g_sheepinator_beam_size_start + (g_sheepinator_beam_size_end - g_sheepinator_beam_size_start) * u;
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
                        FastVecScale(axis_c, axis_b, rem * inv);
                        FastVecAdd(&g_sheepinator_spark_positions[kk], &g_sheepinator_spark_positions[kk], axis_c);
                        vec_scale_to_length(axis_c, axis_b, inv);
                        lerp_vector(&g_sheepinator_spark_directions[kk], &g_sheepinator_spark_directions[kk], axis_c, 0.1f);
                        vec_scale_to_length(&g_sheepinator_spark_directions[kk], &g_sheepinator_spark_directions[kk], 1.0f);
                    }
                }
            }
        }
    }
    }
}

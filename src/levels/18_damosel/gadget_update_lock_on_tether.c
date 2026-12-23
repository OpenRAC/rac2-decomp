#include "include_asm.h"
#include "common.h"

typedef int V4 __attribute__((mode(TI)));
typedef union { V4 q; float f[4]; } Vec;

/* The lock-on tether: a chain of twenty points that hangs from the player's hand to up to two
   locked targets, its glow spots and sparks. Only the fields this function touches are named. */
typedef struct Tgt {
    char pad0[0x10];
    float pos[4];                       /* 0x10 */
    unsigned char kind;                 /* 0x20 */
    char pad1[3];
    struct TgtClass *cls;               /* 0x24 */
    char pad2[0x98 - 0x28];
    int f98;                            /* 0x98 */
} Tgt;

typedef struct TgtClass {
    char pad0[0x10];
    int f10;                            /* 0x10 */
    char pad1[0x46 - 0x14];
    short id;                           /* 0x46 */
} TgtClass;

typedef struct Rope {
    float a[4];                         /* 0x00 */
    float b[4];                         /* 0x10 */
    Tgt *lockA;                         /* 0x20 */
    char pad1[0x38 - 0x24];
    Tgt *lockB;                         /* 0x38 */
    short pad2;
    short count;                        /* 0x3E */
    union {
        struct {
            unsigned short h40, h42, h44, h46;
        } s;
        unsigned long q;                /* 0x40 */
    } u;
} Rope;

typedef struct Moby {
    char pad0[0x68];
    Rope *rope;                         /* 0x68 */
    char pad1[0xAA - 0x6C];
    unsigned short tag;                 /* 0xAA */
} Moby;

typedef struct Hit {
    float dir[4];                       /* 0x00 */
    char pad0[0x18 - 0x10];
    unsigned char kind;                 /* 0x18 */
    unsigned char flag;                 /* 0x19 */
    unsigned short tag;                 /* 0x1A */
    char pad1[0x30 - 0x1C];
} Hit;

typedef struct Cam {
    char pad0[0x80];
    float x, y;
    char pad1[0x98 - 0x88];
    float f98;
    char pad2[0x2290 - 0x9C];
    char *ent;
} Cam;

typedef struct Level { char pad0[0x12]; unsigned char cur; } Level;
typedef struct Slot { char pad0[4]; unsigned char on; char pad1[0x70 - 5]; float f70; char pad2[0xE0 - 0x74]; } Slot;

extern Level g_item_slot_to_record;
extern Slot g_weapon_l18_table[];
extern Cam g_hero_state;
extern char g_tether_axis_vectors[];
extern int g_hero_l18_busy_flag;
extern float g_explosion_effect_desc[] MACRO_ADDR;
extern int g_tether_l18_spark_timer;
extern short g_tether_l18_segment_timers[] MACRO_ADDR;
extern short g_tether_l18_segment_fades[] MACRO_ADDR;
extern short g_tether_l18_segment_timer_resets[] MACRO_ADDR;
extern short g_tether_l18_segment_x_offsets[] MACRO_ADDR;
extern float g_hero_l18_state_extra[];
extern char g_camera_l18_position[];
/* The collision query's result: what the segment hit, and where. */
typedef struct HitResult {
    Tgt *hit;                           /* 0x0 */
    int pad;
    float pos[4];                       /* 0x8 */
} HitResult;
extern HitResult g_tether_l18_hit_result;
extern Tgt *g_active_target_mobys[];
extern float g_tether_l18_ray_starts[][4], g_tether_l18_ray_deltas[][4];
extern Vec g_tether_l18_points[2][20];
extern V4 g_tether_l18_anchor_vec;
extern float g_tether_l18_old_heights[];
extern Vec g_tether_l18_spark_offsets[];
extern float g_tether_l18_heights[];
typedef struct { V4 v[5]; } Node5;
typedef struct { V4 hdr; V4 p[4]; } Hdr5;
extern Hdr5 g_tether_lightning_points[];
extern Node5 g_tether_lightning_nodes[];

extern float g_tether_l18_reach_dist __attribute__((sda));
extern float g_tether_l18_side_angle_limit __attribute__((sda));
extern float g_tether_l18_angle_limit __attribute__((sda));
extern float g_tether_l18_wave_spacing_a __attribute__((sda));
extern float g_tether_l18_amp_start __attribute__((sda));
extern float g_tether_l18_amp_end __attribute__((sda));
extern float g_tether_l18_wave_phase_a __attribute__((sda));
extern float g_tether_l18_wave_speed_a __attribute__((sda));
extern float g_tether_l18_wave_phase_b __attribute__((sda));
extern float g_tether_l18_wave_speed_b __attribute__((sda));
extern float g_tether_l18_wave_spacing_b __attribute__((sda));
extern float g_tether_l18_amp_scale __attribute__((sda));
extern float g_tether_l18_radial_scale __attribute__((sda));
extern float g_tether_l18_wave_phase_c __attribute__((sda));
extern float g_tether_l18_wave_speed_c __attribute__((sda));
extern float g_tether_l18_wave_spacing_c __attribute__((sda));
extern float g_tether_l18_jitter_min __attribute__((sda));
extern float g_tether_l18_jitter_max __attribute__((sda));
extern float g_tether_l18_dir_scale __attribute__((sda));
extern float g_tether_l18_angle_score_weight __attribute__((sda));
extern int g_tether_l18_color __attribute__((sda));

extern int CollLine(void *, void *, int, void *, void *);
extern int coll_process_hit(void *, int, char *, void *, float);
extern int math_fast_float_d(void *);
extern int FastDecTimer(void *);
extern void vec_clear_128(void *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void lerp_vector(void *, void *, void *, float);
extern void FastVecScale(void *, void *, float);
extern float FastVecDot(void *, void *);
extern void FastVecCross(void *, void *, void *);
extern float FastVecLength(void *);
extern float vec_length_xy(void *);
extern float fast_vec_dist(void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern float math_fast_sin_or_cos_a(float);
extern float math_fast_sin_or_cos_b(float);
extern float math_fast_angle_helper(float);
extern float mat_fast_helper_a(float, float);
extern float FastAddRotations(float, float);
extern float fast_subtract_rotations(float, float);
extern float FastDiffRots(float, float);
extern float IntToFloat(int);
extern int FloatToInt(float);
extern int math_random_int_below(int);
extern int math_random_int_range(int, int);
extern float math_random_float_range(float, float);
extern float math_random_signed_float_range(float, float);
extern void make_hit_descriptor(void *, void *, int, void *, float);
extern void QueueMobyImpact(void *, void *);
extern float *moby_get_private_value_0(void *);
extern float math_wrap_angle_to_pi(float);
extern void math_apply_axis_rotation_to_quat(void *, void *, void *, float);
extern char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, int, float);
extern void vec_transform_or_copy(void *, void *);

/* Updates the lock-on tether each frame: picks up to two targets in front of the player, swings a chain of points between the player and them, and spawns the glow and spark effects. */
void gadget_l18_update_lock_on_tether(Moby *self)
{
    int dual_lock = g_weapon_l18_table[g_item_slot_to_record.cur].on != 0;
    float segment_length = g_tether_l18_reach_dist * 0.05f;
    Rope *tether = self->rope;
    float aim_point_a[4] __attribute__((aligned(16)));
    float temp_vec_a[4] __attribute__((aligned(16)));
    float temp_vec_b[4] __attribute__((aligned(16)));
    Hit hit1 __attribute__((aligned(16)));
    float rope_dir[4] __attribute__((aligned(16)));
    float seg_delta[4] __attribute__((aligned(16)));
    float seg_step[4] __attribute__((aligned(16)));
    float seg_carry[4] __attribute__((aligned(16)));
    float spark_offset[4] __attribute__((aligned(16)));
    Tgt *held_targets[128];
    float scratch_vec[4] __attribute__((aligned(16)));
    union {
        float q[16];
        struct { Hit r; } b;
        struct { float pad[4]; Hit r; } a;
    } hit_buf __attribute__((aligned(16)));
    float jitter[5][4] __attribute__((aligned(16)));
    Tgt *best_target = 0, *second_target = 0;
    int ray_hit, held_count;
    float best_score = 0.0f, second_score = 0.0f;
    float first_length;
    float second_axis_angle, first_axis_angle;
    int held_index;
    Tgt *candidate;
    int candidate_index;
    float distance, heading_diff, side_angle, side_dot, planar_length, score, axis_projection, angle_score, distance_score;
    float dist_to_lock_a;
    float *target_a_data, *target_b_data;
    Tgt *target_a, *target_b;
    float distance_to_aim, blend;
    float amplitude, height, wave_angle, previous_height, points_left;
    int mirror_index;
    Tgt *hit_moby;
    float *hit_data;
    float *projected, first_projection, *first_data;
    int first_timer_value;
    float second_projection, *second_data;
    int second_timer_value;
    float bolt_step_length, bolt_factor, bend_sign;
    int j1, j2;
    float *jitter_offset;
    int spin;
    float glow_size, points_left_far;
    Vec *previous_point;
    float hero_axis_projection, camera_planar_length;
    /* Declared here, not in its block: k's pseudo number sets the bucket of k + 1 in the
       gcse hash, which orders the spill slots at 0x394 and 0x398. */
    short fade;
    int k;

    g_tether_l18_wave_phase_a = FastAddRotations(g_tether_l18_wave_phase_a, g_tether_l18_wave_speed_a);
    g_tether_l18_wave_phase_b = fast_subtract_rotations(g_tether_l18_wave_phase_b, g_tether_l18_wave_speed_b);
    g_tether_l18_wave_phase_c = FastAddRotations(g_tether_l18_wave_phase_c, g_tether_l18_wave_speed_c);

    if (tether->lockA == 0 || (dual_lock && tether->lockB == 0)) {
        if (tether->lockB != 0) {
            tether->lockA = tether->lockB;
            tether->u.s.h40 = tether->u.s.h42;
            tether->lockB = 0;
            tether->u.s.h42 = 0;
        } else {
            candidate_index = 0;
            for (candidate = g_active_target_mobys[0]; candidate != 0; candidate = g_active_target_mobys[++candidate_index]) {
                if (candidate != tether->lockA && candidate != tether->lockB) {
                    if (candidate != 0 && candidate->cls != 0 && candidate->cls->id == 5) {
                        if (candidate->kind != 0xFE) {
                        if (candidate->kind != 0xFD) {
                            if (moby_get_private_value_0(candidate) != 0) {
                                FastVecSub(aim_point_a, candidate->pos, tether);
                                if (g_hero_l18_busy_flag != 0) {
                                    axis_projection = FastVecDot(aim_point_a, g_hero_state.ent + 0xE0);
                                    FastVecScale(temp_vec_a, g_hero_state.ent + 0xE0, axis_projection);
                                    FastVecSub(temp_vec_b, aim_point_a, temp_vec_a);
                                    distance = FastVecLength(temp_vec_b);
                                } else {
                                    distance = vec_length_xy(aim_point_a);
                                }
                                if (!(g_tether_l18_reach_dist < distance)) {
                                    heading_diff = FastDiffRots(g_hero_l18_state_extra[0x158 / 4], mat_fast_helper_a(candidate->pos[0] - g_hero_l18_state_extra[0x140 / 4], candidate->pos[1] - g_hero_l18_state_extra[0x144 / 4]));
                                    if (!(g_tether_l18_angle_limit < heading_diff)) {
                                        /* Dead on every path, but retail keeps it: the zero is reused by the
                                           `planar_length` test below ($f21, c.eq.s). */
                                        side_angle = 0.0f;
                                        if (g_hero_l18_busy_flag != 0) {
                                            FastVecSub(temp_vec_a, candidate->pos, &g_hero_state.x);
                                            hero_axis_projection = FastVecDot(temp_vec_a, g_hero_state.ent + 0xE0);
                                            FastVecScale(temp_vec_b, g_hero_state.ent + 0xE0, hero_axis_projection);
                                            FastVecSub(temp_vec_a, temp_vec_a, temp_vec_b);
                                            side_dot = FastVecDot(temp_vec_a, g_hero_state.ent + 0xC0);
                                            planar_length = FastVecLength(temp_vec_a);
                                            if (planar_length == 0.0f)
                                                continue;
                                            side_angle = 1.5707964f - math_fast_angle_helper(side_dot / planar_length);
                                        } else {
                                            side_angle = FastDiffRots(mat_fast_helper_a(candidate->pos[0] - g_hero_state.x, candidate->pos[1] - g_hero_state.y), g_hero_state.f98);
                                        }
                                            if (!(g_tether_l18_side_angle_limit < side_angle)) {
                                                angle_score = (g_tether_l18_angle_limit - heading_diff) / g_tether_l18_angle_limit;
                                                distance_score = (g_tether_l18_reach_dist - distance) / g_tether_l18_reach_dist;
                                                score = angle_score * g_tether_l18_angle_score_weight + distance_score;
                                                if (best_score < score) {
                                                    second_score = best_score;
                                                    best_score = score;
                                                    second_target = best_target;
                                                    best_target = candidate;
                                                } else if (second_score < score) {
                                                    second_target = candidate;
                                                    second_score = score;
                                                }
                                            }
                                    }
                                }
                            }
                        }
                        }
                    }
                }
            }
        }
    }

    if (best_target != 0) {
        if (tether->lockA != 0) {
            second_target = best_target;
        } else {
            tether->lockA = best_target;
            tether->u.s.h40 = 0;
            if (math_fast_float_d(&g_tether_l18_spark_timer) != 0)
                g_tether_l18_spark_timer = 0xA;
        }
    }
    if (second_target != 0 && dual_lock) {
        dist_to_lock_a = fast_vec_dist(tether, best_target->pos);
        if (dist_to_lock_a < g_tether_l18_reach_dist && dist_to_lock_a + fast_vec_dist(best_target->pos, second_target->pos) < g_tether_l18_reach_dist) {
            tether->u.s.h42 = 0;
            tether->lockB = second_target;
        }
    }
    first_length = 0.0f;
    if (tether->lockA != 0) {
        target_a_data = moby_get_private_value_0(tether->lockA);
        target_a = tether->lockA;
        qcopy(aim_point_a, target_a->pos);
        FastVecScale(temp_vec_a, (char *)target_a + 0xE0, target_a_data[4]);
        FastVecAdd(aim_point_a, aim_point_a, temp_vec_a);
        first_length = fast_vec_dist(tether, aim_point_a);
        segment_length = first_length * 0.05f;
    }
    if (tether->lockB != 0) {
        target_b_data = moby_get_private_value_0(tether->lockB);
        target_b = tether->lockB;
        qcopy(temp_vec_a, target_b->pos);
        FastVecScale(temp_vec_b, (char *)target_b + 0xE0, target_b_data[4]);
        FastVecAdd(temp_vec_a, temp_vec_a, temp_vec_b);
        segment_length = (fast_vec_dist(aim_point_a, temp_vec_a) + first_length) * 0.05f;
    }
    if (dual_lock)
        g_tether_l18_color = 0x207F20;
    else
        g_tether_l18_color = 0x7F2020;
    vec_clear_128(temp_vec_b);
    make_hit_descriptor(&hit1, self, 0x210000, temp_vec_b, (&g_weapon_l18_table[g_item_slot_to_record.cur])->f70);
    hit1.kind = 5;
    hit1.flag = 1;
    hit1.tag = self->tag;
    tether->count = 0x14;
    coll_process_hit(tether, 0x10, g_hero_state.ent, &hit1, 0.3f);
    FastVecSub(rope_dir, tether->b, tether);
    vec_scale_to_length(rope_dir, rope_dir, 1.0f);
    if (tether->lockA != 0 || tether->lockB != 0) {
        FastVecCross(seg_delta, rope_dir, (char *)&g_hero_state + 0x2C0);
        math_apply_axis_rotation_to_quat(rope_dir, rope_dir, seg_delta, 0.17453295f);
    }
    ray_hit = 0;
    FastVecScale(seg_carry, rope_dir, segment_length);
    held_count = 0;
    /* These named pointers, and the short locals below, are live but also steer: each adds
       insns that exist at gcse and die later (asm operands keep the copy; the sign extension
       dies at combine). gcse's hash needs 677 buckets, max_cuid >= 1352, for retail's spill
       slots. See F4 in docs/contributing/matching-blockers.md. */
    {
        float *anchor = tether->a;
        qcopy(&g_tether_l18_points[0][0], anchor);
    }
    {
        float *anchor = tether->a;
        qcopy(&g_tether_l18_points[1][0], anchor);
    }
    {
    int i;
    /* Build both strands point by point: a waving chain that bends toward the locked target or
       targets and stops at the first solid ray hit. */
    for (i = 1; i < 20; i++) {
        amplitude = g_tether_l18_amp_start + (g_tether_l18_amp_end - g_tether_l18_amp_start) * (IntToFloat(i) * 0.05f);
        height = amplitude * math_fast_sin_or_cos_b(math_wrap_angle_to_pi(g_tether_l18_wave_phase_a + (float)i * g_tether_l18_wave_spacing_a));
        height += math_random_signed_float_range(g_tether_l18_jitter_min, g_tether_l18_jitter_max);
        previous_height = g_tether_l18_old_heights[i];
        g_tether_l18_old_heights[i] = height;
        g_tether_l18_points[0][i].f[2] = g_tether_l18_points[0][i].f[2] - previous_height;
        vec_transform_or_copy(&g_tether_l18_points[0][i], &g_tether_l18_points[0][i]);
        FastVecSub(seg_delta, &g_tether_l18_points[0][i], g_tether_l18_ray_deltas[i]);
        lerp_vector(seg_step, seg_delta, seg_carry, 0.85f);
        {
            float step_length = FastVecLength(seg_step);
            if (step_length == 0.0f) {
                previous_point = &g_tether_l18_points[0][i - 1];
                qcopy(&g_tether_l18_points[0][i], previous_point);
            } else {
                FastVecScale(seg_step, seg_step, segment_length / step_length);
                FastVecAdd(&g_tether_l18_points[0][i], g_tether_l18_ray_deltas[i], seg_step);
                qcopy(seg_carry, seg_step);
            }
        }
        g_tether_l18_points[0][i].f[2] = g_tether_l18_points[0][i].f[2] + height;
        FastVecSub(seg_delta, &g_tether_l18_points[0][i], g_tether_l18_ray_deltas[i]);
        if (tether->lockA != 0) {
            if (!dual_lock || tether->lockB == 0) {
                FastVecSub(scratch_vec, aim_point_a, &g_tether_l18_points[0][i]);
                distance_to_aim = FastVecLength(scratch_vec);
                if (distance_to_aim != 0.0f) {
                    if (i == 0x13) {
                        blend = 0.5f;
                        segment_length = distance_to_aim;
                    } else if (i >= 0x10) {
                        blend = 0.5f;
                        points_left = IntToFloat(0x13 - i);
                        segment_length = distance_to_aim / points_left;
                    } else {
                        blend = 0.1f;
                    }
                    FastVecScale(scratch_vec, scratch_vec, segment_length / distance_to_aim);
                    lerp_vector(seg_carry, seg_carry, scratch_vec, blend);
                }
            } else {
                if (i >= 10)
                    FastVecSub(scratch_vec, temp_vec_a, &g_tether_l18_points[0][i]);
                else
                    FastVecSub(scratch_vec, aim_point_a, &g_tether_l18_points[0][i]);
                distance_to_aim = FastVecLength(scratch_vec);
                if (distance_to_aim != 0.0f) {
                    if (i == 9 || i == 0x13) {
                        blend = 0.7f;
                        segment_length = distance_to_aim;
                    } else if (i >= 5 && i < 10) {
                        blend = 0.7f;
                        points_left = IntToFloat(9 - i);
                        segment_length = distance_to_aim / points_left;
                    } else if (i >= 0xF) {
                        blend = 0.7f;
                        points_left_far = IntToFloat(0x13 - i);
                        segment_length = distance_to_aim / points_left_far;
                    } else {
                        blend = 0.2f;
                    }
                    FastVecScale(scratch_vec, scratch_vec, segment_length / distance_to_aim);
                    lerp_vector(seg_carry, seg_carry, scratch_vec, blend);
                }
            }
        }
        if (i < 10) {
            wave_angle = math_wrap_angle_to_pi(g_tether_l18_wave_phase_b + (float)i * g_tether_l18_wave_spacing_b);
            amplitude = g_tether_l18_amp_scale * math_fast_sin_or_cos_b(math_wrap_angle_to_pi(g_tether_l18_wave_phase_c + (float)i * g_tether_l18_wave_spacing_c));
            qcopy(&g_tether_l18_points[1][i], &g_tether_l18_points[0][i]);
            height = amplitude * math_fast_sin_or_cos_b(wave_angle) + math_random_signed_float_range(0.0f, 0.1f);
            g_tether_l18_heights[i] = height;
            g_tether_l18_points[1][i].f[2] = g_tether_l18_points[1][i].f[2] + height;
            {
                float bearing = FastAddRotations(mat_fast_helper_a(seg_delta[0], seg_delta[1]), 1.5707965f);
                {
                    float radial = g_tether_l18_radial_scale * math_fast_sin_or_cos_a(wave_angle);
                    spark_offset[0] = math_fast_sin_or_cos_a(bearing) * radial;
                    spark_offset[1] = math_fast_sin_or_cos_b(bearing) * radial;
                    spark_offset[2] = 0.0f;
                    qcopy_nc(&g_tether_l18_spark_offsets[i], spark_offset);
                }
            }
            FastVecAdd(&g_tether_l18_points[1][i], &g_tether_l18_points[1][i], spark_offset);
        } else {
            mirror_index = 0x15 - i;
            qcopy(&g_tether_l18_points[1][i], &g_tether_l18_points[0][i]);
            g_tether_l18_points[1][i].f[2] = g_tether_l18_points[1][i].f[2] + g_tether_l18_heights[mirror_index];
            FastVecAdd(&g_tether_l18_points[1][i], &g_tether_l18_points[1][i], &g_tether_l18_spark_offsets[mirror_index]);
            qcopy(spark_offset, &g_tether_l18_spark_offsets[i]);
        }
        if (i >= 2 && (i == 0x13 || !(i & 1))) {
            FastVecSub(temp_vec_b, &g_tether_l18_points[0][i], g_camera_l18_position);
            if (g_hero_l18_busy_flag != 0) {
                float camera_axis_projection = FastVecDot(temp_vec_b, g_hero_state.ent + 0xE0);
                {
                    char *up_axis = g_hero_state.ent + 0xE0;
                    FastVecScale(scratch_vec, up_axis, camera_axis_projection);
                    FastVecSub(temp_vec_b, temp_vec_b, scratch_vec);
                }
            } else {
                *(int *)&temp_vec_b[2] = 0;
            }
            camera_planar_length = FastVecLength(temp_vec_b);
            if (camera_planar_length == 0.0f)
                temp_vec_b[2] = 1.0f;
            else
                FastVecScale(temp_vec_b, temp_vec_b, 1.0f / camera_planar_length);
            temp_vec_b[3] = 5627.925f;
            qcopy(&hit1, temp_vec_b);
            ray_hit = CollLine(g_tether_l18_ray_starts[i], &g_tether_l18_points[0][i], 0x10, self, 0);
            if (ray_hit != 0) {
                hit_moby = g_tether_l18_hit_result.hit;
                if (hit_moby != 0) {
                    hit_data = moby_get_private_value_0(hit_moby);
                    if (hit_data == 0) {
                        QueueMobyImpact(hit_moby, &hit1);
                    } else if (hit_moby->cls == 0 || hit_moby->cls->id != 5) {
                        QueueMobyImpact(hit_moby, &hit1);
                    } else {
                        ray_hit = 0;
                        held_targets[held_count++] = hit_moby;
                        hit_moby->f98 = 0;
                    }
                }
                if (ray_hit != 0) {
                    qcopy(&g_tether_l18_points[0][i], g_tether_l18_hit_result.pos);
                    {
                        short last = i;
                        tether->count = last;
                    }
                    qcopy(tether->b, g_tether_l18_hit_result.pos);
                    if (g_tether_l18_hit_result.hit == 0) {
                        tether->lockA = 0;
                        tether->u.s.h40 = 0;
                    }
                    break;
                }
            }
        }
    }
    }
    for (held_index = 0; held_index < held_count; held_index++)
        held_targets[held_index]->f98 = held_targets[held_index]->cls->f10;
    if (ray_hit == 0)
        qcopy(tether->b, &g_tether_l18_anchor_vec);
    if (tether->lockA != 0 && (tether->u.q & 0x0000FFFF0000FFFFUL) == 0) {
        projected = hit_buf.q;
        FastVecSub(scratch_vec, tether->lockA->pos, g_camera_l18_position);
        if (g_hero_l18_busy_flag != 0) {
            first_projection = FastVecDot(scratch_vec, g_hero_state.ent + 0xE0);
            FastVecScale(projected, g_hero_state.ent + 0xE0, first_projection);
            FastVecSub(scratch_vec, scratch_vec, projected);
        } else {
            *(int *)&scratch_vec[2] = 0;
        }
        vec_scale_to_length(scratch_vec, scratch_vec, 1.0f);
        scratch_vec[3] = 5627.925f;
        make_hit_descriptor(&hit_buf.a.r, self, 0x210000, scratch_vec, (&g_weapon_l18_table[g_item_slot_to_record.cur])->f70);
        hit_buf.a.r.kind = 5;
        hit_buf.a.r.flag = 3;
        hit_buf.a.r.tag = self->tag;
        first_timer_value = 5;
        QueueMobyImpact(tether->lockA, &hit_buf.a.r);
        first_data = moby_get_private_value_0(tether->lockA);
        if (first_data != 0) {
            if (((short *)first_data)[2] == 1)
                first_timer_value = 1;
        }
        {
            short result = first_timer_value;
            tether->u.s.h44 = result;
        }
    }
    if (tether->lockB != 0 && (tether->u.q & 0xFFFF0000FFFF0000UL) == 0) {
        FastVecSub(scratch_vec, tether->lockB->pos, g_camera_l18_position);
        if (g_hero_l18_busy_flag != 0) {
            second_projection = FastVecDot(scratch_vec, g_hero_state.ent + 0xE0);
            FastVecScale(hit_buf.q, g_hero_state.ent + 0xE0, second_projection);
            FastVecSub(scratch_vec, scratch_vec, hit_buf.q);
        } else {
            *(int *)&scratch_vec[2] = 0;
        }
        vec_scale_to_length(scratch_vec, scratch_vec, 1.0f);
        scratch_vec[3] = 5627.925f;
        make_hit_descriptor(&hit_buf.b.r, self, 0x210000, scratch_vec, (&g_weapon_l18_table[g_item_slot_to_record.cur])->f70);
        hit_buf.b.r.kind = 5;
        hit_buf.b.r.flag = 3;
        hit_buf.b.r.tag = self->tag;
        second_timer_value = 5;
        QueueMobyImpact(tether->lockB, &hit_buf.b.r);
        second_data = moby_get_private_value_0(tether->lockB);
        if (second_data != 0) {
            if (((short *)second_data)[2] == 1)
                second_timer_value = 1;
        }
        {
            short result = second_timer_value;
            tether->u.s.h46 = result;
        }
    }
    /* Four short lightning bolts, two at the start of the tether and two at its end: each is
       rebuilt when its timer runs out and jittered in between. */
    for (k = 0; k < 4; k++) {
        if (k < 2) {
            {
                float *from = tether->a;
                qcopy(hit_buf.q, from);
            }
            bolt_step_length = 0.4f;
        } else {
            qcopy(hit_buf.q, tether->b);
            bolt_step_length = 0.5f;
        }
        if (FastDecTimer(&g_tether_l18_segment_timers[k]) != 0) {
            g_tether_l18_segment_timers[k] = g_tether_l18_segment_timer_resets[k];
            g_tether_l18_segment_fades[k] = 0;
            second_axis_angle = math_random_signed_float_range(0.52359885f, 1.0471977f);
            first_axis_angle = math_random_float_range(-1.0471977f, 0.17453295f);
            FastVecScale(scratch_vec, rope_dir, bolt_step_length);
            math_apply_axis_rotation_to_quat(scratch_vec, scratch_vec, g_tether_axis_vectors, first_axis_angle);
            math_apply_axis_rotation_to_quat(scratch_vec, scratch_vec, g_tether_axis_vectors + 0x10, second_axis_angle);
            qcopy(&g_tether_lightning_nodes[k].v[0], hit_buf.q);
            bend_sign = 1.0f;
            FastVecAdd(&g_tether_lightning_nodes[k].v[1], hit_buf.q, scratch_vec);
            for (j1 = 2; j1 < 5; j1++) {
                FastVecSub(hit_buf.q + 4, &g_tether_lightning_points[k].p[j1 - 1], g_camera_l18_position);
                bolt_factor = math_random_float_range(0.17453295f, 0.9599312f) * bend_sign;
                bend_sign = -bend_sign;
                math_apply_axis_rotation_to_quat(scratch_vec, scratch_vec, hit_buf.q + 4, bolt_factor);
                FastVecAdd(g_tether_lightning_nodes[k].v + j1, &g_tether_lightning_points[k].p[j1 - 1], scratch_vec);
            }
        } else {
            for (j2 = 1; j2 < 5; j2++) {
                jitter_offset = jitter[j2];
                FastVecSub(jitter_offset, g_tether_lightning_nodes[k].v + j2, &g_tether_lightning_points[k].p[j2 - 1]);
                jitter_offset[0] = jitter_offset[0] + math_random_signed_float_range(0.0f, 0.1f);
                jitter_offset[1] = jitter_offset[1] + math_random_signed_float_range(0.0f, 0.1f);
                jitter_offset[2] = jitter_offset[2] + math_random_signed_float_range(0.0f, 0.1f);
            }
            qcopy(&g_tether_lightning_nodes[k].v[0], hit_buf.q);
            for (j2 = 1; j2 < 5; j2++)
                FastVecAdd(g_tether_lightning_nodes[k].v + j2, &g_tether_lightning_points[k].p[j2 - 1], jitter[j2]);
            {
                int frames_from_peak = g_tether_l18_segment_x_offsets[k];
                int frames_left = g_tether_l18_segment_timers[k];
                if (frames_from_peak < frames_left)
                    frames_from_peak = frames_left - frames_from_peak;
                else
                    frames_from_peak = frames_from_peak - frames_left;
                bolt_factor = IntToFloat(frames_from_peak);
                bolt_factor = bolt_factor / IntToFloat(0xF);
            }
            {
                fade = FloatToInt((1.0f - bolt_factor) * 32.0f);
                g_tether_l18_segment_fades[k] = fade;
            }
        }
    }
    {
        second_axis_angle = math_random_signed_float_range(0.52359885f, 1.0471977f);
        first_axis_angle = math_random_float_range(-0.52359885f, 1.0471977f);
        FastVecScale(scratch_vec, rope_dir, g_tether_l18_dir_scale);
        math_apply_axis_rotation_to_quat(scratch_vec, scratch_vec, g_tether_axis_vectors, first_axis_angle);
        math_apply_axis_rotation_to_quat(scratch_vec, scratch_vec, g_tether_axis_vectors + 0x10, second_axis_angle);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        glow_size = math_random_float_range(0.2f, 0.6f);
        part_spawn_ground_effect(tether, 0xF, glow_size * 0.3f, glow_size, g_tether_l18_color | 0x7F000000, 0, spin, scratch_vec, 1, 0.0f);
        spin = -spin;
        part_spawn_ground_effect(tether, 0xF, glow_size * 0.15f, glow_size * 0.5f, 0x307F7F7F, 0, spin, scratch_vec, 1, 0.0f);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        glow_size = math_random_float_range(0.15f, 3.0f);
        part_spawn_ground_effect(tether->b, 0xC, glow_size * 0.1f, glow_size, g_tether_l18_color | 0x7F000000, 0, spin, g_explosion_effect_desc, 1, 0.0f);
    }
}

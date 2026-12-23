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
extern Slot g_item_l11_record_table[];
extern Cam g_hero_state;
extern char g_tether_axis_vectors[];
extern int g_hero_control_locked;
extern float g_identity_l11_matrix[] MACRO_ADDR;
extern int g_lock_l11_on_tether_timer;
extern short g_tether_label_y[] MACRO_ADDR;
extern short g_tether_label_fade[] MACRO_ADDR;
extern short g_tether_label_y_reset[] MACRO_ADDR;
extern short g_tether_label_x[] MACRO_ADDR;
extern float g_hero_l11_state_block[];
extern char g_hero_l11_position[];
/* The collision query's result: what the segment hit, and where. */
typedef struct HitResult {
    Tgt *hit;                           /* 0x0 */
    int pad;
    float pos[4];                       /* 0x8 */
} HitResult;
extern HitResult g_hit_l11_result;
extern Tgt *g_lock_on_candidates[];
extern float g_tether_l11_segment_starts[][4], g_tether_segment_steps[][4];
extern Vec g_tether_l11_points[2][20];
extern V4 g_tether_l11_anchor_vec;
extern float g_tether_height_history[];
extern Vec g_tether_l11_spark_offsets[];
extern float g_tether_l11_height_offsets[];
typedef struct { V4 v[5]; } Node5;
typedef struct { V4 hdr; V4 p[4]; } Hdr5;
extern Hdr5 g_tether_l11_rope_points[];
extern Node5 g_tether_l11_rope_nodes[];

extern float g_tether_l11_reach __attribute__((sda));
extern float g_tether_l11_side_limit __attribute__((sda));
extern float g_tether_l11_angle_limit __attribute__((sda));
extern float g_tether_l11_wave_a_step __attribute__((sda));
extern float g_tether_wave_a_amp_start __attribute__((sda));
extern float g_tether_wave_a_amp_end __attribute__((sda));
extern float g_tether_l11_wave_a_phase __attribute__((sda));
extern float g_tether_l11_wave_a_speed __attribute__((sda));
extern float g_tether_l11_wave_b_phase __attribute__((sda));
extern float g_tether_l11_wave_b_speed __attribute__((sda));
extern float g_tether_l11_wave_b_step __attribute__((sda));
extern float g_tether_l11_wave_c_amp __attribute__((sda));
extern float g_tether_l11_radial_scale __attribute__((sda));
extern float g_tether_l11_wave_c_phase __attribute__((sda));
extern float g_tether_l11_wave_c_speed __attribute__((sda));
extern float g_tether_l11_wave_c_step __attribute__((sda));
extern float g_tether_l11_noise_min __attribute__((sda));
extern float g_tether_l11_noise_max __attribute__((sda));
extern float g_tether_chain_scale __attribute__((sda));
extern float g_tether_l11_angle_weight __attribute__((sda));
extern int g_tether_l11_effect_color __attribute__((sda));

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

/* Updates the lock-on tether. It picks up to two targets, bends a chain of twenty points
   from the player's hand to them, and spawns sparks. */
void gadget_l11_update_lock_on_tether(Moby *self)
{
    int can_lock_two = g_item_l11_record_table[g_item_slot_to_record.cur].on != 0;
    float reach = g_tether_l11_reach * 0.05f;
    Rope *rope = self->rope;
    float lock_point_a[4] __attribute__((aligned(16)));
    float va[4] __attribute__((aligned(16)));
    float vb[4] __attribute__((aligned(16)));
    Hit hit1 __attribute__((aligned(16)));
    float chain_direction[4] __attribute__((aligned(16)));
    float segment_delta[4] __attribute__((aligned(16)));
    float segment_step[4] __attribute__((aligned(16)));
    float pull_vector[4] __attribute__((aligned(16)));
    float spark_offset[4] __attribute__((aligned(16)));
    Tgt *held_targets[128];
    float temp_vector[4] __attribute__((aligned(16)));
    union {
        float q[16];
        struct { Hit r; } b;
        struct { float pad[4]; Hit r; } a;
    } hb __attribute__((aligned(16)));
    float tmp[5][4] __attribute__((aligned(16)));
    Tgt *best = 0, *second = 0;
    int hit_found, held_count;
    float bestScore = 0.0f, secondScore = 0.0f;
    float first_distance;
    float angle0, angle1;
    int n;
    Tgt *candidate;
    int candidate_index;
    float flat_distance, bearing_diff, facing_diff, forward_dot, offset_length, score, up_dot, bearing_score, range_score;
    float best_distance;
    float *aim_info_a, *aim_info_b;
    Tgt *target_a, *target_b;
    float length, blend;
    float amp, height, angle, previous_wave_height, segments_left;
    int mirror_index;
    Tgt *hit_moby;
    float *hit_info;
    float *tv, up_dot_a, *hit_info_a;
    int an;
    float up_dot_b, *hit_info_b;
    int bn;
    float streak_length, kf, bend_sign;
    int j1, j2;
    float *q;
    int spin;
    float spark_size, tail_segments_left;
    Vec *prev;
    float hero_up_dot, side_length;
    /* Declared here, not in its block: k's pseudo number sets the bucket of k + 1 in the
       gcse hash, which orders the spill slots at 0x394 and 0x398. */
    short fade;
    int k;

    g_tether_l11_wave_a_phase = FastAddRotations(g_tether_l11_wave_a_phase, g_tether_l11_wave_a_speed);
    g_tether_l11_wave_b_phase = fast_subtract_rotations(g_tether_l11_wave_b_phase, g_tether_l11_wave_b_speed);
    g_tether_l11_wave_c_phase = FastAddRotations(g_tether_l11_wave_c_phase, g_tether_l11_wave_c_speed);

    /* Find new targets: score every candidate in front of the hero by bearing and range, keeping
       the best two. If only the second lock is left, it moves into the first slot. */
    if (rope->lockA == 0 || (can_lock_two && rope->lockB == 0)) {
        if (rope->lockB != 0) {
            rope->lockA = rope->lockB;
            rope->u.s.h40 = rope->u.s.h42;
            rope->lockB = 0;
            rope->u.s.h42 = 0;
        } else {
            candidate_index = 0;
            for (candidate = g_lock_on_candidates[0]; candidate != 0; candidate = g_lock_on_candidates[++candidate_index]) {
                if (candidate != rope->lockA && candidate != rope->lockB) {
                    if (candidate != 0 && candidate->cls != 0 && candidate->cls->id == 5) {
                        if (candidate->kind != 0xFE) {
                        if (candidate->kind != 0xFD) {
                            if (moby_get_private_value_0(candidate) != 0) {
                                FastVecSub(lock_point_a, candidate->pos, rope);
                                if (g_hero_control_locked != 0) {
                                    up_dot = FastVecDot(lock_point_a, g_hero_state.ent + 0xE0);
                                    FastVecScale(va, g_hero_state.ent + 0xE0, up_dot);
                                    FastVecSub(vb, lock_point_a, va);
                                    flat_distance = FastVecLength(vb);
                                } else {
                                    flat_distance = vec_length_xy(lock_point_a);
                                }
                                if (!(g_tether_l11_reach < flat_distance)) {
                                    bearing_diff = FastDiffRots(g_hero_l11_state_block[0x158 / 4], mat_fast_helper_a(candidate->pos[0] - g_hero_l11_state_block[0x140 / 4], candidate->pos[1] - g_hero_l11_state_block[0x144 / 4]));
                                    if (!(g_tether_l11_angle_limit < bearing_diff)) {
                                        /* Dead on every path, but retail keeps it: the zero is reused by the
                                           `offset_length` test below ($f21, c.eq.s). */
                                        facing_diff = 0.0f;
                                        if (g_hero_control_locked != 0) {
                                            FastVecSub(va, candidate->pos, &g_hero_state.x);
                                            hero_up_dot = FastVecDot(va, g_hero_state.ent + 0xE0);
                                            FastVecScale(vb, g_hero_state.ent + 0xE0, hero_up_dot);
                                            FastVecSub(va, va, vb);
                                            forward_dot = FastVecDot(va, g_hero_state.ent + 0xC0);
                                            offset_length = FastVecLength(va);
                                            if (offset_length == 0.0f)
                                                continue;
                                            facing_diff = 1.5707964f - math_fast_angle_helper(forward_dot / offset_length);
                                        } else {
                                            facing_diff = FastDiffRots(mat_fast_helper_a(candidate->pos[0] - g_hero_state.x, candidate->pos[1] - g_hero_state.y), g_hero_state.f98);
                                        }
                                            if (!(g_tether_l11_side_limit < facing_diff)) {
                                                bearing_score = (g_tether_l11_angle_limit - bearing_diff) / g_tether_l11_angle_limit;
                                                range_score = (g_tether_l11_reach - flat_distance) / g_tether_l11_reach;
                                                score = bearing_score * g_tether_l11_angle_weight + range_score;
                                                if (bestScore < score) {
                                                    secondScore = bestScore;
                                                    bestScore = score;
                                                    second = best;
                                                    best = candidate;
                                                } else if (secondScore < score) {
                                                    second = candidate;
                                                    secondScore = score;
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

    if (best != 0) {
        if (rope->lockA != 0) {
            second = best;
        } else {
            rope->lockA = best;
            rope->u.s.h40 = 0;
            if (math_fast_float_d(&g_lock_l11_on_tether_timer) != 0)
                g_lock_l11_on_tether_timer = 0xA;
        }
    }
    if (second != 0 && can_lock_two) {
        best_distance = fast_vec_dist(rope, best->pos);
        if (best_distance < g_tether_l11_reach && best_distance + fast_vec_dist(best->pos, second->pos) < g_tether_l11_reach) {
            rope->u.s.h42 = 0;
            rope->lockB = second;
        }
    }
    first_distance = 0.0f;
    if (rope->lockA != 0) {
        aim_info_a = moby_get_private_value_0(rope->lockA);
        target_a = rope->lockA;
        qcopy(lock_point_a, target_a->pos);
        FastVecScale(va, (char *)target_a + 0xE0, aim_info_a[4]);
        FastVecAdd(lock_point_a, lock_point_a, va);
        first_distance = fast_vec_dist(rope, lock_point_a);
        reach = first_distance * 0.05f;
    }
    if (rope->lockB != 0) {
        aim_info_b = moby_get_private_value_0(rope->lockB);
        target_b = rope->lockB;
        qcopy(va, target_b->pos);
        FastVecScale(vb, (char *)target_b + 0xE0, aim_info_b[4]);
        FastVecAdd(va, va, vb);
        reach = (fast_vec_dist(lock_point_a, va) + first_distance) * 0.05f;
    }
    if (can_lock_two)
        g_tether_l11_effect_color = 0x207F20;
    else
        g_tether_l11_effect_color = 0x7F2020;
    vec_clear_128(vb);
    make_hit_descriptor(&hit1, self, 0x210000, vb, (&g_item_l11_record_table[g_item_slot_to_record.cur])->f70);
    hit1.kind = 5;
    hit1.flag = 1;
    hit1.tag = self->tag;
    rope->count = 0x14;
    coll_process_hit(rope, 0x10, g_hero_state.ent, &hit1, 0.3f);
    FastVecSub(chain_direction, rope->b, rope);
    vec_scale_to_length(chain_direction, chain_direction, 1.0f);
    if (rope->lockA != 0 || rope->lockB != 0) {
        FastVecCross(segment_delta, chain_direction, (char *)&g_hero_state + 0x2C0);
        math_apply_axis_rotation_to_quat(chain_direction, chain_direction, segment_delta, 0.17453295f);
    }
    hit_found = 0;
    FastVecScale(pull_vector, chain_direction, reach);
    held_count = 0;
    /* These named pointers, and the short locals below, are live but also steer: each adds
       insns that exist at gcse and die later (asm operands keep the copy; the sign extension
       dies at combine). gcse's hash needs 677 buckets, max_cuid >= 1352, for retail's spill
       slots. See F4 in docs/contributing/matching-blockers.md. */
    {
        float *anchor = rope->a;
        qcopy(&g_tether_l11_points[0][0], anchor);
    }
    {
        float *anchor = rope->a;
        qcopy(&g_tether_l11_points[1][0], anchor);
    }
    {
    int i;
    /* Each point follows the previous one at a fixed spacing, is pulled toward the locked
       targets, and is offset by traveling waves. A collision on the way cuts the chain short. */
    for (i = 1; i < 20; i++) {
        amp = g_tether_wave_a_amp_start + (g_tether_wave_a_amp_end - g_tether_wave_a_amp_start) * (IntToFloat(i) * 0.05f);
        height = amp * math_fast_sin_or_cos_b(math_wrap_angle_to_pi(g_tether_l11_wave_a_phase + (float)i * g_tether_l11_wave_a_step));
        height += math_random_signed_float_range(g_tether_l11_noise_min, g_tether_l11_noise_max);
        previous_wave_height = g_tether_height_history[i];
        g_tether_height_history[i] = height;
        g_tether_l11_points[0][i].f[2] = g_tether_l11_points[0][i].f[2] - previous_wave_height;
        vec_transform_or_copy(&g_tether_l11_points[0][i], &g_tether_l11_points[0][i]);
        FastVecSub(segment_delta, &g_tether_l11_points[0][i], g_tether_segment_steps[i]);
        lerp_vector(segment_step, segment_delta, pull_vector, 0.85f);
        {
            float cm = FastVecLength(segment_step);
            if (cm == 0.0f) {
                prev = &g_tether_l11_points[0][i - 1];
                qcopy(&g_tether_l11_points[0][i], prev);
            } else {
                FastVecScale(segment_step, segment_step, reach / cm);
                FastVecAdd(&g_tether_l11_points[0][i], g_tether_segment_steps[i], segment_step);
                qcopy(pull_vector, segment_step);
            }
        }
        g_tether_l11_points[0][i].f[2] = g_tether_l11_points[0][i].f[2] + height;
        FastVecSub(segment_delta, &g_tether_l11_points[0][i], g_tether_segment_steps[i]);
        if (rope->lockA != 0) {
            if (!can_lock_two || rope->lockB == 0) {
                FastVecSub(temp_vector, lock_point_a, &g_tether_l11_points[0][i]);
                length = FastVecLength(temp_vector);
                if (length != 0.0f) {
                    if (i == 0x13) {
                        blend = 0.5f;
                        reach = length;
                    } else if (i >= 0x10) {
                        blend = 0.5f;
                        segments_left = IntToFloat(0x13 - i);
                        reach = length / segments_left;
                    } else {
                        blend = 0.1f;
                    }
                    FastVecScale(temp_vector, temp_vector, reach / length);
                    lerp_vector(pull_vector, pull_vector, temp_vector, blend);
                }
            } else {
                if (i >= 10)
                    FastVecSub(temp_vector, va, &g_tether_l11_points[0][i]);
                else
                    FastVecSub(temp_vector, lock_point_a, &g_tether_l11_points[0][i]);
                length = FastVecLength(temp_vector);
                if (length != 0.0f) {
                    if (i == 9 || i == 0x13) {
                        blend = 0.7f;
                        reach = length;
                    } else if (i >= 5 && i < 10) {
                        blend = 0.7f;
                        segments_left = IntToFloat(9 - i);
                        reach = length / segments_left;
                    } else if (i >= 0xF) {
                        blend = 0.7f;
                        tail_segments_left = IntToFloat(0x13 - i);
                        reach = length / tail_segments_left;
                    } else {
                        blend = 0.2f;
                    }
                    FastVecScale(temp_vector, temp_vector, reach / length);
                    lerp_vector(pull_vector, pull_vector, temp_vector, blend);
                }
            }
        }
        if (i < 10) {
            angle = math_wrap_angle_to_pi(g_tether_l11_wave_b_phase + (float)i * g_tether_l11_wave_b_step);
            amp = g_tether_l11_wave_c_amp * math_fast_sin_or_cos_b(math_wrap_angle_to_pi(g_tether_l11_wave_c_phase + (float)i * g_tether_l11_wave_c_step));
            qcopy(&g_tether_l11_points[1][i], &g_tether_l11_points[0][i]);
            height = amp * math_fast_sin_or_cos_b(angle) + math_random_signed_float_range(0.0f, 0.1f);
            g_tether_l11_height_offsets[i] = height;
            g_tether_l11_points[1][i].f[2] = g_tether_l11_points[1][i].f[2] + height;
            {
                float bearing = FastAddRotations(mat_fast_helper_a(segment_delta[0], segment_delta[1]), 1.5707965f);
                {
                    float radial = g_tether_l11_radial_scale * math_fast_sin_or_cos_a(angle);
                    spark_offset[0] = math_fast_sin_or_cos_a(bearing) * radial;
                    spark_offset[1] = math_fast_sin_or_cos_b(bearing) * radial;
                    spark_offset[2] = 0.0f;
                    qcopy_nc(&g_tether_l11_spark_offsets[i], spark_offset);
                }
            }
            FastVecAdd(&g_tether_l11_points[1][i], &g_tether_l11_points[1][i], spark_offset);
        } else {
            mirror_index = 0x15 - i;
            qcopy(&g_tether_l11_points[1][i], &g_tether_l11_points[0][i]);
            g_tether_l11_points[1][i].f[2] = g_tether_l11_points[1][i].f[2] + g_tether_l11_height_offsets[mirror_index];
            FastVecAdd(&g_tether_l11_points[1][i], &g_tether_l11_points[1][i], &g_tether_l11_spark_offsets[mirror_index]);
            qcopy(spark_offset, &g_tether_l11_spark_offsets[i]);
        }
        if (i >= 2 && (i == 0x13 || !(i & 1))) {
            FastVecSub(vb, &g_tether_l11_points[0][i], g_hero_l11_position);
            if (g_hero_control_locked != 0) {
                float point_up_dot = FastVecDot(vb, g_hero_state.ent + 0xE0);
                {
                    char *ax = g_hero_state.ent + 0xE0;
                    FastVecScale(temp_vector, ax, point_up_dot);
                    FastVecSub(vb, vb, temp_vector);
                }
            } else {
                *(int *)&vb[2] = 0;
            }
            side_length = FastVecLength(vb);
            if (side_length == 0.0f)
                vb[2] = 1.0f;
            else
                FastVecScale(vb, vb, 1.0f / side_length);
            vb[3] = 5627.925f;
            qcopy(&hit1, vb);
            hit_found = CollLine(g_tether_l11_segment_starts[i], &g_tether_l11_points[0][i], 0x10, self, 0);
            if (hit_found != 0) {
                hit_moby = g_hit_l11_result.hit;
                if (hit_moby != 0) {
                    hit_info = moby_get_private_value_0(hit_moby);
                    if (hit_info == 0) {
                        QueueMobyImpact(hit_moby, &hit1);
                    } else if (hit_moby->cls == 0 || hit_moby->cls->id != 5) {
                        QueueMobyImpact(hit_moby, &hit1);
                    } else {
                        hit_found = 0;
                        held_targets[held_count++] = hit_moby;
                        hit_moby->f98 = 0;
                    }
                }
                if (hit_found != 0) {
                    qcopy(&g_tether_l11_points[0][i], g_hit_l11_result.pos);
                    {
                        short last = i;
                        rope->count = last;
                    }
                    qcopy(rope->b, g_hit_l11_result.pos);
                    if (g_hit_l11_result.hit == 0) {
                        rope->lockA = 0;
                        rope->u.s.h40 = 0;
                    }
                    break;
                }
            }
        }
    }
    }
    for (n = 0; n < held_count; n++)
        held_targets[n]->f98 = held_targets[n]->cls->f10;
    if (hit_found == 0)
        qcopy(rope->b, &g_tether_l11_anchor_vec);
    if (rope->lockA != 0 && (rope->u.q & 0x0000FFFF0000FFFFUL) == 0) {
        tv = hb.q;
        FastVecSub(temp_vector, rope->lockA->pos, g_hero_l11_position);
        if (g_hero_control_locked != 0) {
            up_dot_a = FastVecDot(temp_vector, g_hero_state.ent + 0xE0);
            FastVecScale(tv, g_hero_state.ent + 0xE0, up_dot_a);
            FastVecSub(temp_vector, temp_vector, tv);
        } else {
            *(int *)&temp_vector[2] = 0;
        }
        vec_scale_to_length(temp_vector, temp_vector, 1.0f);
        temp_vector[3] = 5627.925f;
        make_hit_descriptor(&hb.a.r, self, 0x210000, temp_vector, (&g_item_l11_record_table[g_item_slot_to_record.cur])->f70);
        hb.a.r.kind = 5;
        hb.a.r.flag = 3;
        hb.a.r.tag = self->tag;
        an = 5;
        QueueMobyImpact(rope->lockA, &hb.a.r);
        hit_info_a = moby_get_private_value_0(rope->lockA);
        if (hit_info_a != 0) {
            if (((short *)hit_info_a)[2] == 1)
                an = 1;
        }
        {
            short result = an;
            rope->u.s.h44 = result;
        }
    }
    if (rope->lockB != 0 && (rope->u.q & 0xFFFF0000FFFF0000UL) == 0) {
        FastVecSub(temp_vector, rope->lockB->pos, g_hero_l11_position);
        if (g_hero_control_locked != 0) {
            up_dot_b = FastVecDot(temp_vector, g_hero_state.ent + 0xE0);
            FastVecScale(hb.q, g_hero_state.ent + 0xE0, up_dot_b);
            FastVecSub(temp_vector, temp_vector, hb.q);
        } else {
            *(int *)&temp_vector[2] = 0;
        }
        vec_scale_to_length(temp_vector, temp_vector, 1.0f);
        temp_vector[3] = 5627.925f;
        make_hit_descriptor(&hb.b.r, self, 0x210000, temp_vector, (&g_item_l11_record_table[g_item_slot_to_record.cur])->f70);
        hb.b.r.kind = 5;
        hb.b.r.flag = 3;
        hb.b.r.tag = self->tag;
        bn = 5;
        QueueMobyImpact(rope->lockB, &hb.b.r);
        hit_info_b = moby_get_private_value_0(rope->lockB);
        if (hit_info_b != 0) {
            if (((short *)hit_info_b)[2] == 1)
                bn = 1;
        }
        {
            short result = bn;
            rope->u.s.h46 = result;
        }
    }
    /* Four short jagged arcs: two at the hand end and two at the far end of the chain, rebuilt
       when their timers run out and jittered in between. */
    for (k = 0; k < 4; k++) {
        if (k < 2) {
            {
                float *from = rope->a;
                qcopy(hb.q, from);
            }
            streak_length = 0.4f;
        } else {
            qcopy(hb.q, rope->b);
            streak_length = 0.5f;
        }
        if (FastDecTimer(&g_tether_label_y[k]) != 0) {
            g_tether_label_y[k] = g_tether_label_y_reset[k];
            g_tether_label_fade[k] = 0;
            angle0 = math_random_signed_float_range(0.52359885f, 1.0471977f);
            angle1 = math_random_float_range(-1.0471977f, 0.17453295f);
            FastVecScale(temp_vector, chain_direction, streak_length);
            math_apply_axis_rotation_to_quat(temp_vector, temp_vector, g_tether_axis_vectors, angle1);
            math_apply_axis_rotation_to_quat(temp_vector, temp_vector, g_tether_axis_vectors + 0x10, angle0);
            qcopy(&g_tether_l11_rope_nodes[k].v[0], hb.q);
            bend_sign = 1.0f;
            FastVecAdd(&g_tether_l11_rope_nodes[k].v[1], hb.q, temp_vector);
            for (j1 = 2; j1 < 5; j1++) {
                FastVecSub(hb.q + 4, &g_tether_l11_rope_points[k].p[j1 - 1], g_hero_l11_position);
                kf = math_random_float_range(0.17453295f, 0.9599312f) * bend_sign;
                bend_sign = -bend_sign;
                math_apply_axis_rotation_to_quat(temp_vector, temp_vector, hb.q + 4, kf);
                FastVecAdd(g_tether_l11_rope_nodes[k].v + j1, &g_tether_l11_rope_points[k].p[j1 - 1], temp_vector);
            }
        } else {
            for (j2 = 1; j2 < 5; j2++) {
                q = tmp[j2];
                FastVecSub(q, g_tether_l11_rope_nodes[k].v + j2, &g_tether_l11_rope_points[k].p[j2 - 1]);
                q[0] = q[0] + math_random_signed_float_range(0.0f, 0.1f);
                q[1] = q[1] + math_random_signed_float_range(0.0f, 0.1f);
                q[2] = q[2] + math_random_signed_float_range(0.0f, 0.1f);
            }
            qcopy(&g_tether_l11_rope_nodes[k].v[0], hb.q);
            for (j2 = 1; j2 < 5; j2++)
                FastVecAdd(g_tether_l11_rope_nodes[k].v + j2, &g_tether_l11_rope_points[k].p[j2 - 1], tmp[j2]);
            {
                int x = g_tether_label_x[k];
                int y = g_tether_label_y[k];
                if (x < y)
                    x = y - x;
                else
                    x = x - y;
                kf = IntToFloat(x);
                kf = kf / IntToFloat(0xF);
            }
            {
                fade = FloatToInt((1.0f - kf) * 32.0f);
                g_tether_label_fade[k] = fade;
            }
        }
    }
    {
        angle0 = math_random_signed_float_range(0.52359885f, 1.0471977f);
        angle1 = math_random_float_range(-0.52359885f, 1.0471977f);
        FastVecScale(temp_vector, chain_direction, g_tether_chain_scale);
        math_apply_axis_rotation_to_quat(temp_vector, temp_vector, g_tether_axis_vectors, angle1);
        math_apply_axis_rotation_to_quat(temp_vector, temp_vector, g_tether_axis_vectors + 0x10, angle0);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        spark_size = math_random_float_range(0.2f, 0.6f);
        part_spawn_ground_effect(rope, 0xF, spark_size * 0.3f, spark_size, g_tether_l11_effect_color | 0x7F000000, 0, spin, temp_vector, 1, 0.0f);
        spin = -spin;
        part_spawn_ground_effect(rope, 0xF, spark_size * 0.15f, spark_size * 0.5f, 0x307F7F7F, 0, spin, temp_vector, 1, 0.0f);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        spark_size = math_random_float_range(0.15f, 3.0f);
        part_spawn_ground_effect(rope->b, 0xC, spark_size * 0.1f, spark_size, g_tether_l11_effect_color | 0x7F000000, 0, spin, g_identity_l11_matrix, 1, 0.0f);
    }
}

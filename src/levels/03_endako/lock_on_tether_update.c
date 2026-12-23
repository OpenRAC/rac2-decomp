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
    float start[4];                     /* 0x00 */
    float end[4];                       /* 0x10 */
    Tgt *lockA;                         /* 0x20 */
    char pad1[0x38 - 0x24];
    Tgt *lockB;                         /* 0x38 */
    short pad2;
    short point_count;                        /* 0x3E */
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
    unsigned short class_id;                 /* 0xAA */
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
    float yaw;
    char pad2[0x2290 - 0x9C];
    char *moby;
} Cam;

typedef struct Level { char pad0[0x12]; unsigned char cur; } Level;
typedef struct Slot { char pad0[4]; unsigned char on; char pad1[0x70 - 5]; float f70; char pad2[0xE0 - 0x74]; } Slot;

extern Level g_item_slot_to_record;
extern Slot g_item_l03_record_table[];
extern Cam g_hero_state;
extern char g_tether_axis_vectors[];
extern int g_hero_l03_block_flag;
extern float g_effect_descriptor_default[] MACRO_ADDR;
extern int g_tether_l03_timer;
extern short g_tether_l03_timers[] MACRO_ADDR;
extern short g_tether_l03_fades[] MACRO_ADDR;
extern short g_tether_l03_timer_resets[] MACRO_ADDR;
extern short g_tether_l03_x_positions[] MACRO_ADDR;
extern float g_hero_l03_state_alias[];
extern char g_camera_pose_buffer[];
/* The collision query's result: what the segment hit, and where. */
typedef struct HitResult {
    Tgt *hit;                           /* 0x0 */
    int pad;
    float pos[4];                       /* 0x8 */
} HitResult;
extern HitResult g_collision_hit_result;
extern Tgt *g_target_l03_list[];
extern float g_tether_trace_starts[][4], g_tether_l03_point_offsets[][4];
extern Vec g_tether_l03_rope_points[2][20];
extern V4 g_tether_l03_end_point;
extern float g_tether_l03_old_heights[];
extern Vec g_tether_point_deltas[];
extern float g_tether_l03_heights[];
typedef struct { V4 v[5]; } Node5;
typedef struct { V4 hdr; V4 p[4]; } Hdr5;
extern Hdr5 g_tether_hinge_headers[];
extern Node5 g_tether_hinge_nodes[];

extern float g_tether_l03_reach __attribute__((sda));
extern float g_tether_slack_limit __attribute__((sda));
extern float g_tether_l03_angle_limit __attribute__((sda));
extern float g_tether_l03_wave_spacing __attribute__((sda));
extern float g_tether_l03_wave_amp_start __attribute__((sda));
extern float g_tether_l03_wave_amp_end __attribute__((sda));
extern float g_tether_l03_wave_phase __attribute__((sda));
extern float g_tether_l03_wave_speed __attribute__((sda));
extern float g_tether_l03_spiral_phase __attribute__((sda));
extern float g_tether_l03_spiral_speed __attribute__((sda));
extern float g_tether_l03_spiral_spacing __attribute__((sda));
extern float g_tether_l03_ripple_amp __attribute__((sda));
extern float g_tether_l03_radial_scale __attribute__((sda));
extern float g_tether_l03_ripple_phase __attribute__((sda));
extern float g_tether_l03_ripple_speed __attribute__((sda));
extern float g_tether_l03_ripple_spacing __attribute__((sda));
extern float g_tether_l03_jitter_min __attribute__((sda));
extern float g_tether_l03_jitter_max __attribute__((sda));
extern float g_tether_l03_vector_scale __attribute__((sda));
extern float g_tether_l03_score_weight __attribute__((sda));
extern int g_tether_l03_color __attribute__((sda));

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

/* Updates the lock-on tether from the hero's hand. It picks the best targets in range, sways a chain of twenty points toward them, stops it where it hits something, and adds the glow spots and sparks. */
void lock_l03_on_tether_update(Moby *self)
{
    int dual_lock = g_item_l03_record_table[g_item_slot_to_record.cur].on != 0;
    float reach = g_tether_l03_reach * 0.05f;
    Rope *rope = self->rope;
    float v0[4] __attribute__((aligned(16)));
    float va[4] __attribute__((aligned(16)));
    float vb[4] __attribute__((aligned(16)));
    Hit hit_desc __attribute__((aligned(16)));
    float aim_dir[4] __attribute__((aligned(16)));
    float v70[4] __attribute__((aligned(16)));
    float next_step[4] __attribute__((aligned(16)));
    float segment_step[4] __attribute__((aligned(16)));
    float strand_offset[4] __attribute__((aligned(16)));
    Tgt *held_targets[128];
    float s2B0[4] __attribute__((aligned(16)));
    union {
        float q[16];
        struct { Hit r; } b;
        struct { float pad[4]; Hit r; } a;
    } hb __attribute__((aligned(16)));
    float tmp[5][4] __attribute__((aligned(16)));
    Tgt *best = 0, *second = 0;
    int line_hit, held_count;
    float bestScore = 0.0f, secondScore = 0.0f;
    float lock_distance;
    float angle0, angle1;
    int n;
    Tgt *target;
    int target_index;
    float side_distance, heading_diff, facing_diff, forward_dot, flat_length, score, proj, angle_score, distance_score;
    float first_distance;
    float *pvars_a, *pvars_b;
    Tgt *target_a, *target_b;
    float length, blend;
    float amp, height, angle, old_height, cd;
    int mirror_index;
    Tgt *hit_moby;
    float *hit_pvars;
    float *tv, apj, *struck_pvars_a;
    int an;
    float bpj, *struck_pvars_b;
    int bn;
    float ksize, kf, ks;
    int j1, j2;
    float *q;
    int spin;
    float spark_size, cd2;
    Vec *prev;
    float proj2, cm2;
    /* Declared here, not in its block: k's pseudo number sets the bucket of k + 1 in the
       gcse hash, which orders the spill slots at 0x394 and 0x398. */
    short fade;
    int k;

    g_tether_l03_wave_phase = FastAddRotations(g_tether_l03_wave_phase, g_tether_l03_wave_speed);
    g_tether_l03_spiral_phase = fast_subtract_rotations(g_tether_l03_spiral_phase, g_tether_l03_spiral_speed);
    g_tether_l03_ripple_phase = FastAddRotations(g_tether_l03_ripple_phase, g_tether_l03_ripple_speed);

    if (rope->lockA == 0 || (dual_lock && rope->lockB == 0)) {
        if (rope->lockB != 0) {
            rope->lockA = rope->lockB;
            rope->u.s.h40 = rope->u.s.h42;
            rope->lockB = 0;
            rope->u.s.h42 = 0;
        } else {
            target_index = 0;
            for (target = g_target_l03_list[0]; target != 0; target = g_target_l03_list[++target_index]) {
                if (target != rope->lockA && target != rope->lockB) {
                    if (target != 0 && target->cls != 0 && target->cls->id == 5) {
                        if (target->kind != 0xFE) {
                        if (target->kind != 0xFD) {
                            if (moby_get_private_value_0(target) != 0) {
                                FastVecSub(v0, target->pos, rope);
                                if (g_hero_l03_block_flag != 0) {
                                    proj = FastVecDot(v0, g_hero_state.moby + 0xE0);
                                    FastVecScale(va, g_hero_state.moby + 0xE0, proj);
                                    FastVecSub(vb, v0, va);
                                    side_distance = FastVecLength(vb);
                                } else {
                                    side_distance = vec_length_xy(v0);
                                }
                                if (!(g_tether_l03_reach < side_distance)) {
                                    heading_diff = FastDiffRots(g_hero_l03_state_alias[0x158 / 4], mat_fast_helper_a(target->pos[0] - g_hero_l03_state_alias[0x140 / 4], target->pos[1] - g_hero_l03_state_alias[0x144 / 4]));
                                    if (!(g_tether_l03_angle_limit < heading_diff)) {
                                        /* Dead on every path, but retail keeps it: the zero is reused by the
                                           `flat_length` test below ($f21, c.eq.s). */
                                        facing_diff = 0.0f;
                                        if (g_hero_l03_block_flag != 0) {
                                            FastVecSub(va, target->pos, &g_hero_state.x);
                                            proj2 = FastVecDot(va, g_hero_state.moby + 0xE0);
                                            FastVecScale(vb, g_hero_state.moby + 0xE0, proj2);
                                            FastVecSub(va, va, vb);
                                            forward_dot = FastVecDot(va, g_hero_state.moby + 0xC0);
                                            flat_length = FastVecLength(va);
                                            if (flat_length == 0.0f)
                                                continue;
                                            facing_diff = 1.5707964f - math_fast_angle_helper(forward_dot / flat_length);
                                        } else {
                                            facing_diff = FastDiffRots(mat_fast_helper_a(target->pos[0] - g_hero_state.x, target->pos[1] - g_hero_state.y), g_hero_state.yaw);
                                        }
                                            if (!(g_tether_slack_limit < facing_diff)) {
                                                angle_score = (g_tether_l03_angle_limit - heading_diff) / g_tether_l03_angle_limit;
                                                distance_score = (g_tether_l03_reach - side_distance) / g_tether_l03_reach;
                                                score = angle_score * g_tether_l03_score_weight + distance_score;
                                                if (bestScore < score) {
                                                    secondScore = bestScore;
                                                    bestScore = score;
                                                    second = best;
                                                    best = target;
                                                } else if (secondScore < score) {
                                                    second = target;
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
            if (math_fast_float_d(&g_tether_l03_timer) != 0)
                g_tether_l03_timer = 0xA;
        }
    }
    if (second != 0 && dual_lock) {
        first_distance = fast_vec_dist(rope, best->pos);
        if (first_distance < g_tether_l03_reach && first_distance + fast_vec_dist(best->pos, second->pos) < g_tether_l03_reach) {
            rope->u.s.h42 = 0;
            rope->lockB = second;
        }
    }
    lock_distance = 0.0f;
    if (rope->lockA != 0) {
        pvars_a = moby_get_private_value_0(rope->lockA);
        target_a = rope->lockA;
        qcopy(v0, target_a->pos);
        FastVecScale(va, (char *)target_a + 0xE0, pvars_a[4]);
        FastVecAdd(v0, v0, va);
        lock_distance = fast_vec_dist(rope, v0);
        reach = lock_distance * 0.05f;
    }
    if (rope->lockB != 0) {
        pvars_b = moby_get_private_value_0(rope->lockB);
        target_b = rope->lockB;
        qcopy(va, target_b->pos);
        FastVecScale(vb, (char *)target_b + 0xE0, pvars_b[4]);
        FastVecAdd(va, va, vb);
        reach = (fast_vec_dist(v0, va) + lock_distance) * 0.05f;
    }
    if (dual_lock)
        g_tether_l03_color = 0x207F20;
    else
        g_tether_l03_color = 0x7F2020;
    vec_clear_128(vb);
    make_hit_descriptor(&hit_desc, self, 0x210000, vb, (&g_item_l03_record_table[g_item_slot_to_record.cur])->f70);
    hit_desc.kind = 5;
    hit_desc.flag = 1;
    hit_desc.tag = self->class_id;
    rope->point_count = 0x14;
    coll_process_hit(rope, 0x10, g_hero_state.moby, &hit_desc, 0.3f);
    FastVecSub(aim_dir, rope->end, rope);
    vec_scale_to_length(aim_dir, aim_dir, 1.0f);
    if (rope->lockA != 0 || rope->lockB != 0) {
        FastVecCross(v70, aim_dir, (char *)&g_hero_state + 0x2C0);
        math_apply_axis_rotation_to_quat(aim_dir, aim_dir, v70, 0.17453295f);
    }
    line_hit = 0;
    FastVecScale(segment_step, aim_dir, reach);
    held_count = 0;
    /* These named pointers, and the short locals below, are live but also steer: each adds
       insns that exist at gcse and die later (asm operands keep the copy; the sign extension
       dies at combine). gcse's hash needs 677 buckets, max_cuid >= 1352, for retail's spill
       slots. See F4 in docs/contributing/matching-blockers.md. */
    {
        float *anchor = rope->start;
        qcopy(&g_tether_l03_rope_points[0][0], anchor);
    }
    {
        float *anchor = rope->start;
        qcopy(&g_tether_l03_rope_points[1][0], anchor);
    }
    {
    int i;
    /* Point 0 stays on the hand. Strand 0 is the swaying chain; strand 1 is a copy of it with a
       ripple added, the far half mirroring the near half. */
    for (i = 1; i < 20; i++) {
        amp = g_tether_l03_wave_amp_start + (g_tether_l03_wave_amp_end - g_tether_l03_wave_amp_start) * (IntToFloat(i) * 0.05f);
        height = amp * math_fast_sin_or_cos_b(math_wrap_angle_to_pi(g_tether_l03_wave_phase + (float)i * g_tether_l03_wave_spacing));
        height += math_random_signed_float_range(g_tether_l03_jitter_min, g_tether_l03_jitter_max);
        old_height = g_tether_l03_old_heights[i];
        g_tether_l03_old_heights[i] = height;
        g_tether_l03_rope_points[0][i].f[2] = g_tether_l03_rope_points[0][i].f[2] - old_height;
        vec_transform_or_copy(&g_tether_l03_rope_points[0][i], &g_tether_l03_rope_points[0][i]);
        FastVecSub(v70, &g_tether_l03_rope_points[0][i], g_tether_l03_point_offsets[i]);
        lerp_vector(next_step, v70, segment_step, 0.85f);
        {
            float cm = FastVecLength(next_step);
            if (cm == 0.0f) {
                prev = &g_tether_l03_rope_points[0][i - 1];
                qcopy(&g_tether_l03_rope_points[0][i], prev);
            } else {
                FastVecScale(next_step, next_step, reach / cm);
                FastVecAdd(&g_tether_l03_rope_points[0][i], g_tether_l03_point_offsets[i], next_step);
                qcopy(segment_step, next_step);
            }
        }
        g_tether_l03_rope_points[0][i].f[2] = g_tether_l03_rope_points[0][i].f[2] + height;
        FastVecSub(v70, &g_tether_l03_rope_points[0][i], g_tether_l03_point_offsets[i]);
        if (rope->lockA != 0) {
            if (!dual_lock || rope->lockB == 0) {
                FastVecSub(s2B0, v0, &g_tether_l03_rope_points[0][i]);
                length = FastVecLength(s2B0);
                if (length != 0.0f) {
                    if (i == 0x13) {
                        blend = 0.5f;
                        reach = length;
                    } else if (i >= 0x10) {
                        blend = 0.5f;
                        cd = IntToFloat(0x13 - i);
                        reach = length / cd;
                    } else {
                        blend = 0.1f;
                    }
                    FastVecScale(s2B0, s2B0, reach / length);
                    lerp_vector(segment_step, segment_step, s2B0, blend);
                }
            } else {
                if (i >= 10)
                    FastVecSub(s2B0, va, &g_tether_l03_rope_points[0][i]);
                else
                    FastVecSub(s2B0, v0, &g_tether_l03_rope_points[0][i]);
                length = FastVecLength(s2B0);
                if (length != 0.0f) {
                    if (i == 9 || i == 0x13) {
                        blend = 0.7f;
                        reach = length;
                    } else if (i >= 5 && i < 10) {
                        blend = 0.7f;
                        cd = IntToFloat(9 - i);
                        reach = length / cd;
                    } else if (i >= 0xF) {
                        blend = 0.7f;
                        cd2 = IntToFloat(0x13 - i);
                        reach = length / cd2;
                    } else {
                        blend = 0.2f;
                    }
                    FastVecScale(s2B0, s2B0, reach / length);
                    lerp_vector(segment_step, segment_step, s2B0, blend);
                }
            }
        }
        if (i < 10) {
            angle = math_wrap_angle_to_pi(g_tether_l03_spiral_phase + (float)i * g_tether_l03_spiral_spacing);
            amp = g_tether_l03_ripple_amp * math_fast_sin_or_cos_b(math_wrap_angle_to_pi(g_tether_l03_ripple_phase + (float)i * g_tether_l03_ripple_spacing));
            qcopy(&g_tether_l03_rope_points[1][i], &g_tether_l03_rope_points[0][i]);
            height = amp * math_fast_sin_or_cos_b(angle) + math_random_signed_float_range(0.0f, 0.1f);
            g_tether_l03_heights[i] = height;
            g_tether_l03_rope_points[1][i].f[2] = g_tether_l03_rope_points[1][i].f[2] + height;
            {
                float bearing = FastAddRotations(mat_fast_helper_a(v70[0], v70[1]), 1.5707965f);
                {
                    float radial = g_tether_l03_radial_scale * math_fast_sin_or_cos_a(angle);
                    strand_offset[0] = math_fast_sin_or_cos_a(bearing) * radial;
                    strand_offset[1] = math_fast_sin_or_cos_b(bearing) * radial;
                    strand_offset[2] = 0.0f;
                    qcopy_nc(&g_tether_point_deltas[i], strand_offset);
                }
            }
            FastVecAdd(&g_tether_l03_rope_points[1][i], &g_tether_l03_rope_points[1][i], strand_offset);
        } else {
            mirror_index = 0x15 - i;
            qcopy(&g_tether_l03_rope_points[1][i], &g_tether_l03_rope_points[0][i]);
            g_tether_l03_rope_points[1][i].f[2] = g_tether_l03_rope_points[1][i].f[2] + g_tether_l03_heights[mirror_index];
            FastVecAdd(&g_tether_l03_rope_points[1][i], &g_tether_l03_rope_points[1][i], &g_tether_point_deltas[mirror_index]);
            qcopy(strand_offset, &g_tether_point_deltas[i]);
        }
        /* Only every other point, and the last one, is tested against the world; a hit cuts the
           tether there. */
        if (i >= 2 && (i == 0x13 || !(i & 1))) {
            FastVecSub(vb, &g_tether_l03_rope_points[0][i], g_camera_pose_buffer);
            if (g_hero_l03_block_flag != 0) {
                float cpj = FastVecDot(vb, g_hero_state.moby + 0xE0);
                {
                    char *ax = g_hero_state.moby + 0xE0;
                    FastVecScale(s2B0, ax, cpj);
                    FastVecSub(vb, vb, s2B0);
                }
            } else {
                *(int *)&vb[2] = 0;
            }
            cm2 = FastVecLength(vb);
            if (cm2 == 0.0f)
                vb[2] = 1.0f;
            else
                FastVecScale(vb, vb, 1.0f / cm2);
            vb[3] = 5627.925f;
            qcopy(&hit_desc, vb);
            line_hit = CollLine(g_tether_trace_starts[i], &g_tether_l03_rope_points[0][i], 0x10, self, 0);
            if (line_hit != 0) {
                hit_moby = g_collision_hit_result.hit;
                if (hit_moby != 0) {
                    hit_pvars = moby_get_private_value_0(hit_moby);
                    if (hit_pvars == 0) {
                        QueueMobyImpact(hit_moby, &hit_desc);
                    } else if (hit_moby->cls == 0 || hit_moby->cls->id != 5) {
                        QueueMobyImpact(hit_moby, &hit_desc);
                    } else {
                        line_hit = 0;
                        held_targets[held_count++] = hit_moby;
                        hit_moby->f98 = 0;
                    }
                }
                if (line_hit != 0) {
                    qcopy(&g_tether_l03_rope_points[0][i], g_collision_hit_result.pos);
                    {
                        short last = i;
                        rope->point_count = last;
                    }
                    qcopy(rope->end, g_collision_hit_result.pos);
                    if (g_collision_hit_result.hit == 0) {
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
    if (line_hit == 0)
        qcopy(rope->end, &g_tether_l03_end_point);
    /* A locked target is struck only while both of its 16-bit counters are zero (+0x40 and +0x44
       for the first, +0x42 and +0x46 for the second). */
    if (rope->lockA != 0 && (rope->u.q & 0x0000FFFF0000FFFFUL) == 0) {
        tv = hb.q;
        FastVecSub(s2B0, rope->lockA->pos, g_camera_pose_buffer);
        if (g_hero_l03_block_flag != 0) {
            apj = FastVecDot(s2B0, g_hero_state.moby + 0xE0);
            FastVecScale(tv, g_hero_state.moby + 0xE0, apj);
            FastVecSub(s2B0, s2B0, tv);
        } else {
            *(int *)&s2B0[2] = 0;
        }
        vec_scale_to_length(s2B0, s2B0, 1.0f);
        s2B0[3] = 5627.925f;
        make_hit_descriptor(&hb.a.r, self, 0x210000, s2B0, (&g_item_l03_record_table[g_item_slot_to_record.cur])->f70);
        hb.a.r.kind = 5;
        hb.a.r.flag = 3;
        hb.a.r.tag = self->class_id;
        an = 5;
        QueueMobyImpact(rope->lockA, &hb.a.r);
        struck_pvars_a = moby_get_private_value_0(rope->lockA);
        if (struck_pvars_a != 0) {
            if (((short *)struck_pvars_a)[2] == 1)
                an = 1;
        }
        {
            short result = an;
            rope->u.s.h44 = result;
        }
    }
    if (rope->lockB != 0 && (rope->u.q & 0xFFFF0000FFFF0000UL) == 0) {
        FastVecSub(s2B0, rope->lockB->pos, g_camera_pose_buffer);
        if (g_hero_l03_block_flag != 0) {
            bpj = FastVecDot(s2B0, g_hero_state.moby + 0xE0);
            FastVecScale(hb.q, g_hero_state.moby + 0xE0, bpj);
            FastVecSub(s2B0, s2B0, hb.q);
        } else {
            *(int *)&s2B0[2] = 0;
        }
        vec_scale_to_length(s2B0, s2B0, 1.0f);
        s2B0[3] = 5627.925f;
        make_hit_descriptor(&hb.b.r, self, 0x210000, s2B0, (&g_item_l03_record_table[g_item_slot_to_record.cur])->f70);
        hb.b.r.kind = 5;
        hb.b.r.flag = 3;
        hb.b.r.tag = self->class_id;
        bn = 5;
        QueueMobyImpact(rope->lockB, &hb.b.r);
        struck_pvars_b = moby_get_private_value_0(rope->lockB);
        if (struck_pvars_b != 0) {
            if (((short *)struck_pvars_b)[2] == 1)
                bn = 1;
        }
        {
            short result = bn;
            rope->u.s.h46 = result;
        }
    }
    /* Four jagged five-point sparks, two at the hand and two at the far end, each rebuilt when
       its timer runs out. */
    for (k = 0; k < 4; k++) {
        if (k < 2) {
            {
                float *from = rope->start;
                qcopy(hb.q, from);
            }
            ksize = 0.4f;
        } else {
            qcopy(hb.q, rope->end);
            ksize = 0.5f;
        }
        if (FastDecTimer(&g_tether_l03_timers[k]) != 0) {
            g_tether_l03_timers[k] = g_tether_l03_timer_resets[k];
            g_tether_l03_fades[k] = 0;
            angle0 = math_random_signed_float_range(0.52359885f, 1.0471977f);
            angle1 = math_random_float_range(-1.0471977f, 0.17453295f);
            FastVecScale(s2B0, aim_dir, ksize);
            math_apply_axis_rotation_to_quat(s2B0, s2B0, g_tether_axis_vectors, angle1);
            math_apply_axis_rotation_to_quat(s2B0, s2B0, g_tether_axis_vectors + 0x10, angle0);
            qcopy(&g_tether_hinge_nodes[k].v[0], hb.q);
            ks = 1.0f;
            FastVecAdd(&g_tether_hinge_nodes[k].v[1], hb.q, s2B0);
            for (j1 = 2; j1 < 5; j1++) {
                FastVecSub(hb.q + 4, &g_tether_hinge_headers[k].p[j1 - 1], g_camera_pose_buffer);
                kf = math_random_float_range(0.17453295f, 0.9599312f) * ks;
                ks = -ks;
                math_apply_axis_rotation_to_quat(s2B0, s2B0, hb.q + 4, kf);
                FastVecAdd(g_tether_hinge_nodes[k].v + j1, &g_tether_hinge_headers[k].p[j1 - 1], s2B0);
            }
        } else {
            for (j2 = 1; j2 < 5; j2++) {
                q = tmp[j2];
                FastVecSub(q, g_tether_hinge_nodes[k].v + j2, &g_tether_hinge_headers[k].p[j2 - 1]);
                q[0] = q[0] + math_random_signed_float_range(0.0f, 0.1f);
                q[1] = q[1] + math_random_signed_float_range(0.0f, 0.1f);
                q[2] = q[2] + math_random_signed_float_range(0.0f, 0.1f);
            }
            qcopy(&g_tether_hinge_nodes[k].v[0], hb.q);
            for (j2 = 1; j2 < 5; j2++)
                FastVecAdd(g_tether_hinge_nodes[k].v + j2, &g_tether_hinge_headers[k].p[j2 - 1], tmp[j2]);
            {
                int x = g_tether_l03_x_positions[k];
                int y = g_tether_l03_timers[k];
                if (x < y)
                    x = y - x;
                else
                    x = x - y;
                kf = IntToFloat(x);
                kf = kf / IntToFloat(0xF);
            }
            {
                fade = FloatToInt((1.0f - kf) * 32.0f);
                g_tether_l03_fades[k] = fade;
            }
        }
    }
    {
        angle0 = math_random_signed_float_range(0.52359885f, 1.0471977f);
        angle1 = math_random_float_range(-0.52359885f, 1.0471977f);
        FastVecScale(s2B0, aim_dir, g_tether_l03_vector_scale);
        math_apply_axis_rotation_to_quat(s2B0, s2B0, g_tether_axis_vectors, angle1);
        math_apply_axis_rotation_to_quat(s2B0, s2B0, g_tether_axis_vectors + 0x10, angle0);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        spark_size = math_random_float_range(0.2f, 0.6f);
        part_spawn_ground_effect(rope, 0xF, spark_size * 0.3f, spark_size, g_tether_l03_color | 0x7F000000, 0, spin, s2B0, 1, 0.0f);
        spin = -spin;
        part_spawn_ground_effect(rope, 0xF, spark_size * 0.15f, spark_size * 0.5f, 0x307F7F7F, 0, spin, s2B0, 1, 0.0f);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        spark_size = math_random_float_range(0.15f, 3.0f);
        part_spawn_ground_effect(rope->end, 0xC, spark_size * 0.1f, spark_size, g_tether_l03_color | 0x7F000000, 0, spin, g_effect_descriptor_default, 1, 0.0f);
    }
}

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
extern Slot g_gadget_slot_table[];
extern Cam g_hero_state;
extern char g_tether_axis_vectors[];
extern int g_tether_enabled_flag;
extern float g_ground_l10_effect_params[] MACRO_ADDR;
extern int g_lock_l10_on_tether_timer;
extern short g_tether_marker_timers[] MACRO_ADDR;
extern short g_tether_marker_fades[] MACRO_ADDR;
extern short g_tether_marker_timer_resets[] MACRO_ADDR;
extern short g_tether_l10_marker_x[] MACRO_ADDR;
extern float g_effect_camera[];
extern char g_view_origin_vec[];
/* The collision query's result: what the segment hit, and where. */
typedef struct HitResult {
    Tgt *hit;                           /* 0x0 */
    int pad;
    float pos[4];                       /* 0x8 */
} HitResult;
extern HitResult g_tether_l10_hit_result;
extern Tgt *g_tether_target_list[];
extern float g_tether_l10_segment_starts[][4], g_tether_l10_segment_offsets[][4];
extern Vec g_tether_l10_chain_points[2][20];
extern V4 g_tether_l10_anchor_vec;
extern float g_tether_l10_old_heights[];
extern Vec g_tether_l10_side_shifts[];
extern float g_tether_l10_heights[];
typedef struct { V4 v[5]; } Node5;
typedef struct { V4 hdr; V4 p[4]; } Hdr5;
extern Hdr5 g_tether_hang_headers[];
extern Node5 g_tether_hang_nodes[];

extern float g_tether_l10_reach_dist __attribute__((sda));
extern float g_tether_l10_score_limit __attribute__((sda));
extern float g_tether_l10_angle_limit __attribute__((sda));
extern float g_tether_l10_wave_phase_step __attribute__((sda));
extern float g_tether_wave_amp_min __attribute__((sda));
extern float g_tether_wave_amp_max __attribute__((sda));
extern float g_tether_l10_wave_phase __attribute__((sda));
extern float g_tether_l10_wave_speed __attribute__((sda));
extern float g_tether_l10_spiral_phase __attribute__((sda));
extern float g_tether_l10_spiral_speed __attribute__((sda));
extern float g_tether_l10_spiral_phase_step __attribute__((sda));
extern float g_tether_l10_ripple_amp __attribute__((sda));
extern float g_tether_l10_radial_scale __attribute__((sda));
extern float g_tether_l10_ripple_phase __attribute__((sda));
extern float g_tether_l10_ripple_speed __attribute__((sda));
extern float g_tether_ripple_phase_step __attribute__((sda));
extern float g_tether_l10_noise_min __attribute__((sda));
extern float g_tether_l10_noise_max __attribute__((sda));
extern float g_tether_l10_aim_scale __attribute__((sda));
extern float g_tether_l10_score_weight __attribute__((sda));
extern int g_tether_l10_ground_color __attribute__((sda));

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

/* Update of the lock-on tether. It picks the best one or two targets in front of the
   player, hangs a wiggling chain of points from the hand to them, stops it at walls, hits
   the targets and adds glow spots and sparks. */
void gadget_l10_update_lock_on_tether(Moby *self)
{
    int locked = g_gadget_slot_table[g_item_slot_to_record.cur].on != 0;
    float reach = g_tether_l10_reach_dist * 0.05f;
    Rope *tether = self->rope;
    float point_a[4] __attribute__((aligned(16)));
    float point_b[4] __attribute__((aligned(16)));
    float dir[4] __attribute__((aligned(16)));
    Hit hit_desc __attribute__((aligned(16)));
    float aim_dir[4] __attribute__((aligned(16)));
    float seg_offset[4] __attribute__((aligned(16)));
    float seg_step[4] __attribute__((aligned(16)));
    float seg_carry[4] __attribute__((aligned(16)));
    float side_shift[4] __attribute__((aligned(16)));
    Tgt *passed_targets[128];
    float scratch[4] __attribute__((aligned(16)));
    union {
        float q[16];
        struct { Hit r; } b;
        struct { float pad[4]; Hit r; } a;
    } hb __attribute__((aligned(16)));
    float tmp[5][4] __attribute__((aligned(16)));
    Tgt *best = 0, *second = 0;
    int ray_hit, passed_count;
    float bestScore = 0.0f, secondScore = 0.0f;
    float first_length;
    float angle0, angle1;
    int n;
    Tgt *target;
    int list_index;
    float dist, aim_angle, facing_angle, side_dot, flat_dist, score, proj, angle_score, distance_score;
    float dist_to_first;
    float *aim_info_a, *aim_info_b;
    Tgt *lock_a_target, *lock_b_target;
    float to_target_length, blend;
    float amp, height, angle, prev_height, segments_left;
    int mirror_index;
    Tgt *hit_moby;
    float *hit_info;
    float *tv, apj, *lock_a_info;
    int hit_delay_a;
    float bpj, *lock_b_info;
    int hit_delay_b;
    float arc_scale, arc_age, bend_sign;
    int j1, j2;
    float *node_offset;
    int spin;
    float spot_size, segments_left_end;
    Vec *prev;
    float proj2, flat_length;
    /* Declared here, not in its block: k's pseudo number sets the bucket of k + 1 in the
       gcse hash, which orders the spill slots at 0x394 and 0x398. */
    short fade;
    int k;

    g_tether_l10_wave_phase = FastAddRotations(g_tether_l10_wave_phase, g_tether_l10_wave_speed);
    g_tether_l10_spiral_phase = fast_subtract_rotations(g_tether_l10_spiral_phase, g_tether_l10_spiral_speed);
    g_tether_l10_ripple_phase = FastAddRotations(g_tether_l10_ripple_phase, g_tether_l10_ripple_speed);

    if (tether->lockA == 0 || (locked && tether->lockB == 0)) {
        if (tether->lockB != 0) {
            tether->lockA = tether->lockB;
            tether->u.s.h40 = tether->u.s.h42;
            tether->lockB = 0;
            tether->u.s.h42 = 0;
        } else {
            list_index = 0;
            for (target = g_tether_target_list[0]; target != 0; target = g_tether_target_list[++list_index]) {
                if (target != tether->lockA && target != tether->lockB) {
                    if (target != 0 && target->cls != 0 && target->cls->id == 5) {
                        if (target->kind != 0xFE) {
                        if (target->kind != 0xFD) {
                            if (moby_get_private_value_0(target) != 0) {
                                FastVecSub(point_a, target->pos, tether);
                                if (g_tether_enabled_flag != 0) {
                                    proj = FastVecDot(point_a, g_hero_state.ent + 0xE0);
                                    FastVecScale(point_b, g_hero_state.ent + 0xE0, proj);
                                    FastVecSub(dir, point_a, point_b);
                                    dist = FastVecLength(dir);
                                } else {
                                    dist = vec_length_xy(point_a);
                                }
                                if (!(g_tether_l10_reach_dist < dist)) {
                                    aim_angle = FastDiffRots(g_effect_camera[0x158 / 4], mat_fast_helper_a(target->pos[0] - g_effect_camera[0x140 / 4], target->pos[1] - g_effect_camera[0x144 / 4]));
                                    if (!(g_tether_l10_angle_limit < aim_angle)) {
                                        /* Dead on every path, but retail keeps it: the zero is reused by the
                                           `flat_dist` test below ($f21, c.eq.s). */
                                        facing_angle = 0.0f;
                                        if (g_tether_enabled_flag != 0) {
                                            FastVecSub(point_b, target->pos, &g_hero_state.x);
                                            proj2 = FastVecDot(point_b, g_hero_state.ent + 0xE0);
                                            FastVecScale(dir, g_hero_state.ent + 0xE0, proj2);
                                            FastVecSub(point_b, point_b, dir);
                                            side_dot = FastVecDot(point_b, g_hero_state.ent + 0xC0);
                                            flat_dist = FastVecLength(point_b);
                                            if (flat_dist == 0.0f)
                                                continue;
                                            facing_angle = 1.5707964f - math_fast_angle_helper(side_dot / flat_dist);
                                        } else {
                                            facing_angle = FastDiffRots(mat_fast_helper_a(target->pos[0] - g_hero_state.x, target->pos[1] - g_hero_state.y), g_hero_state.f98);
                                        }
                                            if (!(g_tether_l10_score_limit < facing_angle)) {
                                                angle_score = (g_tether_l10_angle_limit - aim_angle) / g_tether_l10_angle_limit;
                                                distance_score = (g_tether_l10_reach_dist - dist) / g_tether_l10_reach_dist;
                                                score = angle_score * g_tether_l10_score_weight + distance_score;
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
        if (tether->lockA != 0) {
            second = best;
        } else {
            tether->lockA = best;
            tether->u.s.h40 = 0;
            if (math_fast_float_d(&g_lock_l10_on_tether_timer) != 0)
                g_lock_l10_on_tether_timer = 0xA;
        }
    }
    if (second != 0 && locked) {
        dist_to_first = fast_vec_dist(tether, best->pos);
        if (dist_to_first < g_tether_l10_reach_dist && dist_to_first + fast_vec_dist(best->pos, second->pos) < g_tether_l10_reach_dist) {
            tether->u.s.h42 = 0;
            tether->lockB = second;
        }
    }
    first_length = 0.0f;
    if (tether->lockA != 0) {
        aim_info_a = moby_get_private_value_0(tether->lockA);
        lock_a_target = tether->lockA;
        qcopy(point_a, lock_a_target->pos);
        FastVecScale(point_b, (char *)lock_a_target + 0xE0, aim_info_a[4]);
        FastVecAdd(point_a, point_a, point_b);
        first_length = fast_vec_dist(tether, point_a);
        reach = first_length * 0.05f;
    }
    if (tether->lockB != 0) {
        aim_info_b = moby_get_private_value_0(tether->lockB);
        lock_b_target = tether->lockB;
        qcopy(point_b, lock_b_target->pos);
        FastVecScale(dir, (char *)lock_b_target + 0xE0, aim_info_b[4]);
        FastVecAdd(point_b, point_b, dir);
        reach = (fast_vec_dist(point_a, point_b) + first_length) * 0.05f;
    }
    if (locked)
        g_tether_l10_ground_color = 0x207F20;
    else
        g_tether_l10_ground_color = 0x7F2020;
    vec_clear_128(dir);
    make_hit_descriptor(&hit_desc, self, 0x210000, dir, (&g_gadget_slot_table[g_item_slot_to_record.cur])->f70);
    hit_desc.kind = 5;
    hit_desc.flag = 1;
    hit_desc.tag = self->tag;
    tether->count = 0x14;
    coll_process_hit(tether, 0x10, g_hero_state.ent, &hit_desc, 0.3f);
    FastVecSub(aim_dir, tether->b, tether);
    vec_scale_to_length(aim_dir, aim_dir, 1.0f);
    if (tether->lockA != 0 || tether->lockB != 0) {
        FastVecCross(seg_offset, aim_dir, (char *)&g_hero_state + 0x2C0);
        math_apply_axis_rotation_to_quat(aim_dir, aim_dir, seg_offset, 0.17453295f);
    }
    ray_hit = 0;
    FastVecScale(seg_carry, aim_dir, reach);
    passed_count = 0;
    /* These named pointers, and the short locals below, are live but also steer: each adds
       insns that exist at gcse and die later (asm operands keep the copy; the sign extension
       dies at combine). gcse's hash needs 677 buckets, max_cuid >= 1352, for retail's spill
       slots. See F4 in docs/contributing/matching-blockers.md. */
    {
        float *anchor = tether->a;
        qcopy(&g_tether_l10_chain_points[0][0], anchor);
    }
    {
        float *anchor = tether->a;
        qcopy(&g_tether_l10_chain_points[1][0], anchor);
    }
    {
    int i;
    for (i = 1; i < 20; i++) {
        amp = g_tether_wave_amp_min + (g_tether_wave_amp_max - g_tether_wave_amp_min) * (IntToFloat(i) * 0.05f);
        height = amp * math_fast_sin_or_cos_b(math_wrap_angle_to_pi(g_tether_l10_wave_phase + (float)i * g_tether_l10_wave_phase_step));
        height += math_random_signed_float_range(g_tether_l10_noise_min, g_tether_l10_noise_max);
        prev_height = g_tether_l10_old_heights[i];
        g_tether_l10_old_heights[i] = height;
        g_tether_l10_chain_points[0][i].f[2] = g_tether_l10_chain_points[0][i].f[2] - prev_height;
        vec_transform_or_copy(&g_tether_l10_chain_points[0][i], &g_tether_l10_chain_points[0][i]);
        FastVecSub(seg_offset, &g_tether_l10_chain_points[0][i], g_tether_l10_segment_offsets[i]);
        lerp_vector(seg_step, seg_offset, seg_carry, 0.85f);
        {
            float step_length = FastVecLength(seg_step);
            if (step_length == 0.0f) {
                prev = &g_tether_l10_chain_points[0][i - 1];
                qcopy(&g_tether_l10_chain_points[0][i], prev);
            } else {
                FastVecScale(seg_step, seg_step, reach / step_length);
                FastVecAdd(&g_tether_l10_chain_points[0][i], g_tether_l10_segment_offsets[i], seg_step);
                qcopy(seg_carry, seg_step);
            }
        }
        g_tether_l10_chain_points[0][i].f[2] = g_tether_l10_chain_points[0][i].f[2] + height;
        FastVecSub(seg_offset, &g_tether_l10_chain_points[0][i], g_tether_l10_segment_offsets[i]);
        if (tether->lockA != 0) {
            if (!locked || tether->lockB == 0) {
                FastVecSub(scratch, point_a, &g_tether_l10_chain_points[0][i]);
                to_target_length = FastVecLength(scratch);
                if (to_target_length != 0.0f) {
                    if (i == 0x13) {
                        blend = 0.5f;
                        reach = to_target_length;
                    } else if (i >= 0x10) {
                        blend = 0.5f;
                        segments_left = IntToFloat(0x13 - i);
                        reach = to_target_length / segments_left;
                    } else {
                        blend = 0.1f;
                    }
                    FastVecScale(scratch, scratch, reach / to_target_length);
                    lerp_vector(seg_carry, seg_carry, scratch, blend);
                }
            } else {
                if (i >= 10)
                    FastVecSub(scratch, point_b, &g_tether_l10_chain_points[0][i]);
                else
                    FastVecSub(scratch, point_a, &g_tether_l10_chain_points[0][i]);
                to_target_length = FastVecLength(scratch);
                if (to_target_length != 0.0f) {
                    if (i == 9 || i == 0x13) {
                        blend = 0.7f;
                        reach = to_target_length;
                    } else if (i >= 5 && i < 10) {
                        blend = 0.7f;
                        segments_left = IntToFloat(9 - i);
                        reach = to_target_length / segments_left;
                    } else if (i >= 0xF) {
                        blend = 0.7f;
                        segments_left_end = IntToFloat(0x13 - i);
                        reach = to_target_length / segments_left_end;
                    } else {
                        blend = 0.2f;
                    }
                    FastVecScale(scratch, scratch, reach / to_target_length);
                    lerp_vector(seg_carry, seg_carry, scratch, blend);
                }
            }
        }
        if (i < 10) {
            angle = math_wrap_angle_to_pi(g_tether_l10_spiral_phase + (float)i * g_tether_l10_spiral_phase_step);
            amp = g_tether_l10_ripple_amp * math_fast_sin_or_cos_b(math_wrap_angle_to_pi(g_tether_l10_ripple_phase + (float)i * g_tether_ripple_phase_step));
            qcopy(&g_tether_l10_chain_points[1][i], &g_tether_l10_chain_points[0][i]);
            height = amp * math_fast_sin_or_cos_b(angle) + math_random_signed_float_range(0.0f, 0.1f);
            g_tether_l10_heights[i] = height;
            g_tether_l10_chain_points[1][i].f[2] = g_tether_l10_chain_points[1][i].f[2] + height;
            {
                float bearing = FastAddRotations(mat_fast_helper_a(seg_offset[0], seg_offset[1]), 1.5707965f);
                {
                    float radial = g_tether_l10_radial_scale * math_fast_sin_or_cos_a(angle);
                    side_shift[0] = math_fast_sin_or_cos_a(bearing) * radial;
                    side_shift[1] = math_fast_sin_or_cos_b(bearing) * radial;
                    side_shift[2] = 0.0f;
                    qcopy_nc(&g_tether_l10_side_shifts[i], side_shift);
                }
            }
            FastVecAdd(&g_tether_l10_chain_points[1][i], &g_tether_l10_chain_points[1][i], side_shift);
        } else {
            mirror_index = 0x15 - i;
            qcopy(&g_tether_l10_chain_points[1][i], &g_tether_l10_chain_points[0][i]);
            g_tether_l10_chain_points[1][i].f[2] = g_tether_l10_chain_points[1][i].f[2] + g_tether_l10_heights[mirror_index];
            FastVecAdd(&g_tether_l10_chain_points[1][i], &g_tether_l10_chain_points[1][i], &g_tether_l10_side_shifts[mirror_index]);
            qcopy(side_shift, &g_tether_l10_side_shifts[i]);
        }
        if (i >= 2 && (i == 0x13 || !(i & 1))) {
            FastVecSub(dir, &g_tether_l10_chain_points[0][i], g_view_origin_vec);
            if (g_tether_enabled_flag != 0) {
                float cpj = FastVecDot(dir, g_hero_state.ent + 0xE0);
                {
                    char *ax = g_hero_state.ent + 0xE0;
                    FastVecScale(scratch, ax, cpj);
                    FastVecSub(dir, dir, scratch);
                }
            } else {
                *(int *)&dir[2] = 0;
            }
            flat_length = FastVecLength(dir);
            if (flat_length == 0.0f)
                dir[2] = 1.0f;
            else
                FastVecScale(dir, dir, 1.0f / flat_length);
            dir[3] = 5627.925f;
            qcopy(&hit_desc, dir);
            ray_hit = CollLine(g_tether_l10_segment_starts[i], &g_tether_l10_chain_points[0][i], 0x10, self, 0);
            if (ray_hit != 0) {
                hit_moby = g_tether_l10_hit_result.hit;
                if (hit_moby != 0) {
                    hit_info = moby_get_private_value_0(hit_moby);
                    if (hit_info == 0) {
                        QueueMobyImpact(hit_moby, &hit_desc);
                    } else if (hit_moby->cls == 0 || hit_moby->cls->id != 5) {
                        QueueMobyImpact(hit_moby, &hit_desc);
                    } else {
                        ray_hit = 0;
                        passed_targets[passed_count++] = hit_moby;
                        hit_moby->f98 = 0;
                    }
                }
                if (ray_hit != 0) {
                    qcopy(&g_tether_l10_chain_points[0][i], g_tether_l10_hit_result.pos);
                    {
                        short last = i;
                        tether->count = last;
                    }
                    qcopy(tether->b, g_tether_l10_hit_result.pos);
                    if (g_tether_l10_hit_result.hit == 0) {
                        tether->lockA = 0;
                        tether->u.s.h40 = 0;
                    }
                    break;
                }
            }
        }
    }
    }
    for (n = 0; n < passed_count; n++)
        passed_targets[n]->f98 = passed_targets[n]->cls->f10;
    if (ray_hit == 0)
        qcopy(tether->b, &g_tether_l10_anchor_vec);
    if (tether->lockA != 0 && (tether->u.q & 0x0000FFFF0000FFFFUL) == 0) {
        tv = hb.q;
        FastVecSub(scratch, tether->lockA->pos, g_view_origin_vec);
        if (g_tether_enabled_flag != 0) {
            apj = FastVecDot(scratch, g_hero_state.ent + 0xE0);
            FastVecScale(tv, g_hero_state.ent + 0xE0, apj);
            FastVecSub(scratch, scratch, tv);
        } else {
            *(int *)&scratch[2] = 0;
        }
        vec_scale_to_length(scratch, scratch, 1.0f);
        scratch[3] = 5627.925f;
        make_hit_descriptor(&hb.a.r, self, 0x210000, scratch, (&g_gadget_slot_table[g_item_slot_to_record.cur])->f70);
        hb.a.r.kind = 5;
        hb.a.r.flag = 3;
        hb.a.r.tag = self->tag;
        hit_delay_a = 5;
        QueueMobyImpact(tether->lockA, &hb.a.r);
        lock_a_info = moby_get_private_value_0(tether->lockA);
        if (lock_a_info != 0) {
            if (((short *)lock_a_info)[2] == 1)
                hit_delay_a = 1;
        }
        {
            short result = hit_delay_a;
            tether->u.s.h44 = result;
        }
    }
    if (tether->lockB != 0 && (tether->u.q & 0xFFFF0000FFFF0000UL) == 0) {
        FastVecSub(scratch, tether->lockB->pos, g_view_origin_vec);
        if (g_tether_enabled_flag != 0) {
            bpj = FastVecDot(scratch, g_hero_state.ent + 0xE0);
            FastVecScale(hb.q, g_hero_state.ent + 0xE0, bpj);
            FastVecSub(scratch, scratch, hb.q);
        } else {
            *(int *)&scratch[2] = 0;
        }
        vec_scale_to_length(scratch, scratch, 1.0f);
        scratch[3] = 5627.925f;
        make_hit_descriptor(&hb.b.r, self, 0x210000, scratch, (&g_gadget_slot_table[g_item_slot_to_record.cur])->f70);
        hb.b.r.kind = 5;
        hb.b.r.flag = 3;
        hb.b.r.tag = self->tag;
        hit_delay_b = 5;
        QueueMobyImpact(tether->lockB, &hb.b.r);
        lock_b_info = moby_get_private_value_0(tether->lockB);
        if (lock_b_info != 0) {
            if (((short *)lock_b_info)[2] == 1)
                hit_delay_b = 1;
        }
        {
            short result = hit_delay_b;
            tether->u.s.h46 = result;
        }
    }
    /* Four crackling arcs of five points: two start at the hand and two at the far end. */
    for (k = 0; k < 4; k++) {
        if (k < 2) {
            {
                float *from = tether->a;
                qcopy(hb.q, from);
            }
            arc_scale = 0.4f;
        } else {
            qcopy(hb.q, tether->b);
            arc_scale = 0.5f;
        }
        if (FastDecTimer(&g_tether_marker_timers[k]) != 0) {
            g_tether_marker_timers[k] = g_tether_marker_timer_resets[k];
            g_tether_marker_fades[k] = 0;
            angle0 = math_random_signed_float_range(0.52359885f, 1.0471977f);
            angle1 = math_random_float_range(-1.0471977f, 0.17453295f);
            FastVecScale(scratch, aim_dir, arc_scale);
            math_apply_axis_rotation_to_quat(scratch, scratch, g_tether_axis_vectors, angle1);
            math_apply_axis_rotation_to_quat(scratch, scratch, g_tether_axis_vectors + 0x10, angle0);
            qcopy(&g_tether_hang_nodes[k].v[0], hb.q);
            bend_sign = 1.0f;
            FastVecAdd(&g_tether_hang_nodes[k].v[1], hb.q, scratch);
            for (j1 = 2; j1 < 5; j1++) {
                FastVecSub(hb.q + 4, &g_tether_hang_headers[k].p[j1 - 1], g_view_origin_vec);
                arc_age = math_random_float_range(0.17453295f, 0.9599312f) * bend_sign;
                bend_sign = -bend_sign;
                math_apply_axis_rotation_to_quat(scratch, scratch, hb.q + 4, arc_age);
                FastVecAdd(g_tether_hang_nodes[k].v + j1, &g_tether_hang_headers[k].p[j1 - 1], scratch);
            }
        } else {
            for (j2 = 1; j2 < 5; j2++) {
                node_offset = tmp[j2];
                FastVecSub(node_offset, g_tether_hang_nodes[k].v + j2, &g_tether_hang_headers[k].p[j2 - 1]);
                node_offset[0] = node_offset[0] + math_random_signed_float_range(0.0f, 0.1f);
                node_offset[1] = node_offset[1] + math_random_signed_float_range(0.0f, 0.1f);
                node_offset[2] = node_offset[2] + math_random_signed_float_range(0.0f, 0.1f);
            }
            qcopy(&g_tether_hang_nodes[k].v[0], hb.q);
            for (j2 = 1; j2 < 5; j2++)
                FastVecAdd(g_tether_hang_nodes[k].v + j2, &g_tether_hang_headers[k].p[j2 - 1], tmp[j2]);
            {
                int x = g_tether_l10_marker_x[k];
                int y = g_tether_marker_timers[k];
                if (x < y)
                    x = y - x;
                else
                    x = x - y;
                arc_age = IntToFloat(x);
                arc_age = arc_age / IntToFloat(0xF);
            }
            {
                fade = FloatToInt((1.0f - arc_age) * 32.0f);
                g_tether_marker_fades[k] = fade;
            }
        }
    }
    {
        angle0 = math_random_signed_float_range(0.52359885f, 1.0471977f);
        angle1 = math_random_float_range(-0.52359885f, 1.0471977f);
        FastVecScale(scratch, aim_dir, g_tether_l10_aim_scale);
        math_apply_axis_rotation_to_quat(scratch, scratch, g_tether_axis_vectors, angle1);
        math_apply_axis_rotation_to_quat(scratch, scratch, g_tether_axis_vectors + 0x10, angle0);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        spot_size = math_random_float_range(0.2f, 0.6f);
        part_spawn_ground_effect(tether, 0xF, spot_size * 0.3f, spot_size, g_tether_l10_ground_color | 0x7F000000, 0, spin, scratch, 1, 0.0f);
        spin = -spin;
        part_spawn_ground_effect(tether, 0xF, spot_size * 0.15f, spot_size * 0.5f, 0x307F7F7F, 0, spin, scratch, 1, 0.0f);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        spot_size = math_random_float_range(0.15f, 3.0f);
        part_spawn_ground_effect(tether->b, 0xC, spot_size * 0.1f, spot_size, g_tether_l10_ground_color | 0x7F000000, 0, spin, g_ground_l10_effect_params, 1, 0.0f);
    }
}

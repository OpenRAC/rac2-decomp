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
extern Slot g_material_l02_table[];
extern Cam g_hero_state;
extern char g_tether_axis_vectors[];
extern int g_tether_lock_active;
extern float g_zero_l02_vector[] MACRO_ADDR;
extern int g_tether_l02_lock_timer;
extern short g_tether_marker_y[] MACRO_ADDR;
extern short g_tether_marker_fade[] MACRO_ADDR;
extern short g_tether_marker_y_reset[] MACRO_ADDR;
extern short g_tether_l02_marker_x[] MACRO_ADDR;
extern float g_hero_effect_state[];
extern char g_camera_l02_position[];
/* The collision query's result: what the segment hit, and where. */
typedef struct HitResult {
    Tgt *hit;                           /* 0x0 */
    int pad;
    float pos[4];                       /* 0x8 */
} HitResult;
extern HitResult g_hit_l02_result;
extern Tgt *g_target_l02_list[];
extern float g_tether_l02_line_starts[][4], g_tether_line_offsets[][4];
extern Vec g_tether_l02_points[2][20];
extern V4 g_tether_l02_end_point;
extern float g_tether_l02_prev_heights[];
extern Vec g_tether_side_vectors[];
extern float g_tether_l02_heights[];
typedef struct { V4 v[5]; } Node5;
typedef struct { V4 hdr; V4 p[4]; } Hdr5;
extern Hdr5 g_tether_l02_headers[];
extern Node5 g_tether_l02_nodes[];

extern float g_tether_l02_reach __attribute__((sda));
extern float g_tether_l02_side_limit __attribute__((sda));
extern float g_tether_l02_angle_limit __attribute__((sda));
extern float g_tether_l02_wave_spacing __attribute__((sda));
extern float g_tether_l02_amp_start __attribute__((sda));
extern float g_tether_l02_amp_end __attribute__((sda));
extern float g_tether_l02_wave_phase __attribute__((sda));
extern float g_tether_l02_wave_speed __attribute__((sda));
extern float g_tether_l02_spiral_phase __attribute__((sda));
extern float g_tether_l02_spiral_speed __attribute__((sda));
extern float g_tether_l02_spiral_spacing __attribute__((sda));
extern float g_tether_l02_second_amp __attribute__((sda));
extern float g_tether_l02_radial_scale __attribute__((sda));
extern float g_tether_l02_second_phase __attribute__((sda));
extern float g_tether_l02_second_speed __attribute__((sda));
extern float g_tether_l02_second_spacing __attribute__((sda));
extern float g_tether_l02_jitter_min __attribute__((sda));
extern float g_tether_l02_jitter_max __attribute__((sda));
extern float g_tether_l02_vec_scale __attribute__((sda));
extern float g_tether_l02_score_weight __attribute__((sda));
extern int g_tether_l02_glow_color __attribute__((sda));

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

/* Updates the lock-on tether: picks up to two targets, swings the twenty-point rope toward them, bends it around obstacles and adds the glow spots and sparks. */
void lock_l02_on_tether_update(Moby *self)
{
    int dual_lock = g_material_l02_table[g_item_slot_to_record.cur].on != 0;
    float reach = g_tether_l02_reach * 0.05f;
    Rope *rope = self->rope;
    float first_point[4] __attribute__((aligned(16)));
    float va[4] __attribute__((aligned(16)));
    float vb[4] __attribute__((aligned(16)));
    Hit impact __attribute__((aligned(16)));
    float aim_dir[4] __attribute__((aligned(16)));
    float from_base[4] __attribute__((aligned(16)));
    float blended_step[4] __attribute__((aligned(16)));
    float step[4] __attribute__((aligned(16)));
    float side_offset[4] __attribute__((aligned(16)));
    Tgt *passed_targets[128];
    float scratch[4] __attribute__((aligned(16)));
    union {
        float q[16];
        struct { Hit r; } b;
        struct { float pad[4]; Hit r; } a;
    } lock_hits __attribute__((aligned(16)));
    float node_offsets[5][4] __attribute__((aligned(16)));
    Tgt *best = 0, *second = 0;
    int hit_obstacle, passed_count;
    float bestScore = 0.0f, secondScore = 0.0f;
    float first_length;
    float spread_angle, tilt_angle;
    int passed_index;
    Tgt *candidate;
    int scan_index;
    float target_dist, view_angle, hero_angle, cs, sm, score, proj, angle_score, range_score;
    float dist_to_best;
    float *first_info, *second_info;
    Tgt *first_target, *second_target;
    float length, blend;
    float amp, height, angle, previous_height, cd;
    int fa2;
    Tgt *hit_target;
    float *hit_info;
    float *tv, apj, *first_hit_info;
    int first_cooldown;
    float bpj, *second_hit_info;
    int second_cooldown;
    float ksize, kf, zigzag_sign;
    int node, joint;
    float *node_offset;
    int spin;
    float tsize, cd2;
    Vec *prev;
    float proj2, cm2;
    /* Declared here, not in its block: k's pseudo number sets the bucket of k + 1 in the
       gcse hash, which orders the spill slots at 0x394 and 0x398. */
    short fade;
    int k;

    g_tether_l02_wave_phase = FastAddRotations(g_tether_l02_wave_phase, g_tether_l02_wave_speed);
    g_tether_l02_spiral_phase = fast_subtract_rotations(g_tether_l02_spiral_phase, g_tether_l02_spiral_speed);
    g_tether_l02_second_phase = FastAddRotations(g_tether_l02_second_phase, g_tether_l02_second_speed);

    if (rope->lockA == 0 || (dual_lock && rope->lockB == 0)) {
        if (rope->lockB != 0) {
            rope->lockA = rope->lockB;
            rope->u.s.h40 = rope->u.s.h42;
            rope->lockB = 0;
            rope->u.s.h42 = 0;
        } else {
            scan_index = 0;
            for (candidate = g_target_l02_list[0]; candidate != 0; candidate = g_target_l02_list[++scan_index]) {
                if (candidate != rope->lockA && candidate != rope->lockB) {
                    if (candidate != 0 && candidate->cls != 0 && candidate->cls->id == 5) {
                        if (candidate->kind != 0xFE) {
                        if (candidate->kind != 0xFD) {
                            if (moby_get_private_value_0(candidate) != 0) {
                                FastVecSub(first_point, candidate->pos, rope);
                                if (g_tether_lock_active != 0) {
                                    proj = FastVecDot(first_point, g_hero_state.ent + 0xE0);
                                    FastVecScale(va, g_hero_state.ent + 0xE0, proj);
                                    FastVecSub(vb, first_point, va);
                                    target_dist = FastVecLength(vb);
                                } else {
                                    target_dist = vec_length_xy(first_point);
                                }
                                if (!(g_tether_l02_reach < target_dist)) {
                                    view_angle = FastDiffRots(g_hero_effect_state[0x158 / 4], mat_fast_helper_a(candidate->pos[0] - g_hero_effect_state[0x140 / 4], candidate->pos[1] - g_hero_effect_state[0x144 / 4]));
                                    if (!(g_tether_l02_angle_limit < view_angle)) {
                                        /* Dead on every path, but retail keeps it: the zero is reused by the
                                           `sm` test below ($f21, c.eq.s). */
                                        hero_angle = 0.0f;
                                        if (g_tether_lock_active != 0) {
                                            FastVecSub(va, candidate->pos, &g_hero_state.x);
                                            proj2 = FastVecDot(va, g_hero_state.ent + 0xE0);
                                            FastVecScale(vb, g_hero_state.ent + 0xE0, proj2);
                                            FastVecSub(va, va, vb);
                                            cs = FastVecDot(va, g_hero_state.ent + 0xC0);
                                            sm = FastVecLength(va);
                                            if (sm == 0.0f)
                                                continue;
                                            hero_angle = 1.5707964f - math_fast_angle_helper(cs / sm);
                                        } else {
                                            hero_angle = FastDiffRots(mat_fast_helper_a(candidate->pos[0] - g_hero_state.x, candidate->pos[1] - g_hero_state.y), g_hero_state.f98);
                                        }
                                            if (!(g_tether_l02_side_limit < hero_angle)) {
                                                angle_score = (g_tether_l02_angle_limit - view_angle) / g_tether_l02_angle_limit;
                                                range_score = (g_tether_l02_reach - target_dist) / g_tether_l02_reach;
                                                score = angle_score * g_tether_l02_score_weight + range_score;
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
            if (math_fast_float_d(&g_tether_l02_lock_timer) != 0)
                g_tether_l02_lock_timer = 0xA;
        }
    }
    if (second != 0 && dual_lock) {
        dist_to_best = fast_vec_dist(rope, best->pos);
        if (dist_to_best < g_tether_l02_reach && dist_to_best + fast_vec_dist(best->pos, second->pos) < g_tether_l02_reach) {
            rope->u.s.h42 = 0;
            rope->lockB = second;
        }
    }
    first_length = 0.0f;
    if (rope->lockA != 0) {
        first_info = moby_get_private_value_0(rope->lockA);
        first_target = rope->lockA;
        qcopy(first_point, first_target->pos);
        FastVecScale(va, (char *)first_target + 0xE0, first_info[4]);
        FastVecAdd(first_point, first_point, va);
        first_length = fast_vec_dist(rope, first_point);
        reach = first_length * 0.05f;
    }
    if (rope->lockB != 0) {
        second_info = moby_get_private_value_0(rope->lockB);
        second_target = rope->lockB;
        qcopy(va, second_target->pos);
        FastVecScale(vb, (char *)second_target + 0xE0, second_info[4]);
        FastVecAdd(va, va, vb);
        reach = (fast_vec_dist(first_point, va) + first_length) * 0.05f;
    }
    if (dual_lock)
        g_tether_l02_glow_color = 0x207F20;
    else
        g_tether_l02_glow_color = 0x7F2020;
    vec_clear_128(vb);
    make_hit_descriptor(&impact, self, 0x210000, vb, (&g_material_l02_table[g_item_slot_to_record.cur])->f70);
    impact.kind = 5;
    impact.flag = 1;
    impact.tag = self->tag;
    rope->count = 0x14;
    coll_process_hit(rope, 0x10, g_hero_state.ent, &impact, 0.3f);
    FastVecSub(aim_dir, rope->end, rope);
    vec_scale_to_length(aim_dir, aim_dir, 1.0f);
    if (rope->lockA != 0 || rope->lockB != 0) {
        FastVecCross(from_base, aim_dir, (char *)&g_hero_state + 0x2C0);
        math_apply_axis_rotation_to_quat(aim_dir, aim_dir, from_base, 0.17453295f);
    }
    hit_obstacle = 0;
    FastVecScale(step, aim_dir, reach);
    passed_count = 0;
    /* These named pointers, and the short locals below, are live but also steer: each adds
       insns that exist at gcse and die later (asm operands keep the copy; the sign extension
       dies at combine). gcse's hash needs 677 buckets, max_cuid >= 1352, for retail's spill
       slots. See F4 in docs/contributing/matching-blockers.md. */
    {
        float *anchor = rope->start;
        qcopy(&g_tether_l02_points[0][0], anchor);
    }
    {
        float *anchor = rope->start;
        qcopy(&g_tether_l02_points[1][0], anchor);
    }
    {
    int i;
    for (i = 1; i < 20; i++) {
        amp = g_tether_l02_amp_start + (g_tether_l02_amp_end - g_tether_l02_amp_start) * (IntToFloat(i) * 0.05f);
        height = amp * math_fast_sin_or_cos_b(math_wrap_angle_to_pi(g_tether_l02_wave_phase + (float)i * g_tether_l02_wave_spacing));
        height += math_random_signed_float_range(g_tether_l02_jitter_min, g_tether_l02_jitter_max);
        previous_height = g_tether_l02_prev_heights[i];
        g_tether_l02_prev_heights[i] = height;
        g_tether_l02_points[0][i].f[2] = g_tether_l02_points[0][i].f[2] - previous_height;
        vec_transform_or_copy(&g_tether_l02_points[0][i], &g_tether_l02_points[0][i]);
        FastVecSub(from_base, &g_tether_l02_points[0][i], g_tether_line_offsets[i]);
        lerp_vector(blended_step, from_base, step, 0.85f);
        {
            float step_length = FastVecLength(blended_step);
            if (step_length == 0.0f) {
                prev = &g_tether_l02_points[0][i - 1];
                qcopy(&g_tether_l02_points[0][i], prev);
            } else {
                FastVecScale(blended_step, blended_step, reach / step_length);
                FastVecAdd(&g_tether_l02_points[0][i], g_tether_line_offsets[i], blended_step);
                qcopy(step, blended_step);
            }
        }
        g_tether_l02_points[0][i].f[2] = g_tether_l02_points[0][i].f[2] + height;
        FastVecSub(from_base, &g_tether_l02_points[0][i], g_tether_line_offsets[i]);
        if (rope->lockA != 0) {
            if (!dual_lock || rope->lockB == 0) {
                FastVecSub(scratch, first_point, &g_tether_l02_points[0][i]);
                length = FastVecLength(scratch);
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
                    FastVecScale(scratch, scratch, reach / length);
                    lerp_vector(step, step, scratch, blend);
                }
            } else {
                if (i >= 10)
                    FastVecSub(scratch, va, &g_tether_l02_points[0][i]);
                else
                    FastVecSub(scratch, first_point, &g_tether_l02_points[0][i]);
                length = FastVecLength(scratch);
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
                    FastVecScale(scratch, scratch, reach / length);
                    lerp_vector(step, step, scratch, blend);
                }
            }
        }
        if (i < 10) {
            angle = math_wrap_angle_to_pi(g_tether_l02_spiral_phase + (float)i * g_tether_l02_spiral_spacing);
            amp = g_tether_l02_second_amp * math_fast_sin_or_cos_b(math_wrap_angle_to_pi(g_tether_l02_second_phase + (float)i * g_tether_l02_second_spacing));
            qcopy(&g_tether_l02_points[1][i], &g_tether_l02_points[0][i]);
            height = amp * math_fast_sin_or_cos_b(angle) + math_random_signed_float_range(0.0f, 0.1f);
            g_tether_l02_heights[i] = height;
            g_tether_l02_points[1][i].f[2] = g_tether_l02_points[1][i].f[2] + height;
            {
                float bearing = FastAddRotations(mat_fast_helper_a(from_base[0], from_base[1]), 1.5707965f);
                {
                    float radial = g_tether_l02_radial_scale * math_fast_sin_or_cos_a(angle);
                    side_offset[0] = math_fast_sin_or_cos_a(bearing) * radial;
                    side_offset[1] = math_fast_sin_or_cos_b(bearing) * radial;
                    side_offset[2] = 0.0f;
                    qcopy_nc(&g_tether_side_vectors[i], side_offset);
                }
            }
            FastVecAdd(&g_tether_l02_points[1][i], &g_tether_l02_points[1][i], side_offset);
        } else {
            fa2 = 0x15 - i;
            qcopy(&g_tether_l02_points[1][i], &g_tether_l02_points[0][i]);
            g_tether_l02_points[1][i].f[2] = g_tether_l02_points[1][i].f[2] + g_tether_l02_heights[fa2];
            FastVecAdd(&g_tether_l02_points[1][i], &g_tether_l02_points[1][i], &g_tether_side_vectors[fa2]);
            qcopy(side_offset, &g_tether_side_vectors[i]);
        }
        if (i >= 2 && (i == 0x13 || !(i & 1))) {
            FastVecSub(vb, &g_tether_l02_points[0][i], g_camera_l02_position);
            if (g_tether_lock_active != 0) {
                float cpj = FastVecDot(vb, g_hero_state.ent + 0xE0);
                {
                    char *ax = g_hero_state.ent + 0xE0;
                    FastVecScale(scratch, ax, cpj);
                    FastVecSub(vb, vb, scratch);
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
            qcopy(&impact, vb);
            hit_obstacle = CollLine(g_tether_l02_line_starts[i], &g_tether_l02_points[0][i], 0x10, self, 0);
            if (hit_obstacle != 0) {
                hit_target = g_hit_l02_result.hit;
                if (hit_target != 0) {
                    hit_info = moby_get_private_value_0(hit_target);
                    if (hit_info == 0) {
                        QueueMobyImpact(hit_target, &impact);
                    } else if (hit_target->cls == 0 || hit_target->cls->id != 5) {
                        QueueMobyImpact(hit_target, &impact);
                    } else {
                        hit_obstacle = 0;
                        passed_targets[passed_count++] = hit_target;
                        hit_target->f98 = 0;
                    }
                }
                if (hit_obstacle != 0) {
                    qcopy(&g_tether_l02_points[0][i], g_hit_l02_result.pos);
                    {
                        short last = i;
                        rope->count = last;
                    }
                    qcopy(rope->end, g_hit_l02_result.pos);
                    if (g_hit_l02_result.hit == 0) {
                        rope->lockA = 0;
                        rope->u.s.h40 = 0;
                    }
                    break;
                }
            }
        }
    }
    }
    /* Restore the word cleared above on the targets the rope passed through. */
    for (passed_index = 0; passed_index < passed_count; passed_index++)
        passed_targets[passed_index]->f98 = passed_targets[passed_index]->cls->f10;
    if (hit_obstacle == 0)
        qcopy(rope->end, &g_tether_l02_end_point);
    /* A locked target is hit again only when both of its halfwords (h40 and h44, or h42 and h46)
       are zero. */
    if (rope->lockA != 0 && (rope->u.q & 0x0000FFFF0000FFFFUL) == 0) {
        tv = lock_hits.q;
        FastVecSub(scratch, rope->lockA->pos, g_camera_l02_position);
        if (g_tether_lock_active != 0) {
            apj = FastVecDot(scratch, g_hero_state.ent + 0xE0);
            FastVecScale(tv, g_hero_state.ent + 0xE0, apj);
            FastVecSub(scratch, scratch, tv);
        } else {
            *(int *)&scratch[2] = 0;
        }
        vec_scale_to_length(scratch, scratch, 1.0f);
        scratch[3] = 5627.925f;
        make_hit_descriptor(&lock_hits.a.r, self, 0x210000, scratch, (&g_material_l02_table[g_item_slot_to_record.cur])->f70);
        lock_hits.a.r.kind = 5;
        lock_hits.a.r.flag = 3;
        lock_hits.a.r.tag = self->tag;
        first_cooldown = 5;
        QueueMobyImpact(rope->lockA, &lock_hits.a.r);
        first_hit_info = moby_get_private_value_0(rope->lockA);
        if (first_hit_info != 0) {
            if (((short *)first_hit_info)[2] == 1)
                first_cooldown = 1;
        }
        {
            short result = first_cooldown;
            rope->u.s.h44 = result;
        }
    }
    if (rope->lockB != 0 && (rope->u.q & 0xFFFF0000FFFF0000UL) == 0) {
        FastVecSub(scratch, rope->lockB->pos, g_camera_l02_position);
        if (g_tether_lock_active != 0) {
            bpj = FastVecDot(scratch, g_hero_state.ent + 0xE0);
            FastVecScale(lock_hits.q, g_hero_state.ent + 0xE0, bpj);
            FastVecSub(scratch, scratch, lock_hits.q);
        } else {
            *(int *)&scratch[2] = 0;
        }
        vec_scale_to_length(scratch, scratch, 1.0f);
        scratch[3] = 5627.925f;
        make_hit_descriptor(&lock_hits.b.r, self, 0x210000, scratch, (&g_material_l02_table[g_item_slot_to_record.cur])->f70);
        lock_hits.b.r.kind = 5;
        lock_hits.b.r.flag = 3;
        lock_hits.b.r.tag = self->tag;
        second_cooldown = 5;
        QueueMobyImpact(rope->lockB, &lock_hits.b.r);
        second_hit_info = moby_get_private_value_0(rope->lockB);
        if (second_hit_info != 0) {
            if (((short *)second_hit_info)[2] == 1)
                second_cooldown = 1;
        }
        {
            short result = second_cooldown;
            rope->u.s.h46 = result;
        }
    }
    for (k = 0; k < 4; k++) {
        if (k < 2) {
            {
                float *from = rope->start;
                qcopy(lock_hits.q, from);
            }
            ksize = 0.4f;
        } else {
            qcopy(lock_hits.q, rope->end);
            ksize = 0.5f;
        }
        if (FastDecTimer(&g_tether_marker_y[k]) != 0) {
            g_tether_marker_y[k] = g_tether_marker_y_reset[k];
            g_tether_marker_fade[k] = 0;
            spread_angle = math_random_signed_float_range(0.52359885f, 1.0471977f);
            tilt_angle = math_random_float_range(-1.0471977f, 0.17453295f);
            FastVecScale(scratch, aim_dir, ksize);
            math_apply_axis_rotation_to_quat(scratch, scratch, g_tether_axis_vectors, tilt_angle);
            math_apply_axis_rotation_to_quat(scratch, scratch, g_tether_axis_vectors + 0x10, spread_angle);
            qcopy(&g_tether_l02_nodes[k].v[0], lock_hits.q);
            zigzag_sign = 1.0f;
            FastVecAdd(&g_tether_l02_nodes[k].v[1], lock_hits.q, scratch);
            for (node = 2; node < 5; node++) {
                FastVecSub(lock_hits.q + 4, &g_tether_l02_headers[k].p[node - 1], g_camera_l02_position);
                kf = math_random_float_range(0.17453295f, 0.9599312f) * zigzag_sign;
                zigzag_sign = -zigzag_sign;
                math_apply_axis_rotation_to_quat(scratch, scratch, lock_hits.q + 4, kf);
                FastVecAdd(g_tether_l02_nodes[k].v + node, &g_tether_l02_headers[k].p[node - 1], scratch);
            }
        } else {
            for (joint = 1; joint < 5; joint++) {
                node_offset = node_offsets[joint];
                FastVecSub(node_offset, g_tether_l02_nodes[k].v + joint, &g_tether_l02_headers[k].p[joint - 1]);
                node_offset[0] = node_offset[0] + math_random_signed_float_range(0.0f, 0.1f);
                node_offset[1] = node_offset[1] + math_random_signed_float_range(0.0f, 0.1f);
                node_offset[2] = node_offset[2] + math_random_signed_float_range(0.0f, 0.1f);
            }
            qcopy(&g_tether_l02_nodes[k].v[0], lock_hits.q);
            for (joint = 1; joint < 5; joint++)
                FastVecAdd(g_tether_l02_nodes[k].v + joint, &g_tether_l02_headers[k].p[joint - 1], node_offsets[joint]);
            {
                int x = g_tether_l02_marker_x[k];
                int y = g_tether_marker_y[k];
                if (x < y)
                    x = y - x;
                else
                    x = x - y;
                kf = IntToFloat(x);
                kf = kf / IntToFloat(0xF);
            }
            {
                fade = FloatToInt((1.0f - kf) * 32.0f);
                g_tether_marker_fade[k] = fade;
            }
        }
    }
    {
        spread_angle = math_random_signed_float_range(0.52359885f, 1.0471977f);
        tilt_angle = math_random_float_range(-0.52359885f, 1.0471977f);
        FastVecScale(scratch, aim_dir, g_tether_l02_vec_scale);
        math_apply_axis_rotation_to_quat(scratch, scratch, g_tether_axis_vectors, tilt_angle);
        math_apply_axis_rotation_to_quat(scratch, scratch, g_tether_axis_vectors + 0x10, spread_angle);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        tsize = math_random_float_range(0.2f, 0.6f);
        part_spawn_ground_effect(rope, 0xF, tsize * 0.3f, tsize, g_tether_l02_glow_color | 0x7F000000, 0, spin, scratch, 1, 0.0f);
        spin = -spin;
        part_spawn_ground_effect(rope, 0xF, tsize * 0.15f, tsize * 0.5f, 0x307F7F7F, 0, spin, scratch, 1, 0.0f);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        tsize = math_random_float_range(0.15f, 3.0f);
        part_spawn_ground_effect(rope->end, 0xC, tsize * 0.1f, tsize, g_tether_l02_glow_color | 0x7F000000, 0, spin, g_zero_l02_vector, 1, 0.0f);
    }
}

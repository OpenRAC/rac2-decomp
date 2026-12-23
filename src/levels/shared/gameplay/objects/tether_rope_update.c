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
    int collision;                            /* 0x98 */
} Tgt;

typedef struct TgtClass {
    char pad0[0x10];
    int collision;                            /* 0x10 */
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
extern Slot g_item_stage_records[];
extern Cam g_hero_state;
extern char g_tether_axis_vectors[];
extern int g_hero_l08_input_blocked;
extern float g_str_effect_name[] MACRO_ADDR;
extern int g_tether_l08_timer;
extern short g_tether_l08_segment_timers[] MACRO_ADDR;
extern short g_tether_l08_segment_fades[] MACRO_ADDR;
extern short g_tether_segment_resets[] MACRO_ADDR;
extern short g_tether_l08_segment_x[] MACRO_ADDR;
extern float g_hero_l08_extra_state[];
extern char g_hero_position_vec[];
/* The collision query's result: what the segment hit, and where. */
typedef struct HitResult {
    Tgt *hit;                           /* 0x0 */
    int pad;
    float pos[4];                       /* 0x8 */
} HitResult;
extern HitResult g_hero_moby_target;
extern Tgt *g_target_l08_list[];
extern float g_tether_rope_coll_starts[][4], g_tether_rope_coll_deltas[][4];
extern Vec g_tether_l08_rope_points[2][20];
extern V4 g_tether_rope_anchor;
extern float g_tether_rope_old_heights[];
extern Vec g_tether_rope_offsets[];
extern float g_tether_rope_heights[];
typedef struct { V4 v[5]; } Node5;
typedef struct { V4 hdr; V4 p[4]; } Hdr5;
extern Hdr5 g_tether_rope_headers[];
extern Node5 g_tether_l08_rope_nodes[];

extern float g_tether_rope_reach __attribute__((sda));
extern float g_tether_rope_slack_a __attribute__((sda));
extern float g_tether_rope_max_angle __attribute__((sda));
extern float g_tether_rope_wave_spacing __attribute__((sda));
extern float g_tether_rope_amp_start __attribute__((sda));
extern float g_tether_rope_amp_end __attribute__((sda));
extern float g_tether_l08_rope_wave_phase __attribute__((sda));
extern float g_tether_rope_wave_speed __attribute__((sda));
extern float g_tether_rope_twist_phase __attribute__((sda));
extern float g_tether_rope_twist_speed __attribute__((sda));
extern float g_tether_rope_wave_step __attribute__((sda));
extern float g_tether_rope_wave_amp __attribute__((sda));
extern float g_tether_rope_radial_scale __attribute__((sda));
extern float g_tether_l08_rope_wave_phase_2 __attribute__((sda));
extern float g_tether_rope_phase_speed __attribute__((sda));
extern float g_tether_rope_amp_phase_step __attribute__((sda));
extern float g_tether_rope_height_jitter_min __attribute__((sda));
extern float g_tether_rope_height_jitter_max __attribute__((sda));
extern float g_tether_rope_vec_scale __attribute__((sda));
extern float g_tether_rope_score_scale __attribute__((sda));
extern int g_tether_rope_effect_color __attribute__((sda));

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

/* Updates the lock-on tether: picks up to two targets in range and in front of the player, drags
   two twenty-point strands toward them with waves and world collision, sends the targets hits,
   and draws the branching sparks and glow spots. A flag in the held item's record allows the
   second target. */
void tether_rope_update(Moby *moby)
{
    int locked = g_item_stage_records[g_item_slot_to_record.cur].on != 0;
    float reach = g_tether_rope_reach * 0.05f;
    Rope *tether = moby->rope;
    float to_target[4] __attribute__((aligned(16)));
    float va[4] __attribute__((aligned(16)));
    float vb[4] __attribute__((aligned(16)));
    Hit hit1 __attribute__((aligned(16)));
    float rope_dir[4] __attribute__((aligned(16)));
    float v70[4] __attribute__((aligned(16)));
    float link[4] __attribute__((aligned(16)));
    float link_step[4] __attribute__((aligned(16)));
    float wave_offset[4] __attribute__((aligned(16)));
    Tgt *passed_mobys[128];
    float s2B0[4] __attribute__((aligned(16)));
    union {
        float q[16];
        struct { Hit r; } b;
        struct { float pad[4]; Hit r; } a;
    } hb __attribute__((aligned(16)));
    float tmp[5][4] __attribute__((aligned(16)));
    Tgt *best = 0, *second = 0;
    int blocked, passed_count;
    float bestScore = 0.0f, secondScore = 0.0f;
    float len;
    float angle0, angle1;
    int n;
    Tgt *candidate;
    int list_index;
    float dist, heading_difference, aim_angle, side_dot, planar_length, score, proj, angle_score, distance_score;
    float first_distance;
    float *pvars_a, *pvars_b;
    Tgt *target_a, *target_b;
    float length, blend;
    float amp, height, angle, old_height, cd;
    int fa2;
    Tgt *ht;
    float *hinfo;
    float *tv, axis_dot_a, *ainfo;
    int cooldown_a;
    float axis_dot_b, *binfo;
    int cooldown_b;
    float branch_length, kf, side_sign;
    int j1, j2;
    float *jitter;
    int spin;
    float spot_size, cd2;
    Vec *prev;
    float proj2, cm2;
    /* Declared here, not in its block: k's pseudo number sets the bucket of k + 1 in the
       gcse hash, which orders the spill slots at 0x394 and 0x398. */
    short fade;
    int k;

    g_tether_l08_rope_wave_phase = FastAddRotations(g_tether_l08_rope_wave_phase, g_tether_rope_wave_speed);
    g_tether_rope_twist_phase = fast_subtract_rotations(g_tether_rope_twist_phase, g_tether_rope_twist_speed);
    g_tether_l08_rope_wave_phase_2 = FastAddRotations(g_tether_l08_rope_wave_phase_2, g_tether_rope_phase_speed);

    if (tether->lockA == 0 || (locked && tether->lockB == 0)) {
        if (tether->lockB != 0) {
            tether->lockA = tether->lockB;
            tether->u.s.h40 = tether->u.s.h42;
            tether->lockB = 0;
            tether->u.s.h42 = 0;
        } else {
            list_index = 0;
            for (candidate = g_target_l08_list[0]; candidate != 0; candidate = g_target_l08_list[++list_index]) {
                if (candidate != tether->lockA && candidate != tether->lockB) {
                    if (candidate != 0 && candidate->cls != 0 && candidate->cls->id == 5) {
                        if (candidate->kind != 0xFE) {
                        if (candidate->kind != 0xFD) {
                            if (moby_get_private_value_0(candidate) != 0) {
                                FastVecSub(to_target, candidate->pos, tether);
                                if (g_hero_l08_input_blocked != 0) {
                                    proj = FastVecDot(to_target, g_hero_state.ent + 0xE0);
                                    FastVecScale(va, g_hero_state.ent + 0xE0, proj);
                                    FastVecSub(vb, to_target, va);
                                    dist = FastVecLength(vb);
                                } else {
                                    dist = vec_length_xy(to_target);
                                }
                                if (!(g_tether_rope_reach < dist)) {
                                    heading_difference = FastDiffRots(g_hero_l08_extra_state[0x158 / 4], mat_fast_helper_a(candidate->pos[0] - g_hero_l08_extra_state[0x140 / 4], candidate->pos[1] - g_hero_l08_extra_state[0x144 / 4]));
                                    if (!(g_tether_rope_max_angle < heading_difference)) {
                                        /* Dead on every path, but retail keeps it: the zero is reused by the
                                           `planar_length` test below ($f21, c.eq.s). */
                                        aim_angle = 0.0f;
                                        if (g_hero_l08_input_blocked != 0) {
                                            FastVecSub(va, candidate->pos, &g_hero_state.x);
                                            proj2 = FastVecDot(va, g_hero_state.ent + 0xE0);
                                            FastVecScale(vb, g_hero_state.ent + 0xE0, proj2);
                                            FastVecSub(va, va, vb);
                                            side_dot = FastVecDot(va, g_hero_state.ent + 0xC0);
                                            planar_length = FastVecLength(va);
                                            if (planar_length == 0.0f)
                                                continue;
                                            aim_angle = 1.5707964f - math_fast_angle_helper(side_dot / planar_length);
                                        } else {
                                            aim_angle = FastDiffRots(mat_fast_helper_a(candidate->pos[0] - g_hero_state.x, candidate->pos[1] - g_hero_state.y), g_hero_state.f98);
                                        }
                                            if (!(g_tether_rope_slack_a < aim_angle)) {
                                                angle_score = (g_tether_rope_max_angle - heading_difference) / g_tether_rope_max_angle;
                                                distance_score = (g_tether_rope_reach - dist) / g_tether_rope_reach;
                                                score = angle_score * g_tether_rope_score_scale + distance_score;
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
        if (tether->lockA != 0) {
            second = best;
        } else {
            tether->lockA = best;
            tether->u.s.h40 = 0;
            if (math_fast_float_d(&g_tether_l08_timer) != 0)
                g_tether_l08_timer = 0xA;
        }
    }
    if (second != 0 && locked) {
        first_distance = fast_vec_dist(tether, best->pos);
        if (first_distance < g_tether_rope_reach && first_distance + fast_vec_dist(best->pos, second->pos) < g_tether_rope_reach) {
            tether->u.s.h42 = 0;
            tether->lockB = second;
        }
    }
    len = 0.0f;
    if (tether->lockA != 0) {
        pvars_a = moby_get_private_value_0(tether->lockA);
        target_a = tether->lockA;
        qcopy(to_target, target_a->pos);
        FastVecScale(va, (char *)target_a + 0xE0, pvars_a[4]);
        FastVecAdd(to_target, to_target, va);
        len = fast_vec_dist(tether, to_target);
        reach = len * 0.05f;
    }
    if (tether->lockB != 0) {
        pvars_b = moby_get_private_value_0(tether->lockB);
        target_b = tether->lockB;
        qcopy(va, target_b->pos);
        FastVecScale(vb, (char *)target_b + 0xE0, pvars_b[4]);
        FastVecAdd(va, va, vb);
        reach = (fast_vec_dist(to_target, va) + len) * 0.05f;
    }
    if (locked)
        g_tether_rope_effect_color = 0x207F20;
    else
        g_tether_rope_effect_color = 0x7F2020;
    vec_clear_128(vb);
    make_hit_descriptor(&hit1, moby, 0x210000, vb, (&g_item_stage_records[g_item_slot_to_record.cur])->f70);
    hit1.kind = 5;
    hit1.flag = 1;
    hit1.tag = moby->tag;
    tether->count = 0x14;
    coll_process_hit(tether, 0x10, g_hero_state.ent, &hit1, 0.3f);
    FastVecSub(rope_dir, tether->end, tether);
    vec_scale_to_length(rope_dir, rope_dir, 1.0f);
    if (tether->lockA != 0 || tether->lockB != 0) {
        FastVecCross(v70, rope_dir, (char *)&g_hero_state + 0x2C0);
        math_apply_axis_rotation_to_quat(rope_dir, rope_dir, v70, 0.17453295f);
    }
    blocked = 0;
    FastVecScale(link_step, rope_dir, reach);
    passed_count = 0;
    /* These named pointers, and the short locals below, are live but also steer: each adds
       insns that exist at gcse and die later (asm operands keep the copy; the sign extension
       dies at combine). gcse's hash needs 677 buckets, max_cuid >= 1352, for retail's spill
       slots. See F4 in docs/contributing/matching-blockers.md. */
    {
        float *anchor = tether->start;
        qcopy(&g_tether_l08_rope_points[0][0], anchor);
    }
    {
        float *anchor = tether->start;
        qcopy(&g_tether_l08_rope_points[1][0], anchor);
    }
    {
    int i;
    for (i = 1; i < 20; i++) {
        amp = g_tether_rope_amp_start + (g_tether_rope_amp_end - g_tether_rope_amp_start) * (IntToFloat(i) * 0.05f);
        height = amp * math_fast_sin_or_cos_b(math_wrap_angle_to_pi(g_tether_l08_rope_wave_phase + (float)i * g_tether_rope_wave_spacing));
        height += math_random_signed_float_range(g_tether_rope_height_jitter_min, g_tether_rope_height_jitter_max);
        old_height = g_tether_rope_old_heights[i];
        g_tether_rope_old_heights[i] = height;
        g_tether_l08_rope_points[0][i].f[2] = g_tether_l08_rope_points[0][i].f[2] - old_height;
        vec_transform_or_copy(&g_tether_l08_rope_points[0][i], &g_tether_l08_rope_points[0][i]);
        FastVecSub(v70, &g_tether_l08_rope_points[0][i], g_tether_rope_coll_deltas[i]);
        lerp_vector(link, v70, link_step, 0.85f);
        {
            float cm = FastVecLength(link);
            if (cm == 0.0f) {
                prev = &g_tether_l08_rope_points[0][i - 1];
                qcopy(&g_tether_l08_rope_points[0][i], prev);
            } else {
                FastVecScale(link, link, reach / cm);
                FastVecAdd(&g_tether_l08_rope_points[0][i], g_tether_rope_coll_deltas[i], link);
                qcopy(link_step, link);
            }
        }
        g_tether_l08_rope_points[0][i].f[2] = g_tether_l08_rope_points[0][i].f[2] + height;
        FastVecSub(v70, &g_tether_l08_rope_points[0][i], g_tether_rope_coll_deltas[i]);
        if (tether->lockA != 0) {
            if (!locked || tether->lockB == 0) {
                FastVecSub(s2B0, to_target, &g_tether_l08_rope_points[0][i]);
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
                    lerp_vector(link_step, link_step, s2B0, blend);
                }
            } else {
                if (i >= 10)
                    FastVecSub(s2B0, va, &g_tether_l08_rope_points[0][i]);
                else
                    FastVecSub(s2B0, to_target, &g_tether_l08_rope_points[0][i]);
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
                    lerp_vector(link_step, link_step, s2B0, blend);
                }
            }
        }
        if (i < 10) {
            angle = math_wrap_angle_to_pi(g_tether_rope_twist_phase + (float)i * g_tether_rope_wave_step);
            amp = g_tether_rope_wave_amp * math_fast_sin_or_cos_b(math_wrap_angle_to_pi(g_tether_l08_rope_wave_phase_2 + (float)i * g_tether_rope_amp_phase_step));
            qcopy(&g_tether_l08_rope_points[1][i], &g_tether_l08_rope_points[0][i]);
            height = amp * math_fast_sin_or_cos_b(angle) + math_random_signed_float_range(0.0f, 0.1f);
            g_tether_rope_heights[i] = height;
            g_tether_l08_rope_points[1][i].f[2] = g_tether_l08_rope_points[1][i].f[2] + height;
            {
                float bearing = FastAddRotations(mat_fast_helper_a(v70[0], v70[1]), 1.5707965f);
                {
                    float radial = g_tether_rope_radial_scale * math_fast_sin_or_cos_a(angle);
                    wave_offset[0] = math_fast_sin_or_cos_a(bearing) * radial;
                    wave_offset[1] = math_fast_sin_or_cos_b(bearing) * radial;
                    wave_offset[2] = 0.0f;
                    qcopy_nc(&g_tether_rope_offsets[i], wave_offset);
                }
            }
            FastVecAdd(&g_tether_l08_rope_points[1][i], &g_tether_l08_rope_points[1][i], wave_offset);
        } else {
            fa2 = 0x15 - i;
            qcopy(&g_tether_l08_rope_points[1][i], &g_tether_l08_rope_points[0][i]);
            g_tether_l08_rope_points[1][i].f[2] = g_tether_l08_rope_points[1][i].f[2] + g_tether_rope_heights[fa2];
            FastVecAdd(&g_tether_l08_rope_points[1][i], &g_tether_l08_rope_points[1][i], &g_tether_rope_offsets[fa2]);
            qcopy(wave_offset, &g_tether_rope_offsets[i]);
        }
        if (i >= 2 && (i == 0x13 || !(i & 1))) {
            FastVecSub(vb, &g_tether_l08_rope_points[0][i], g_hero_position_vec);
            if (g_hero_l08_input_blocked != 0) {
                float cpj = FastVecDot(vb, g_hero_state.ent + 0xE0);
                {
                    char *ax = g_hero_state.ent + 0xE0;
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
            qcopy(&hit1, vb);
            blocked = CollLine(g_tether_rope_coll_starts[i], &g_tether_l08_rope_points[0][i], 0x10, moby, 0);
            if (blocked != 0) {
                ht = g_hero_moby_target.hit;
                if (ht != 0) {
                    hinfo = moby_get_private_value_0(ht);
                    if (hinfo == 0) {
                        QueueMobyImpact(ht, &hit1);
                    } else if (ht->cls == 0 || ht->cls->id != 5) {
                        QueueMobyImpact(ht, &hit1);
                    } else {
                        blocked = 0;
                        passed_mobys[passed_count++] = ht;
                        ht->collision = 0;
                    }
                }
                if (blocked != 0) {
                    qcopy(&g_tether_l08_rope_points[0][i], g_hero_moby_target.pos);
                    {
                        short last = i;
                        tether->count = last;
                    }
                    qcopy(tether->end, g_hero_moby_target.pos);
                    if (g_hero_moby_target.hit == 0) {
                        tether->lockA = 0;
                        tether->u.s.h40 = 0;
                    }
                    break;
                }
            }
        }
    }
    }
    /* Give back the collision of the targets the rope was allowed to pass through. */
    for (n = 0; n < passed_count; n++)
        passed_mobys[n]->collision = passed_mobys[n]->cls->collision;
    if (blocked == 0)
        qcopy(tether->end, &g_tether_rope_anchor);
    if (tether->lockA != 0 && (tether->u.q & 0x0000FFFF0000FFFFUL) == 0) {
        tv = hb.q;
        FastVecSub(s2B0, tether->lockA->pos, g_hero_position_vec);
        if (g_hero_l08_input_blocked != 0) {
            axis_dot_a = FastVecDot(s2B0, g_hero_state.ent + 0xE0);
            FastVecScale(tv, g_hero_state.ent + 0xE0, axis_dot_a);
            FastVecSub(s2B0, s2B0, tv);
        } else {
            *(int *)&s2B0[2] = 0;
        }
        vec_scale_to_length(s2B0, s2B0, 1.0f);
        s2B0[3] = 5627.925f;
        make_hit_descriptor(&hb.a.r, moby, 0x210000, s2B0, (&g_item_stage_records[g_item_slot_to_record.cur])->f70);
        hb.a.r.kind = 5;
        hb.a.r.flag = 3;
        hb.a.r.tag = moby->tag;
        cooldown_a = 5;
        QueueMobyImpact(tether->lockA, &hb.a.r);
        ainfo = moby_get_private_value_0(tether->lockA);
        if (ainfo != 0) {
            if (((short *)ainfo)[2] == 1)
                cooldown_a = 1;
        }
        {
            short result = cooldown_a;
            tether->u.s.h44 = result;
        }
    }
    if (tether->lockB != 0 && (tether->u.q & 0xFFFF0000FFFF0000UL) == 0) {
        FastVecSub(s2B0, tether->lockB->pos, g_hero_position_vec);
        if (g_hero_l08_input_blocked != 0) {
            axis_dot_b = FastVecDot(s2B0, g_hero_state.ent + 0xE0);
            FastVecScale(hb.q, g_hero_state.ent + 0xE0, axis_dot_b);
            FastVecSub(s2B0, s2B0, hb.q);
        } else {
            *(int *)&s2B0[2] = 0;
        }
        vec_scale_to_length(s2B0, s2B0, 1.0f);
        s2B0[3] = 5627.925f;
        make_hit_descriptor(&hb.b.r, moby, 0x210000, s2B0, (&g_item_stage_records[g_item_slot_to_record.cur])->f70);
        hb.b.r.kind = 5;
        hb.b.r.flag = 3;
        hb.b.r.tag = moby->tag;
        cooldown_b = 5;
        QueueMobyImpact(tether->lockB, &hb.b.r);
        binfo = moby_get_private_value_0(tether->lockB);
        if (binfo != 0) {
            if (((short *)binfo)[2] == 1)
                cooldown_b = 1;
        }
        {
            short result = cooldown_b;
            tether->u.s.h46 = result;
        }
    }
    /* Four spark branches: two from the start of the rope and two from its end. Each is rebuilt
       when its timer runs out and jittered otherwise. */
    for (k = 0; k < 4; k++) {
        if (k < 2) {
            {
                float *from = tether->start;
                qcopy(hb.q, from);
            }
            branch_length = 0.4f;
        } else {
            qcopy(hb.q, tether->end);
            branch_length = 0.5f;
        }
        if (FastDecTimer(&g_tether_l08_segment_timers[k]) != 0) {
            g_tether_l08_segment_timers[k] = g_tether_segment_resets[k];
            g_tether_l08_segment_fades[k] = 0;
            angle0 = math_random_signed_float_range(0.52359885f, 1.0471977f);
            angle1 = math_random_float_range(-1.0471977f, 0.17453295f);
            FastVecScale(s2B0, rope_dir, branch_length);
            math_apply_axis_rotation_to_quat(s2B0, s2B0, g_tether_axis_vectors, angle1);
            math_apply_axis_rotation_to_quat(s2B0, s2B0, g_tether_axis_vectors + 0x10, angle0);
            qcopy(&g_tether_l08_rope_nodes[k].v[0], hb.q);
            side_sign = 1.0f;
            FastVecAdd(&g_tether_l08_rope_nodes[k].v[1], hb.q, s2B0);
            for (j1 = 2; j1 < 5; j1++) {
                FastVecSub(hb.q + 4, &g_tether_rope_headers[k].p[j1 - 1], g_hero_position_vec);
                kf = math_random_float_range(0.17453295f, 0.9599312f) * side_sign;
                side_sign = -side_sign;
                math_apply_axis_rotation_to_quat(s2B0, s2B0, hb.q + 4, kf);
                FastVecAdd(g_tether_l08_rope_nodes[k].v + j1, &g_tether_rope_headers[k].p[j1 - 1], s2B0);
            }
        } else {
            for (j2 = 1; j2 < 5; j2++) {
                jitter = tmp[j2];
                FastVecSub(jitter, g_tether_l08_rope_nodes[k].v + j2, &g_tether_rope_headers[k].p[j2 - 1]);
                jitter[0] = jitter[0] + math_random_signed_float_range(0.0f, 0.1f);
                jitter[1] = jitter[1] + math_random_signed_float_range(0.0f, 0.1f);
                jitter[2] = jitter[2] + math_random_signed_float_range(0.0f, 0.1f);
            }
            qcopy(&g_tether_l08_rope_nodes[k].v[0], hb.q);
            for (j2 = 1; j2 < 5; j2++)
                FastVecAdd(g_tether_l08_rope_nodes[k].v + j2, &g_tether_rope_headers[k].p[j2 - 1], tmp[j2]);
            {
                int x = g_tether_l08_segment_x[k];
                int y = g_tether_l08_segment_timers[k];
                if (x < y)
                    x = y - x;
                else
                    x = x - y;
                kf = IntToFloat(x);
                kf = kf / IntToFloat(0xF);
            }
            {
                fade = FloatToInt((1.0f - kf) * 32.0f);
                g_tether_l08_segment_fades[k] = fade;
            }
        }
    }
    {
        angle0 = math_random_signed_float_range(0.52359885f, 1.0471977f);
        angle1 = math_random_float_range(-0.52359885f, 1.0471977f);
        FastVecScale(s2B0, rope_dir, g_tether_rope_vec_scale);
        math_apply_axis_rotation_to_quat(s2B0, s2B0, g_tether_axis_vectors, angle1);
        math_apply_axis_rotation_to_quat(s2B0, s2B0, g_tether_axis_vectors + 0x10, angle0);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        spot_size = math_random_float_range(0.2f, 0.6f);
        part_spawn_ground_effect(tether, 0xF, spot_size * 0.3f, spot_size, g_tether_rope_effect_color | 0x7F000000, 0, spin, s2B0, 1, 0.0f);
        spin = -spin;
        part_spawn_ground_effect(tether, 0xF, spot_size * 0.15f, spot_size * 0.5f, 0x307F7F7F, 0, spin, s2B0, 1, 0.0f);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        spot_size = math_random_float_range(0.15f, 3.0f);
        part_spawn_ground_effect(tether->end, 0xC, spot_size * 0.1f, spot_size, g_tether_rope_effect_color | 0x7F000000, 0, spin, g_str_effect_name, 1, 0.0f);
    }
}

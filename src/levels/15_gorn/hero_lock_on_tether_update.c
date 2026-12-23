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
    float start_pos[4];                 /* 0x00 */
    float end_pos[4];                   /* 0x10 */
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
extern Slot g_item_l15_slot_table[];
extern Cam g_hero_state;
extern char g_tether_axis_vectors[];
extern int g_tether_l15_active;
extern float g_tether_ground_effect_vec[] MACRO_ADDR;
extern int g_tether_l15_timer;
extern short g_tether_l15_countdown_table[] MACRO_ADDR;
extern short g_tether_l15_fade_table[] MACRO_ADDR;
extern short g_tether_countdown_reload_table[] MACRO_ADDR;
extern short g_tether_l15_x_table[] MACRO_ADDR;
extern float g_hero_l15_state_floats[];
extern char g_camera_l15_position[];
/* The collision query's result: what the segment hit, and where. */
typedef struct HitResult {
    Tgt *hit;                           /* 0x0 */
    int pad;
    float pos[4];                       /* 0x8 */
} HitResult;
extern HitResult g_line_hit_result;
extern Tgt *g_target_l15_list[];
extern float g_tether_collision_start_table[][4], g_tether_segment_delta_table[][4];
extern Vec g_tether_point_table[2][20];
extern V4 g_tether_l15_end_point;
extern float g_tether_l15_height_table[];
extern Vec g_tether_l15_offset_table[];
extern float g_tether_new_height_table[];
typedef struct { V4 v[5]; } Node5;
typedef struct { V4 hdr; V4 p[4]; } Hdr5;
extern Hdr5 g_tether_header_table[];
extern Node5 g_tether_l15_node_table[];

extern float g_tether_l15_reach_distance __attribute__((sda));
extern float g_tether_angle_limit_a __attribute__((sda));
extern float g_tether_angle_limit_b __attribute__((sda));
extern float g_tether_wave_a_spacing __attribute__((sda));
extern float g_tether_l15_wave_amp_start __attribute__((sda));
extern float g_tether_l15_wave_amp_end __attribute__((sda));
extern float g_tether_l15_wave_a_phase __attribute__((sda));
extern float g_tether_l15_wave_a_speed __attribute__((sda));
extern float g_tether_l15_spiral_phase __attribute__((sda));
extern float g_tether_l15_spiral_speed __attribute__((sda));
extern float g_tether_l15_spiral_spacing __attribute__((sda));
extern float g_tether_wave_b_amp __attribute__((sda));
extern float g_tether_l15_radial_scale __attribute__((sda));
extern float g_tether_l15_wave_b_phase __attribute__((sda));
extern float g_tether_l15_wave_b_speed __attribute__((sda));
extern float g_tether_wave_b_spacing __attribute__((sda));
extern float g_tether_l15_jitter_min __attribute__((sda));
extern float g_tether_l15_jitter_max __attribute__((sda));
extern float g_tether_pull_scale __attribute__((sda));
extern float g_tether_l15_score_weight __attribute__((sda));
extern int g_tether_l15_color __attribute__((sda));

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

/* Updates the lock-on tether: picks the best one or two targets in front of the player,
   swings a 20-point rope from the hand to them, and spawns the glow and sparks. */
void hero_l15_lock_on_tether_update(Moby *moby)
{
    int locked = g_item_l15_slot_table[g_item_slot_to_record.cur].on != 0;
    float reach = g_tether_l15_reach_distance * 0.05f;
    Rope *tether = moby->rope;
    float aim_point_a[4] __attribute__((aligned(16)));
    float aim_point_b[4] __attribute__((aligned(16)));
    float work_vec[4] __attribute__((aligned(16)));
    Hit rope_hit __attribute__((aligned(16)));
    float pull_dir[4] __attribute__((aligned(16)));
    float segment_vec[4] __attribute__((aligned(16)));
    float blended_segment[4] __attribute__((aligned(16)));
    float link_step[4] __attribute__((aligned(16)));
    float spiral_offset[4] __attribute__((aligned(16)));
    Tgt *held_targets[128];
    float scratch[4] __attribute__((aligned(16)));
    union {
        float q[16];
        struct { Hit r; } b;
        struct { float pad[4]; Hit r; } a;
    } bolt_work __attribute__((aligned(16)));
    float jittered_deltas[5][4] __attribute__((aligned(16)));
    Tgt *best = 0, *second = 0;
    int line_hit, held_count;
    float bestScore = 0.0f, secondScore = 0.0f;
    float len;
    float angle0, angle1;
    int held_index;
    Tgt *target;
    int target_index;
    float dist, heading_diff, facing_diff, forward_dot, flat_length, score, proj, heading_score, distance_score;
    float first_target_dist;
    float *info_a, *info_b;
    Tgt *target_a, *target_b;
    float length, blend;
    float amp, height, angle, old, cd;
    int fa2;
    Tgt *hit_moby;
    float *hit_info;
    float *tv, axis_dot_a, *lock_info_a;
    int hit_delay_a;
    float axis_dot_b, *lock_info_b;
    int hit_delay_b;
    float bolt_length, bend_angle, bend_sign;
    int bolt_point, jitter_point;
    float *point_delta;
    int spin;
    float glow_size, cd2;
    Vec *prev;
    float proj2, view_length;
    /* Declared here, not in its block: k's pseudo number sets the bucket of k + 1 in the
       gcse hash, which orders the spill slots at 0x394 and 0x398. */
    short fade;
    int k;

    g_tether_l15_wave_a_phase = FastAddRotations(g_tether_l15_wave_a_phase, g_tether_l15_wave_a_speed);
    g_tether_l15_spiral_phase = fast_subtract_rotations(g_tether_l15_spiral_phase, g_tether_l15_spiral_speed);
    g_tether_l15_wave_b_phase = FastAddRotations(g_tether_l15_wave_b_phase, g_tether_l15_wave_b_speed);

    if (tether->lockA == 0 || (locked && tether->lockB == 0)) {
        if (tether->lockB != 0) {
            tether->lockA = tether->lockB;
            tether->u.s.h40 = tether->u.s.h42;
            tether->lockB = 0;
            tether->u.s.h42 = 0;
        } else {
            target_index = 0;
            for (target = g_target_l15_list[0]; target != 0; target = g_target_l15_list[++target_index]) {
                if (target != tether->lockA && target != tether->lockB) {
                    if (target != 0 && target->cls != 0 && target->cls->id == 5) {
                        if (target->kind != 0xFE) {
                        if (target->kind != 0xFD) {
                            if (moby_get_private_value_0(target) != 0) {
                                FastVecSub(aim_point_a, target->pos, tether);
                                if (g_tether_l15_active != 0) {
                                    proj = FastVecDot(aim_point_a, g_hero_state.ent + 0xE0);
                                    FastVecScale(aim_point_b, g_hero_state.ent + 0xE0, proj);
                                    FastVecSub(work_vec, aim_point_a, aim_point_b);
                                    dist = FastVecLength(work_vec);
                                } else {
                                    dist = vec_length_xy(aim_point_a);
                                }
                                if (!(g_tether_l15_reach_distance < dist)) {
                                    heading_diff = FastDiffRots(g_hero_l15_state_floats[0x158 / 4], mat_fast_helper_a(target->pos[0] - g_hero_l15_state_floats[0x140 / 4], target->pos[1] - g_hero_l15_state_floats[0x144 / 4]));
                                    if (!(g_tether_angle_limit_b < heading_diff)) {
                                        /* Dead on every path, but retail keeps it: the zero is reused by the
                                           `flat_length` test below ($f21, c.eq.s). */
                                        facing_diff = 0.0f;
                                        if (g_tether_l15_active != 0) {
                                            FastVecSub(aim_point_b, target->pos, &g_hero_state.x);
                                            proj2 = FastVecDot(aim_point_b, g_hero_state.ent + 0xE0);
                                            FastVecScale(work_vec, g_hero_state.ent + 0xE0, proj2);
                                            FastVecSub(aim_point_b, aim_point_b, work_vec);
                                            forward_dot = FastVecDot(aim_point_b, g_hero_state.ent + 0xC0);
                                            flat_length = FastVecLength(aim_point_b);
                                            if (flat_length == 0.0f)
                                                continue;
                                            facing_diff = 1.5707964f - math_fast_angle_helper(forward_dot / flat_length);
                                        } else {
                                            facing_diff = FastDiffRots(mat_fast_helper_a(target->pos[0] - g_hero_state.x, target->pos[1] - g_hero_state.y), g_hero_state.f98);
                                        }
                                            if (!(g_tether_angle_limit_a < facing_diff)) {
                                                heading_score = (g_tether_angle_limit_b - heading_diff) / g_tether_angle_limit_b;
                                                distance_score = (g_tether_l15_reach_distance - dist) / g_tether_l15_reach_distance;
                                                score = heading_score * g_tether_l15_score_weight + distance_score;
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
            if (math_fast_float_d(&g_tether_l15_timer) != 0)
                g_tether_l15_timer = 0xA;
        }
    }
    if (second != 0 && locked) {
        first_target_dist = fast_vec_dist(tether, best->pos);
        if (first_target_dist < g_tether_l15_reach_distance && first_target_dist + fast_vec_dist(best->pos, second->pos) < g_tether_l15_reach_distance) {
            tether->u.s.h42 = 0;
            tether->lockB = second;
        }
    }
    len = 0.0f;
    if (tether->lockA != 0) {
        info_a = moby_get_private_value_0(tether->lockA);
        target_a = tether->lockA;
        qcopy(aim_point_a, target_a->pos);
        FastVecScale(aim_point_b, (char *)target_a + 0xE0, info_a[4]);
        FastVecAdd(aim_point_a, aim_point_a, aim_point_b);
        len = fast_vec_dist(tether, aim_point_a);
        reach = len * 0.05f;
    }
    if (tether->lockB != 0) {
        info_b = moby_get_private_value_0(tether->lockB);
        target_b = tether->lockB;
        qcopy(aim_point_b, target_b->pos);
        FastVecScale(work_vec, (char *)target_b + 0xE0, info_b[4]);
        FastVecAdd(aim_point_b, aim_point_b, work_vec);
        reach = (fast_vec_dist(aim_point_a, aim_point_b) + len) * 0.05f;
    }
    if (locked)
        g_tether_l15_color = 0x207F20;
    else
        g_tether_l15_color = 0x7F2020;
    vec_clear_128(work_vec);
    make_hit_descriptor(&rope_hit, moby, 0x210000, work_vec, (&g_item_l15_slot_table[g_item_slot_to_record.cur])->f70);
    rope_hit.kind = 5;
    rope_hit.flag = 1;
    rope_hit.tag = moby->tag;
    tether->count = 0x14;
    coll_process_hit(tether, 0x10, g_hero_state.ent, &rope_hit, 0.3f);
    FastVecSub(pull_dir, tether->end_pos, tether);
    vec_scale_to_length(pull_dir, pull_dir, 1.0f);
    if (tether->lockA != 0 || tether->lockB != 0) {
        FastVecCross(segment_vec, pull_dir, (char *)&g_hero_state + 0x2C0);
        math_apply_axis_rotation_to_quat(pull_dir, pull_dir, segment_vec, 0.17453295f);
    }
    line_hit = 0;
    FastVecScale(link_step, pull_dir, reach);
    held_count = 0;
    /* These named pointers, and the short locals below, are live but also steer: each adds
       insns that exist at gcse and die later (asm operands keep the copy; the sign extension
       dies at combine). gcse's hash needs 677 buckets, max_cuid >= 1352, for retail's spill
       slots. See F4 in docs/contributing/matching-blockers.md. */
    {
        float *anchor = tether->start_pos;
        qcopy(&g_tether_point_table[0][0], anchor);
    }
    {
        float *anchor = tether->start_pos;
        qcopy(&g_tether_point_table[1][0], anchor);
    }
    {
    int i;
    for (i = 1; i < 20; i++) {
        amp = g_tether_l15_wave_amp_start + (g_tether_l15_wave_amp_end - g_tether_l15_wave_amp_start) * (IntToFloat(i) * 0.05f);
        height = amp * math_fast_sin_or_cos_b(math_wrap_angle_to_pi(g_tether_l15_wave_a_phase + (float)i * g_tether_wave_a_spacing));
        height += math_random_signed_float_range(g_tether_l15_jitter_min, g_tether_l15_jitter_max);
        old = g_tether_l15_height_table[i];
        g_tether_l15_height_table[i] = height;
        g_tether_point_table[0][i].f[2] = g_tether_point_table[0][i].f[2] - old;
        vec_transform_or_copy(&g_tether_point_table[0][i], &g_tether_point_table[0][i]);
        FastVecSub(segment_vec, &g_tether_point_table[0][i], g_tether_segment_delta_table[i]);
        lerp_vector(blended_segment, segment_vec, link_step, 0.85f);
        {
            float cm = FastVecLength(blended_segment);
            if (cm == 0.0f) {
                prev = &g_tether_point_table[0][i - 1];
                qcopy(&g_tether_point_table[0][i], prev);
            } else {
                FastVecScale(blended_segment, blended_segment, reach / cm);
                FastVecAdd(&g_tether_point_table[0][i], g_tether_segment_delta_table[i], blended_segment);
                qcopy(link_step, blended_segment);
            }
        }
        g_tether_point_table[0][i].f[2] = g_tether_point_table[0][i].f[2] + height;
        FastVecSub(segment_vec, &g_tether_point_table[0][i], g_tether_segment_delta_table[i]);
        if (tether->lockA != 0) {
            if (!locked || tether->lockB == 0) {
                FastVecSub(scratch, aim_point_a, &g_tether_point_table[0][i]);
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
                    lerp_vector(link_step, link_step, scratch, blend);
                }
            } else {
                if (i >= 10)
                    FastVecSub(scratch, aim_point_b, &g_tether_point_table[0][i]);
                else
                    FastVecSub(scratch, aim_point_a, &g_tether_point_table[0][i]);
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
                    lerp_vector(link_step, link_step, scratch, blend);
                }
            }
        }
        if (i < 10) {
            angle = math_wrap_angle_to_pi(g_tether_l15_spiral_phase + (float)i * g_tether_l15_spiral_spacing);
            amp = g_tether_wave_b_amp * math_fast_sin_or_cos_b(math_wrap_angle_to_pi(g_tether_l15_wave_b_phase + (float)i * g_tether_wave_b_spacing));
            qcopy(&g_tether_point_table[1][i], &g_tether_point_table[0][i]);
            height = amp * math_fast_sin_or_cos_b(angle) + math_random_signed_float_range(0.0f, 0.1f);
            g_tether_new_height_table[i] = height;
            g_tether_point_table[1][i].f[2] = g_tether_point_table[1][i].f[2] + height;
            {
                float bearing = FastAddRotations(mat_fast_helper_a(segment_vec[0], segment_vec[1]), 1.5707965f);
                {
                    float radial = g_tether_l15_radial_scale * math_fast_sin_or_cos_a(angle);
                    spiral_offset[0] = math_fast_sin_or_cos_a(bearing) * radial;
                    spiral_offset[1] = math_fast_sin_or_cos_b(bearing) * radial;
                    spiral_offset[2] = 0.0f;
                    qcopy_nc(&g_tether_l15_offset_table[i], spiral_offset);
                }
            }
            FastVecAdd(&g_tether_point_table[1][i], &g_tether_point_table[1][i], spiral_offset);
        } else {
            fa2 = 0x15 - i;
            qcopy(&g_tether_point_table[1][i], &g_tether_point_table[0][i]);
            g_tether_point_table[1][i].f[2] = g_tether_point_table[1][i].f[2] + g_tether_new_height_table[fa2];
            FastVecAdd(&g_tether_point_table[1][i], &g_tether_point_table[1][i], &g_tether_l15_offset_table[fa2]);
            qcopy(spiral_offset, &g_tether_l15_offset_table[i]);
        }
        if (i >= 2 && (i == 0x13 || !(i & 1))) {
            FastVecSub(work_vec, &g_tether_point_table[0][i], g_camera_l15_position);
            if (g_tether_l15_active != 0) {
                float cpj = FastVecDot(work_vec, g_hero_state.ent + 0xE0);
                {
                    char *ax = g_hero_state.ent + 0xE0;
                    FastVecScale(scratch, ax, cpj);
                    FastVecSub(work_vec, work_vec, scratch);
                }
            } else {
                *(int *)&work_vec[2] = 0;
            }
            view_length = FastVecLength(work_vec);
            if (view_length == 0.0f)
                work_vec[2] = 1.0f;
            else
                FastVecScale(work_vec, work_vec, 1.0f / view_length);
            work_vec[3] = 5627.925f;
            qcopy(&rope_hit, work_vec);
            line_hit = CollLine(g_tether_collision_start_table[i], &g_tether_point_table[0][i], 0x10, moby, 0);
            if (line_hit != 0) {
                hit_moby = g_line_hit_result.hit;
                if (hit_moby != 0) {
                    hit_info = moby_get_private_value_0(hit_moby);
                    if (hit_info == 0) {
                        QueueMobyImpact(hit_moby, &rope_hit);
                    } else if (hit_moby->cls == 0 || hit_moby->cls->id != 5) {
                        QueueMobyImpact(hit_moby, &rope_hit);
                    } else {
                        line_hit = 0;
                        held_targets[held_count++] = hit_moby;
                        hit_moby->f98 = 0;
                    }
                }
                if (line_hit != 0) {
                    qcopy(&g_tether_point_table[0][i], g_line_hit_result.pos);
                    {
                        short last = i;
                        tether->count = last;
                    }
                    qcopy(tether->end_pos, g_line_hit_result.pos);
                    if (g_line_hit_result.hit == 0) {
                        tether->lockA = 0;
                        tether->u.s.h40 = 0;
                    }
                    break;
                }
            }
        }
    }
    }
    /* Targets the rope passed through had f98 cleared during the line tests; restore it from
       their class. */
    for (held_index = 0; held_index < held_count; held_index++)
        held_targets[held_index]->f98 = held_targets[held_index]->cls->f10;
    if (line_hit == 0)
        qcopy(tether->end_pos, &g_tether_l15_end_point);
    if (tether->lockA != 0 && (tether->u.q & 0x0000FFFF0000FFFFUL) == 0) {
        tv = bolt_work.q;
        FastVecSub(scratch, tether->lockA->pos, g_camera_l15_position);
        if (g_tether_l15_active != 0) {
            axis_dot_a = FastVecDot(scratch, g_hero_state.ent + 0xE0);
            FastVecScale(tv, g_hero_state.ent + 0xE0, axis_dot_a);
            FastVecSub(scratch, scratch, tv);
        } else {
            *(int *)&scratch[2] = 0;
        }
        vec_scale_to_length(scratch, scratch, 1.0f);
        scratch[3] = 5627.925f;
        make_hit_descriptor(&bolt_work.a.r, moby, 0x210000, scratch, (&g_item_l15_slot_table[g_item_slot_to_record.cur])->f70);
        bolt_work.a.r.kind = 5;
        bolt_work.a.r.flag = 3;
        bolt_work.a.r.tag = moby->tag;
        hit_delay_a = 5;
        QueueMobyImpact(tether->lockA, &bolt_work.a.r);
        lock_info_a = moby_get_private_value_0(tether->lockA);
        if (lock_info_a != 0) {
            if (((short *)lock_info_a)[2] == 1)
                hit_delay_a = 1;
        }
        {
            short result = hit_delay_a;
            tether->u.s.h44 = result;
        }
    }
    if (tether->lockB != 0 && (tether->u.q & 0xFFFF0000FFFF0000UL) == 0) {
        FastVecSub(scratch, tether->lockB->pos, g_camera_l15_position);
        if (g_tether_l15_active != 0) {
            axis_dot_b = FastVecDot(scratch, g_hero_state.ent + 0xE0);
            FastVecScale(bolt_work.q, g_hero_state.ent + 0xE0, axis_dot_b);
            FastVecSub(scratch, scratch, bolt_work.q);
        } else {
            *(int *)&scratch[2] = 0;
        }
        vec_scale_to_length(scratch, scratch, 1.0f);
        scratch[3] = 5627.925f;
        make_hit_descriptor(&bolt_work.b.r, moby, 0x210000, scratch, (&g_item_l15_slot_table[g_item_slot_to_record.cur])->f70);
        bolt_work.b.r.kind = 5;
        bolt_work.b.r.flag = 3;
        bolt_work.b.r.tag = moby->tag;
        hit_delay_b = 5;
        QueueMobyImpact(tether->lockB, &bolt_work.b.r);
        lock_info_b = moby_get_private_value_0(tether->lockB);
        if (lock_info_b != 0) {
            if (((short *)lock_info_b)[2] == 1)
                hit_delay_b = 1;
        }
        {
            short result = hit_delay_b;
            tether->u.s.h46 = result;
        }
    }
    /* Four five-point lightning bolts: two start at the hand, two at the rope's end. */
    for (k = 0; k < 4; k++) {
        if (k < 2) {
            {
                float *from = tether->start_pos;
                qcopy(bolt_work.q, from);
            }
            bolt_length = 0.4f;
        } else {
            qcopy(bolt_work.q, tether->end_pos);
            bolt_length = 0.5f;
        }
        if (FastDecTimer(&g_tether_l15_countdown_table[k]) != 0) {
            g_tether_l15_countdown_table[k] = g_tether_countdown_reload_table[k];
            g_tether_l15_fade_table[k] = 0;
            angle0 = math_random_signed_float_range(0.52359885f, 1.0471977f);
            angle1 = math_random_float_range(-1.0471977f, 0.17453295f);
            FastVecScale(scratch, pull_dir, bolt_length);
            math_apply_axis_rotation_to_quat(scratch, scratch, g_tether_axis_vectors, angle1);
            math_apply_axis_rotation_to_quat(scratch, scratch, g_tether_axis_vectors + 0x10, angle0);
            qcopy(&g_tether_l15_node_table[k].v[0], bolt_work.q);
            bend_sign = 1.0f;
            FastVecAdd(&g_tether_l15_node_table[k].v[1], bolt_work.q, scratch);
            for (bolt_point = 2; bolt_point < 5; bolt_point++) {
                FastVecSub(bolt_work.q + 4, &g_tether_header_table[k].p[bolt_point - 1], g_camera_l15_position);
                bend_angle = math_random_float_range(0.17453295f, 0.9599312f) * bend_sign;
                bend_sign = -bend_sign;
                math_apply_axis_rotation_to_quat(scratch, scratch, bolt_work.q + 4, bend_angle);
                FastVecAdd(g_tether_l15_node_table[k].v + bolt_point, &g_tether_header_table[k].p[bolt_point - 1], scratch);
            }
        } else {
            for (jitter_point = 1; jitter_point < 5; jitter_point++) {
                point_delta = jittered_deltas[jitter_point];
                FastVecSub(point_delta, g_tether_l15_node_table[k].v + jitter_point, &g_tether_header_table[k].p[jitter_point - 1]);
                point_delta[0] = point_delta[0] + math_random_signed_float_range(0.0f, 0.1f);
                point_delta[1] = point_delta[1] + math_random_signed_float_range(0.0f, 0.1f);
                point_delta[2] = point_delta[2] + math_random_signed_float_range(0.0f, 0.1f);
            }
            qcopy(&g_tether_l15_node_table[k].v[0], bolt_work.q);
            for (jitter_point = 1; jitter_point < 5; jitter_point++)
                FastVecAdd(g_tether_l15_node_table[k].v + jitter_point, &g_tether_header_table[k].p[jitter_point - 1], jittered_deltas[jitter_point]);
            {
                int x = g_tether_l15_x_table[k];
                int y = g_tether_l15_countdown_table[k];
                if (x < y)
                    x = y - x;
                else
                    x = x - y;
                bend_angle = IntToFloat(x);
                bend_angle = bend_angle / IntToFloat(0xF);
            }
            {
                fade = FloatToInt((1.0f - bend_angle) * 32.0f);
                g_tether_l15_fade_table[k] = fade;
            }
        }
    }
    {
        angle0 = math_random_signed_float_range(0.52359885f, 1.0471977f);
        angle1 = math_random_float_range(-0.52359885f, 1.0471977f);
        FastVecScale(scratch, pull_dir, g_tether_pull_scale);
        math_apply_axis_rotation_to_quat(scratch, scratch, g_tether_axis_vectors, angle1);
        math_apply_axis_rotation_to_quat(scratch, scratch, g_tether_axis_vectors + 0x10, angle0);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        glow_size = math_random_float_range(0.2f, 0.6f);
        part_spawn_ground_effect(tether, 0xF, glow_size * 0.3f, glow_size, g_tether_l15_color | 0x7F000000, 0, spin, scratch, 1, 0.0f);
        spin = -spin;
        part_spawn_ground_effect(tether, 0xF, glow_size * 0.15f, glow_size * 0.5f, 0x307F7F7F, 0, spin, scratch, 1, 0.0f);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        glow_size = math_random_float_range(0.15f, 3.0f);
        part_spawn_ground_effect(tether->end_pos, 0xC, glow_size * 0.1f, glow_size, g_tether_l15_color | 0x7F000000, 0, spin, g_tether_ground_effect_vec, 1, 0.0f);
    }
}

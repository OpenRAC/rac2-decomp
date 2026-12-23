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
extern Slot g_item_l04_record_table[];
extern Cam g_hero_state;
extern char g_tether_axis_vectors[];
extern int g_hero_l04_lock_flag_a;
extern float g_effect_default_params[] MACRO_ADDR;
extern int g_tether_l04_lock_timer;
extern short g_tether_l04_timer_table[] MACRO_ADDR;
extern short g_tether_l04_fade_table[] MACRO_ADDR;
extern short g_tether_timer_reload_table[] MACRO_ADDR;
extern short g_tether_l04_x_table[] MACRO_ADDR;
extern float g_hero_l04_state[];
extern char g_tether_zero_vec[];
/* The collision query's result: what the segment hit, and where. */
typedef struct HitResult {
    Tgt *hit;                           /* 0x0 */
    int pad;
    float pos[4];                       /* 0x8 */
} HitResult;
extern HitResult g_tether_l04_hit_result;
extern Tgt *g_moby_list[];
extern float g_tether_l04_ray_origins[][4], g_tether_l04_ray_deltas[][4];
extern Vec g_tether_l04_points[2][20];
extern V4 g_tether_l04_end_point;
extern float g_tether_l04_old_heights[];
extern Vec g_tether_l04_offsets[];
extern float g_tether_l04_heights[];
typedef struct { V4 v[5]; } Node5;
typedef struct { V4 hdr; V4 p[4]; } Hdr5;
extern Hdr5 g_tether_l04_segment_headers[];
extern Node5 g_tether_l04_nodes[];

extern float g_tether_lock_reach __attribute__((sda));
extern float g_tether_lock_second_limit __attribute__((sda));
extern float g_tether_lock_angle_limit __attribute__((sda));
extern float g_tether_l04_wave_phase_step __attribute__((sda));
extern float g_tether_l04_wave_amp_start __attribute__((sda));
extern float g_tether_l04_wave_amp_end __attribute__((sda));
extern float g_tether_l04_wave_phase __attribute__((sda));
extern float g_tether_l04_wave_phase_speed __attribute__((sda));
extern float g_tether_l04_spiral_phase __attribute__((sda));
extern float g_tether_l04_spiral_phase_speed __attribute__((sda));
extern float g_tether_l04_spiral_phase_step __attribute__((sda));
extern float g_tether_l04_spiral_amp __attribute__((sda));
extern float g_tether_l04_spiral_radius __attribute__((sda));
extern float g_tether_l04_amp_phase __attribute__((sda));
extern float g_tether_l04_amp_phase_speed __attribute__((sda));
extern float g_tether_amp_phase_step __attribute__((sda));
extern float g_tether_l04_jitter_min __attribute__((sda));
extern float g_tether_l04_jitter_max __attribute__((sda));
extern float g_tether_l04_vec_scale __attribute__((sda));
extern float g_tether_l04_angle_score_weight __attribute__((sda));
extern int g_tether_l04_ground_color __attribute__((sda));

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

/* Updates the lock-on tether, a chain of twenty points from the player's hand to up to two locked targets. It picks the targets, makes the chain wave and draws its glow spots and sparks. */
void tether_l04_update_lock_on(Moby *self)
{
    int locked = g_item_l04_record_table[g_item_slot_to_record.cur].on != 0;
    float reach = g_tether_lock_reach * 0.05f;
    Rope *tether = self->rope;
    float point_a[4] __attribute__((aligned(16)));
    float point_b[4] __attribute__((aligned(16)));
    float point_c[4] __attribute__((aligned(16)));
    Hit hit_record __attribute__((aligned(16)));
    float direction[4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    float step[4] __attribute__((aligned(16)));
    float pull[4] __attribute__((aligned(16)));
    float side_shift[4] __attribute__((aligned(16)));
    Tgt *held[128];
    float scratch[4] __attribute__((aligned(16)));
    union {
        float q[16];
        struct { Hit r; } b;
        struct { float pad[4]; Hit r; } a;
    } hit_buf __attribute__((aligned(16)));
    float jitter[5][4] __attribute__((aligned(16)));
    Tgt *best = 0, *second = 0;
    int line_hit, held_count;
    float bestScore = 0.0f, secondScore = 0.0f;
    float first_length;
    float angle0, angle1;
    int n;
    Tgt *candidate;
    int scan_index;
    float dist, angle_error, facing_error, forward_dot, flat_length, score, axis_dot, angle_closeness, distance_closeness;
    float first_distance;
    float *lock_data_a, *lock_data_b;
    Tgt *target_a, *target_b;
    float length, blend;
    float amp, height, angle, old_height, segments_left;
    int mirror_index;
    Tgt *hit_target;
    float *hit_info;
    float *axis_part, lock_a_axis_dot, *hit_data_a;
    int hit_delay_a;
    float lock_b_axis_dot, *hit_data_b;
    int hit_delay_b;
    float bolt_length, kf, bend_sign;
    int j1, j2;
    float *jitter_point;
    int spin;
    float spark_size, tip_segments_left;
    Vec *prev;
    float hero_axis_dot, point_length;
    /* Declared here, not in its block: k's pseudo number sets the bucket of k + 1 in the
       gcse hash, which orders the spill slots at 0x394 and 0x398. */
    short fade;
    int k;

    g_tether_l04_wave_phase = FastAddRotations(g_tether_l04_wave_phase, g_tether_l04_wave_phase_speed);
    g_tether_l04_spiral_phase = fast_subtract_rotations(g_tether_l04_spiral_phase, g_tether_l04_spiral_phase_speed);
    g_tether_l04_amp_phase = FastAddRotations(g_tether_l04_amp_phase, g_tether_l04_amp_phase_speed);

    if (tether->lockA == 0 || (locked && tether->lockB == 0)) {
        if (tether->lockB != 0) {
            tether->lockA = tether->lockB;
            tether->u.s.h40 = tether->u.s.h42;
            tether->lockB = 0;
            tether->u.s.h42 = 0;
        } else {
            scan_index = 0;
            for (candidate = g_moby_list[0]; candidate != 0; candidate = g_moby_list[++scan_index]) {
                if (candidate != tether->lockA && candidate != tether->lockB) {
                    if (candidate != 0 && candidate->cls != 0 && candidate->cls->id == 5) {
                        if (candidate->kind != 0xFE) {
                        if (candidate->kind != 0xFD) {
                            if (moby_get_private_value_0(candidate) != 0) {
                                FastVecSub(point_a, candidate->pos, tether);
                                if (g_hero_l04_lock_flag_a != 0) {
                                    axis_dot = FastVecDot(point_a, g_hero_state.ent + 0xE0);
                                    FastVecScale(point_b, g_hero_state.ent + 0xE0, axis_dot);
                                    FastVecSub(point_c, point_a, point_b);
                                    dist = FastVecLength(point_c);
                                } else {
                                    dist = vec_length_xy(point_a);
                                }
                                if (!(g_tether_lock_reach < dist)) {
                                    angle_error = FastDiffRots(g_hero_l04_state[0x158 / 4], mat_fast_helper_a(candidate->pos[0] - g_hero_l04_state[0x140 / 4], candidate->pos[1] - g_hero_l04_state[0x144 / 4]));
                                    if (!(g_tether_lock_angle_limit < angle_error)) {
                                        /* Dead on every path, but retail keeps it: the zero is reused by the
                                           `flat_length` test below ($f21, c.eq.s). */
                                        facing_error = 0.0f;
                                        if (g_hero_l04_lock_flag_a != 0) {
                                            FastVecSub(point_b, candidate->pos, &g_hero_state.x);
                                            hero_axis_dot = FastVecDot(point_b, g_hero_state.ent + 0xE0);
                                            FastVecScale(point_c, g_hero_state.ent + 0xE0, hero_axis_dot);
                                            FastVecSub(point_b, point_b, point_c);
                                            forward_dot = FastVecDot(point_b, g_hero_state.ent + 0xC0);
                                            flat_length = FastVecLength(point_b);
                                            if (flat_length == 0.0f)
                                                continue;
                                            facing_error = 1.5707964f - math_fast_angle_helper(forward_dot / flat_length);
                                        } else {
                                            facing_error = FastDiffRots(mat_fast_helper_a(candidate->pos[0] - g_hero_state.x, candidate->pos[1] - g_hero_state.y), g_hero_state.f98);
                                        }
                                            if (!(g_tether_lock_second_limit < facing_error)) {
                                                angle_closeness = (g_tether_lock_angle_limit - angle_error) / g_tether_lock_angle_limit;
                                                distance_closeness = (g_tether_lock_reach - dist) / g_tether_lock_reach;
                                                score = angle_closeness * g_tether_l04_angle_score_weight + distance_closeness;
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
            if (math_fast_float_d(&g_tether_l04_lock_timer) != 0)
                g_tether_l04_lock_timer = 0xA;
        }
    }
    if (second != 0 && locked) {
        first_distance = fast_vec_dist(tether, best->pos);
        if (first_distance < g_tether_lock_reach && first_distance + fast_vec_dist(best->pos, second->pos) < g_tether_lock_reach) {
            tether->u.s.h42 = 0;
            tether->lockB = second;
        }
    }
    first_length = 0.0f;
    if (tether->lockA != 0) {
        lock_data_a = moby_get_private_value_0(tether->lockA);
        target_a = tether->lockA;
        qcopy(point_a, target_a->pos);
        FastVecScale(point_b, (char *)target_a + 0xE0, lock_data_a[4]);
        FastVecAdd(point_a, point_a, point_b);
        first_length = fast_vec_dist(tether, point_a);
        reach = first_length * 0.05f;
    }
    if (tether->lockB != 0) {
        lock_data_b = moby_get_private_value_0(tether->lockB);
        target_b = tether->lockB;
        qcopy(point_b, target_b->pos);
        FastVecScale(point_c, (char *)target_b + 0xE0, lock_data_b[4]);
        FastVecAdd(point_b, point_b, point_c);
        reach = (fast_vec_dist(point_a, point_b) + first_length) * 0.05f;
    }
    if (locked)
        g_tether_l04_ground_color = 0x207F20;
    else
        g_tether_l04_ground_color = 0x7F2020;
    vec_clear_128(point_c);
    make_hit_descriptor(&hit_record, self, 0x210000, point_c, (&g_item_l04_record_table[g_item_slot_to_record.cur])->f70);
    hit_record.kind = 5;
    hit_record.flag = 1;
    hit_record.tag = self->tag;
    tether->count = 0x14;
    coll_process_hit(tether, 0x10, g_hero_state.ent, &hit_record, 0.3f);
    FastVecSub(direction, tether->b, tether);
    vec_scale_to_length(direction, direction, 1.0f);
    if (tether->lockA != 0 || tether->lockB != 0) {
        FastVecCross(offset, direction, (char *)&g_hero_state + 0x2C0);
        math_apply_axis_rotation_to_quat(direction, direction, offset, 0.17453295f);
    }
    line_hit = 0;
    FastVecScale(pull, direction, reach);
    held_count = 0;
    /* These named pointers, and the short locals below, are live but also steer: each adds
       insns that exist at gcse and die later (asm operands keep the copy; the sign extension
       dies at combine). gcse's hash needs 677 buckets, max_cuid >= 1352, for retail's spill
       slots. See F4 in docs/contributing/matching-blockers.md. */
    {
        float *anchor = tether->a;
        qcopy(&g_tether_l04_points[0][0], anchor);
    }
    {
        float *anchor = tether->a;
        qcopy(&g_tether_l04_points[1][0], anchor);
    }
    {
    int i;
    for (i = 1; i < 20; i++) {
        amp = g_tether_l04_wave_amp_start + (g_tether_l04_wave_amp_end - g_tether_l04_wave_amp_start) * (IntToFloat(i) * 0.05f);
        height = amp * math_fast_sin_or_cos_b(math_wrap_angle_to_pi(g_tether_l04_wave_phase + (float)i * g_tether_l04_wave_phase_step));
        height += math_random_signed_float_range(g_tether_l04_jitter_min, g_tether_l04_jitter_max);
        old_height = g_tether_l04_old_heights[i];
        g_tether_l04_old_heights[i] = height;
        g_tether_l04_points[0][i].f[2] = g_tether_l04_points[0][i].f[2] - old_height;
        vec_transform_or_copy(&g_tether_l04_points[0][i], &g_tether_l04_points[0][i]);
        FastVecSub(offset, &g_tether_l04_points[0][i], g_tether_l04_ray_deltas[i]);
        lerp_vector(step, offset, pull, 0.85f);
        {
            float step_length = FastVecLength(step);
            if (step_length == 0.0f) {
                prev = &g_tether_l04_points[0][i - 1];
                qcopy(&g_tether_l04_points[0][i], prev);
            } else {
                FastVecScale(step, step, reach / step_length);
                FastVecAdd(&g_tether_l04_points[0][i], g_tether_l04_ray_deltas[i], step);
                qcopy(pull, step);
            }
        }
        g_tether_l04_points[0][i].f[2] = g_tether_l04_points[0][i].f[2] + height;
        FastVecSub(offset, &g_tether_l04_points[0][i], g_tether_l04_ray_deltas[i]);
        if (tether->lockA != 0) {
            if (!locked || tether->lockB == 0) {
                FastVecSub(scratch, point_a, &g_tether_l04_points[0][i]);
                length = FastVecLength(scratch);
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
                    FastVecScale(scratch, scratch, reach / length);
                    lerp_vector(pull, pull, scratch, blend);
                }
            } else {
                if (i >= 10)
                    FastVecSub(scratch, point_b, &g_tether_l04_points[0][i]);
                else
                    FastVecSub(scratch, point_a, &g_tether_l04_points[0][i]);
                length = FastVecLength(scratch);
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
                        tip_segments_left = IntToFloat(0x13 - i);
                        reach = length / tip_segments_left;
                    } else {
                        blend = 0.2f;
                    }
                    FastVecScale(scratch, scratch, reach / length);
                    lerp_vector(pull, pull, scratch, blend);
                }
            }
        }
        if (i < 10) {
            angle = math_wrap_angle_to_pi(g_tether_l04_spiral_phase + (float)i * g_tether_l04_spiral_phase_step);
            amp = g_tether_l04_spiral_amp * math_fast_sin_or_cos_b(math_wrap_angle_to_pi(g_tether_l04_amp_phase + (float)i * g_tether_amp_phase_step));
            qcopy(&g_tether_l04_points[1][i], &g_tether_l04_points[0][i]);
            height = amp * math_fast_sin_or_cos_b(angle) + math_random_signed_float_range(0.0f, 0.1f);
            g_tether_l04_heights[i] = height;
            g_tether_l04_points[1][i].f[2] = g_tether_l04_points[1][i].f[2] + height;
            {
                float bearing = FastAddRotations(mat_fast_helper_a(offset[0], offset[1]), 1.5707965f);
                {
                    float radial = g_tether_l04_spiral_radius * math_fast_sin_or_cos_a(angle);
                    side_shift[0] = math_fast_sin_or_cos_a(bearing) * radial;
                    side_shift[1] = math_fast_sin_or_cos_b(bearing) * radial;
                    side_shift[2] = 0.0f;
                    qcopy_nc(&g_tether_l04_offsets[i], side_shift);
                }
            }
            FastVecAdd(&g_tether_l04_points[1][i], &g_tether_l04_points[1][i], side_shift);
        } else {
            mirror_index = 0x15 - i;
            qcopy(&g_tether_l04_points[1][i], &g_tether_l04_points[0][i]);
            g_tether_l04_points[1][i].f[2] = g_tether_l04_points[1][i].f[2] + g_tether_l04_heights[mirror_index];
            FastVecAdd(&g_tether_l04_points[1][i], &g_tether_l04_points[1][i], &g_tether_l04_offsets[mirror_index]);
            qcopy(side_shift, &g_tether_l04_offsets[i]);
        }
        if (i >= 2 && (i == 0x13 || !(i & 1))) {
            FastVecSub(point_c, &g_tether_l04_points[0][i], g_tether_zero_vec);
            if (g_hero_l04_lock_flag_a != 0) {
                float point_axis_dot = FastVecDot(point_c, g_hero_state.ent + 0xE0);
                {
                    char *axis = g_hero_state.ent + 0xE0;
                    FastVecScale(scratch, axis, point_axis_dot);
                    FastVecSub(point_c, point_c, scratch);
                }
            } else {
                *(int *)&point_c[2] = 0;
            }
            point_length = FastVecLength(point_c);
            if (point_length == 0.0f)
                point_c[2] = 1.0f;
            else
                FastVecScale(point_c, point_c, 1.0f / point_length);
            point_c[3] = 5627.925f;
            qcopy(&hit_record, point_c);
            line_hit = CollLine(g_tether_l04_ray_origins[i], &g_tether_l04_points[0][i], 0x10, self, 0);
            if (line_hit != 0) {
                hit_target = g_tether_l04_hit_result.hit;
                if (hit_target != 0) {
                    hit_info = moby_get_private_value_0(hit_target);
                    if (hit_info == 0) {
                        QueueMobyImpact(hit_target, &hit_record);
                    } else if (hit_target->cls == 0 || hit_target->cls->id != 5) {
                        QueueMobyImpact(hit_target, &hit_record);
                    } else {
                        line_hit = 0;
                        held[held_count++] = hit_target;
                        hit_target->f98 = 0;
                    }
                }
                if (line_hit != 0) {
                    qcopy(&g_tether_l04_points[0][i], g_tether_l04_hit_result.pos);
                    {
                        short last = i;
                        tether->count = last;
                    }
                    qcopy(tether->b, g_tether_l04_hit_result.pos);
                    if (g_tether_l04_hit_result.hit == 0) {
                        tether->lockA = 0;
                        tether->u.s.h40 = 0;
                    }
                    break;
                }
            }
        }
    }
    }
    for (n = 0; n < held_count; n++)
        held[n]->f98 = held[n]->cls->f10;
    if (line_hit == 0)
        qcopy(tether->b, &g_tether_l04_end_point);
    /* Hit each locked target when its two counters for that target are zero (probably a delay
       between hits). */
    if (tether->lockA != 0 && (tether->u.q & 0x0000FFFF0000FFFFUL) == 0) {
        axis_part = hit_buf.q;
        FastVecSub(scratch, tether->lockA->pos, g_tether_zero_vec);
        if (g_hero_l04_lock_flag_a != 0) {
            lock_a_axis_dot = FastVecDot(scratch, g_hero_state.ent + 0xE0);
            FastVecScale(axis_part, g_hero_state.ent + 0xE0, lock_a_axis_dot);
            FastVecSub(scratch, scratch, axis_part);
        } else {
            *(int *)&scratch[2] = 0;
        }
        vec_scale_to_length(scratch, scratch, 1.0f);
        scratch[3] = 5627.925f;
        make_hit_descriptor(&hit_buf.a.r, self, 0x210000, scratch, (&g_item_l04_record_table[g_item_slot_to_record.cur])->f70);
        hit_buf.a.r.kind = 5;
        hit_buf.a.r.flag = 3;
        hit_buf.a.r.tag = self->tag;
        hit_delay_a = 5;
        QueueMobyImpact(tether->lockA, &hit_buf.a.r);
        hit_data_a = moby_get_private_value_0(tether->lockA);
        if (hit_data_a != 0) {
            if (((short *)hit_data_a)[2] == 1)
                hit_delay_a = 1;
        }
        {
            short result = hit_delay_a;
            tether->u.s.h44 = result;
        }
    }
    if (tether->lockB != 0 && (tether->u.q & 0xFFFF0000FFFF0000UL) == 0) {
        FastVecSub(scratch, tether->lockB->pos, g_tether_zero_vec);
        if (g_hero_l04_lock_flag_a != 0) {
            lock_b_axis_dot = FastVecDot(scratch, g_hero_state.ent + 0xE0);
            FastVecScale(hit_buf.q, g_hero_state.ent + 0xE0, lock_b_axis_dot);
            FastVecSub(scratch, scratch, hit_buf.q);
        } else {
            *(int *)&scratch[2] = 0;
        }
        vec_scale_to_length(scratch, scratch, 1.0f);
        scratch[3] = 5627.925f;
        make_hit_descriptor(&hit_buf.b.r, self, 0x210000, scratch, (&g_item_l04_record_table[g_item_slot_to_record.cur])->f70);
        hit_buf.b.r.kind = 5;
        hit_buf.b.r.flag = 3;
        hit_buf.b.r.tag = self->tag;
        hit_delay_b = 5;
        QueueMobyImpact(tether->lockB, &hit_buf.b.r);
        hit_data_b = moby_get_private_value_0(tether->lockB);
        if (hit_data_b != 0) {
            if (((short *)hit_data_b)[2] == 1)
                hit_delay_b = 1;
        }
        {
            short result = hit_delay_b;
            tether->u.s.h46 = result;
        }
    }
    /* Four jagged bolts of five points each, two at the hand end and two at the far end; each is
       rebuilt when its timer runs out and jittered in between. */
    for (k = 0; k < 4; k++) {
        if (k < 2) {
            {
                float *from = tether->a;
                qcopy(hit_buf.q, from);
            }
            bolt_length = 0.4f;
        } else {
            qcopy(hit_buf.q, tether->b);
            bolt_length = 0.5f;
        }
        if (FastDecTimer(&g_tether_l04_timer_table[k]) != 0) {
            g_tether_l04_timer_table[k] = g_tether_timer_reload_table[k];
            g_tether_l04_fade_table[k] = 0;
            angle0 = math_random_signed_float_range(0.52359885f, 1.0471977f);
            angle1 = math_random_float_range(-1.0471977f, 0.17453295f);
            FastVecScale(scratch, direction, bolt_length);
            math_apply_axis_rotation_to_quat(scratch, scratch, g_tether_axis_vectors, angle1);
            math_apply_axis_rotation_to_quat(scratch, scratch, g_tether_axis_vectors + 0x10, angle0);
            qcopy(&g_tether_l04_nodes[k].v[0], hit_buf.q);
            bend_sign = 1.0f;
            FastVecAdd(&g_tether_l04_nodes[k].v[1], hit_buf.q, scratch);
            for (j1 = 2; j1 < 5; j1++) {
                FastVecSub(hit_buf.q + 4, &g_tether_l04_segment_headers[k].p[j1 - 1], g_tether_zero_vec);
                kf = math_random_float_range(0.17453295f, 0.9599312f) * bend_sign;
                bend_sign = -bend_sign;
                math_apply_axis_rotation_to_quat(scratch, scratch, hit_buf.q + 4, kf);
                FastVecAdd(g_tether_l04_nodes[k].v + j1, &g_tether_l04_segment_headers[k].p[j1 - 1], scratch);
            }
        } else {
            for (j2 = 1; j2 < 5; j2++) {
                jitter_point = jitter[j2];
                FastVecSub(jitter_point, g_tether_l04_nodes[k].v + j2, &g_tether_l04_segment_headers[k].p[j2 - 1]);
                jitter_point[0] = jitter_point[0] + math_random_signed_float_range(0.0f, 0.1f);
                jitter_point[1] = jitter_point[1] + math_random_signed_float_range(0.0f, 0.1f);
                jitter_point[2] = jitter_point[2] + math_random_signed_float_range(0.0f, 0.1f);
            }
            qcopy(&g_tether_l04_nodes[k].v[0], hit_buf.q);
            for (j2 = 1; j2 < 5; j2++)
                FastVecAdd(g_tether_l04_nodes[k].v + j2, &g_tether_l04_segment_headers[k].p[j2 - 1], jitter[j2]);
            {
                int x = g_tether_l04_x_table[k];
                int y = g_tether_l04_timer_table[k];
                if (x < y)
                    x = y - x;
                else
                    x = x - y;
                kf = IntToFloat(x);
                kf = kf / IntToFloat(0xF);
            }
            {
                fade = FloatToInt((1.0f - kf) * 32.0f);
                g_tether_l04_fade_table[k] = fade;
            }
        }
    }
    {
        angle0 = math_random_signed_float_range(0.52359885f, 1.0471977f);
        angle1 = math_random_float_range(-0.52359885f, 1.0471977f);
        FastVecScale(scratch, direction, g_tether_l04_vec_scale);
        math_apply_axis_rotation_to_quat(scratch, scratch, g_tether_axis_vectors, angle1);
        math_apply_axis_rotation_to_quat(scratch, scratch, g_tether_axis_vectors + 0x10, angle0);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        spark_size = math_random_float_range(0.2f, 0.6f);
        part_spawn_ground_effect(tether, 0xF, spark_size * 0.3f, spark_size, g_tether_l04_ground_color | 0x7F000000, 0, spin, scratch, 1, 0.0f);
        spin = -spin;
        part_spawn_ground_effect(tether, 0xF, spark_size * 0.15f, spark_size * 0.5f, 0x307F7F7F, 0, spin, scratch, 1, 0.0f);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        spark_size = math_random_float_range(0.15f, 3.0f);
        part_spawn_ground_effect(tether->b, 0xC, spark_size * 0.1f, spark_size, g_tether_l04_ground_color | 0x7F000000, 0, spin, g_effect_default_params, 1, 0.0f);
    }
}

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
typedef struct Slot { char pad0[4]; unsigned char on; char pad1[0x70 - 5]; float damage; char pad2[0xE0 - 0x74]; } Slot;

extern Level g_item_slot_to_record;
extern Slot g_item_l12_material_table[];
extern Cam g_hero_state;
extern char g_tether_axis_vectors[];
extern int g_hero_l12_lock_flag;
extern float g_zero_l12_vec[] MACRO_ADDR;
extern int g_tether_l12_timer;
extern short g_tether_l12_segment_timers[] MACRO_ADDR;
extern short g_tether_l12_segment_fades[] MACRO_ADDR;
extern short g_tether_segment_timer_reset[] MACRO_ADDR;
extern short g_tether_l12_segment_x_offsets[] MACRO_ADDR;
extern float g_hero_state_copy_a[];
extern char g_hero_prev_position[];
/* The collision query's result: what the segment hit, and where. */
typedef struct HitResult {
    Tgt *hit;                           /* 0x0 */
    int pad;
    float pos[4];                       /* 0x8 */
} HitResult;
extern HitResult g_hit_l12_result;
extern Tgt *g_aim_target_list[];
extern float g_tether_l12_start_points[][4], g_tether_l12_offsets[][4];
extern Vec g_tether_l12_rope_points[2][20];
extern V4 g_tether_l12_end_point;
extern float g_tether_l12_point_heights[];
extern Vec g_tether_point_velocities[];
extern float g_tether_l12_height_offsets[];
typedef struct { V4 v[5]; } Node5;
typedef struct { V4 hdr; V4 p[4]; } Hdr5;
extern Hdr5 g_tether_l12_hit_headers[];
extern Node5 g_tether_l12_nodes[];

extern float g_tether_reach_range __attribute__((sda));
extern float g_tether_max_side_angle __attribute__((sda));
extern float g_tether_l12_max_angle __attribute__((sda));
extern float g_tether_l12_wave_spacing __attribute__((sda));
extern float g_tether_l12_amp_start __attribute__((sda));
extern float g_tether_l12_amp_end __attribute__((sda));
extern float g_tether_l12_wave_phase __attribute__((sda));
extern float g_tether_l12_wave_speed __attribute__((sda));
extern float g_tether_l12_swirl_phase __attribute__((sda));
extern float g_tether_l12_swirl_speed __attribute__((sda));
extern float g_tether_l12_swirl_spacing __attribute__((sda));
extern float g_tether_l12_amp_scale __attribute__((sda));
extern float g_tether_l12_radial_scale __attribute__((sda));
extern float g_tether_l12_amp_phase __attribute__((sda));
extern float g_tether_l12_amp_phase_speed __attribute__((sda));
extern float g_tether_l12_amp_phase_spacing __attribute__((sda));
extern float g_tether_l12_jitter_min __attribute__((sda));
extern float g_tether_l12_jitter_max __attribute__((sda));
extern float g_tether_l12_vec_scale __attribute__((sda));
extern float g_tether_l12_score_weight __attribute__((sda));
extern int g_tether_l12_color __attribute__((sda));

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

/* Updates the lock-on tether each frame: picks the best one or two targets in range and lets the
   chain of twenty points hang, swing and snap toward them from the hero's hand. The chain stops
   where it hits something, locked targets are sent hit messages, and arcs and glows are animated
   at both ends. */
void lock_on_tether_update_todano(Moby *self)
{
    int can_lock_two = g_item_l12_material_table[g_item_slot_to_record.cur].on != 0;
    float segment_length = g_tether_reach_range * 0.05f;
    Rope *rope = self->rope;
    float target_point[4] __attribute__((aligned(16)));
    float second_point[4] __attribute__((aligned(16)));
    float vec_b[4] __attribute__((aligned(16)));
    Hit first_hit __attribute__((aligned(16)));
    float direction[4] __attribute__((aligned(16)));
    float vec_d[4] __attribute__((aligned(16)));
    float new_segment[4] __attribute__((aligned(16)));
    float segment[4] __attribute__((aligned(16)));
    float swirl_offset[4] __attribute__((aligned(16)));
    Tgt *passed_targets[128];
    float work_vec[4] __attribute__((aligned(16)));
    union {
        float q[16];
        struct { Hit r; } b;
        struct { float pad[4]; Hit r; } a;
    } hit_buf __attribute__((aligned(16)));
    float tmp[5][4] __attribute__((aligned(16)));
    Tgt *best = 0, *second = 0;
    int blocked, passed_count;
    float bestScore = 0.0f, secondScore = 0.0f;
    float total_length;
    float spread_angle_a, spread_angle_b;
    int n;
    Tgt *candidate;
    int list_index;
    float dist, yaw_diff, side_angle, forward_dot, flat_dist, score, along_up, yaw_score, range_score;
    float first_dist;
    float *info_a, *info_b;
    Tgt *target_a, *target_b;
    float length, blend;
    float amp, height, angle, old_height, points_left;
    int mirror_index;
    Tgt *hit_moby;
    float *hit_info;
    float *up_part, up_dot_a, *target_info_a;
    int delay_a;
    float up_dot_b, *target_info_b;
    int delay_b;
    float arc_reach, fraction, zigzag_sign;
    int j1, j2;
    float *offset;
    int spin;
    float glow_size, end_points_left;
    Vec *prev;
    float up_dot, flat_length;
    /* Declared here, not in its block: k's pseudo number sets the bucket of k + 1 in the
       gcse hash, which orders the spill slots at 0x394 and 0x398. */
    short fade;
    int k;

    g_tether_l12_wave_phase = FastAddRotations(g_tether_l12_wave_phase, g_tether_l12_wave_speed);
    g_tether_l12_swirl_phase = fast_subtract_rotations(g_tether_l12_swirl_phase, g_tether_l12_swirl_speed);
    g_tether_l12_amp_phase = FastAddRotations(g_tether_l12_amp_phase, g_tether_l12_amp_phase_speed);

    if (rope->lockA == 0 || (can_lock_two && rope->lockB == 0)) {
        if (rope->lockB != 0) {
            rope->lockA = rope->lockB;
            rope->u.s.h40 = rope->u.s.h42;
            rope->lockB = 0;
            rope->u.s.h42 = 0;
        } else {
            list_index = 0;
            for (candidate = g_aim_target_list[0]; candidate != 0; candidate = g_aim_target_list[++list_index]) {
                if (candidate != rope->lockA && candidate != rope->lockB) {
                    if (candidate != 0 && candidate->cls != 0 && candidate->cls->id == 5) {
                        if (candidate->kind != 0xFE) {
                        if (candidate->kind != 0xFD) {
                            if (moby_get_private_value_0(candidate) != 0) {
                                FastVecSub(target_point, candidate->pos, rope);
                                if (g_hero_l12_lock_flag != 0) {
                                    along_up = FastVecDot(target_point, g_hero_state.ent + 0xE0);
                                    FastVecScale(second_point, g_hero_state.ent + 0xE0, along_up);
                                    FastVecSub(vec_b, target_point, second_point);
                                    dist = FastVecLength(vec_b);
                                } else {
                                    dist = vec_length_xy(target_point);
                                }
                                if (!(g_tether_reach_range < dist)) {
                                    yaw_diff = FastDiffRots(g_hero_state_copy_a[0x158 / 4], mat_fast_helper_a(candidate->pos[0] - g_hero_state_copy_a[0x140 / 4], candidate->pos[1] - g_hero_state_copy_a[0x144 / 4]));
                                    if (!(g_tether_l12_max_angle < yaw_diff)) {
                                        /* Dead on every path, but retail keeps it: the zero is reused by the
                                           `flat_dist` test below ($f21, c.eq.s). */
                                        side_angle = 0.0f;
                                        if (g_hero_l12_lock_flag != 0) {
                                            FastVecSub(second_point, candidate->pos, &g_hero_state.x);
                                            up_dot = FastVecDot(second_point, g_hero_state.ent + 0xE0);
                                            FastVecScale(vec_b, g_hero_state.ent + 0xE0, up_dot);
                                            FastVecSub(second_point, second_point, vec_b);
                                            forward_dot = FastVecDot(second_point, g_hero_state.ent + 0xC0);
                                            flat_dist = FastVecLength(second_point);
                                            if (flat_dist == 0.0f)
                                                continue;
                                            side_angle = 1.5707964f - math_fast_angle_helper(forward_dot / flat_dist);
                                        } else {
                                            side_angle = FastDiffRots(mat_fast_helper_a(candidate->pos[0] - g_hero_state.x, candidate->pos[1] - g_hero_state.y), g_hero_state.f98);
                                        }
                                            if (!(g_tether_max_side_angle < side_angle)) {
                                                yaw_score = (g_tether_l12_max_angle - yaw_diff) / g_tether_l12_max_angle;
                                                range_score = (g_tether_reach_range - dist) / g_tether_reach_range;
                                                score = yaw_score * g_tether_l12_score_weight + range_score;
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
            if (math_fast_float_d(&g_tether_l12_timer) != 0)
                g_tether_l12_timer = 0xA;
        }
    }
    if (second != 0 && can_lock_two) {
        first_dist = fast_vec_dist(rope, best->pos);
        if (first_dist < g_tether_reach_range && first_dist + fast_vec_dist(best->pos, second->pos) < g_tether_reach_range) {
            rope->u.s.h42 = 0;
            rope->lockB = second;
        }
    }
    total_length = 0.0f;
    if (rope->lockA != 0) {
        info_a = moby_get_private_value_0(rope->lockA);
        target_a = rope->lockA;
        qcopy(target_point, target_a->pos);
        FastVecScale(second_point, (char *)target_a + 0xE0, info_a[4]);
        FastVecAdd(target_point, target_point, second_point);
        total_length = fast_vec_dist(rope, target_point);
        segment_length = total_length * 0.05f;
    }
    if (rope->lockB != 0) {
        info_b = moby_get_private_value_0(rope->lockB);
        target_b = rope->lockB;
        qcopy(second_point, target_b->pos);
        FastVecScale(vec_b, (char *)target_b + 0xE0, info_b[4]);
        FastVecAdd(second_point, second_point, vec_b);
        segment_length = (fast_vec_dist(target_point, second_point) + total_length) * 0.05f;
    }
    if (can_lock_two)
        g_tether_l12_color = 0x207F20;
    else
        g_tether_l12_color = 0x7F2020;
    vec_clear_128(vec_b);
    make_hit_descriptor(&first_hit, self, 0x210000, vec_b, (&g_item_l12_material_table[g_item_slot_to_record.cur])->damage);
    first_hit.kind = 5;
    first_hit.flag = 1;
    first_hit.tag = self->tag;
    rope->count = 0x14;
    coll_process_hit(rope, 0x10, g_hero_state.ent, &first_hit, 0.3f);
    FastVecSub(direction, rope->end, rope);
    vec_scale_to_length(direction, direction, 1.0f);
    if (rope->lockA != 0 || rope->lockB != 0) {
        FastVecCross(vec_d, direction, (char *)&g_hero_state + 0x2C0);
        math_apply_axis_rotation_to_quat(direction, direction, vec_d, 0.17453295f);
    }
    /* Walk the chain from the hand: each point keeps part of its last motion, is pulled toward
       the target and is kept one segment length from the hand-side anchor. */
    blocked = 0;
    FastVecScale(segment, direction, segment_length);
    passed_count = 0;
    /* These named pointers, and the short locals below, are live but also steer: each adds
       insns that exist at gcse and die later (asm operands keep the copy; the sign extension
       dies at combine). gcse's hash needs 677 buckets, max_cuid >= 1352, for retail's spill
       slots. See F4 in docs/contributing/matching-blockers.md. */
    {
        float *anchor = rope->start;
        qcopy(&g_tether_l12_rope_points[0][0], anchor);
    }
    {
        float *anchor = rope->start;
        qcopy(&g_tether_l12_rope_points[1][0], anchor);
    }
    {
    int i;
    for (i = 1; i < 20; i++) {
        amp = g_tether_l12_amp_start + (g_tether_l12_amp_end - g_tether_l12_amp_start) * (IntToFloat(i) * 0.05f);
        height = amp * math_fast_sin_or_cos_b(math_wrap_angle_to_pi(g_tether_l12_wave_phase + (float)i * g_tether_l12_wave_spacing));
        height += math_random_signed_float_range(g_tether_l12_jitter_min, g_tether_l12_jitter_max);
        old_height = g_tether_l12_point_heights[i];
        g_tether_l12_point_heights[i] = height;
        g_tether_l12_rope_points[0][i].f[2] = g_tether_l12_rope_points[0][i].f[2] - old_height;
        vec_transform_or_copy(&g_tether_l12_rope_points[0][i], &g_tether_l12_rope_points[0][i]);
        FastVecSub(vec_d, &g_tether_l12_rope_points[0][i], g_tether_l12_offsets[i]);
        lerp_vector(new_segment, vec_d, segment, 0.85f);
        {
            float new_length = FastVecLength(new_segment);
            if (new_length == 0.0f) {
                prev = &g_tether_l12_rope_points[0][i - 1];
                qcopy(&g_tether_l12_rope_points[0][i], prev);
            } else {
                FastVecScale(new_segment, new_segment, segment_length / new_length);
                FastVecAdd(&g_tether_l12_rope_points[0][i], g_tether_l12_offsets[i], new_segment);
                qcopy(segment, new_segment);
            }
        }
        g_tether_l12_rope_points[0][i].f[2] = g_tether_l12_rope_points[0][i].f[2] + height;
        FastVecSub(vec_d, &g_tether_l12_rope_points[0][i], g_tether_l12_offsets[i]);
        if (rope->lockA != 0) {
            if (!can_lock_two || rope->lockB == 0) {
                FastVecSub(work_vec, target_point, &g_tether_l12_rope_points[0][i]);
                length = FastVecLength(work_vec);
                if (length != 0.0f) {
                    if (i == 0x13) {
                        blend = 0.5f;
                        segment_length = length;
                    } else if (i >= 0x10) {
                        blend = 0.5f;
                        points_left = IntToFloat(0x13 - i);
                        segment_length = length / points_left;
                    } else {
                        blend = 0.1f;
                    }
                    FastVecScale(work_vec, work_vec, segment_length / length);
                    lerp_vector(segment, segment, work_vec, blend);
                }
            } else {
                if (i >= 10)
                    FastVecSub(work_vec, second_point, &g_tether_l12_rope_points[0][i]);
                else
                    FastVecSub(work_vec, target_point, &g_tether_l12_rope_points[0][i]);
                length = FastVecLength(work_vec);
                if (length != 0.0f) {
                    if (i == 9 || i == 0x13) {
                        blend = 0.7f;
                        segment_length = length;
                    } else if (i >= 5 && i < 10) {
                        blend = 0.7f;
                        points_left = IntToFloat(9 - i);
                        segment_length = length / points_left;
                    } else if (i >= 0xF) {
                        blend = 0.7f;
                        end_points_left = IntToFloat(0x13 - i);
                        segment_length = length / end_points_left;
                    } else {
                        blend = 0.2f;
                    }
                    FastVecScale(work_vec, work_vec, segment_length / length);
                    lerp_vector(segment, segment, work_vec, blend);
                }
            }
        }
        if (i < 10) {
            angle = math_wrap_angle_to_pi(g_tether_l12_swirl_phase + (float)i * g_tether_l12_swirl_spacing);
            amp = g_tether_l12_amp_scale * math_fast_sin_or_cos_b(math_wrap_angle_to_pi(g_tether_l12_amp_phase + (float)i * g_tether_l12_amp_phase_spacing));
            qcopy(&g_tether_l12_rope_points[1][i], &g_tether_l12_rope_points[0][i]);
            height = amp * math_fast_sin_or_cos_b(angle) + math_random_signed_float_range(0.0f, 0.1f);
            g_tether_l12_height_offsets[i] = height;
            g_tether_l12_rope_points[1][i].f[2] = g_tether_l12_rope_points[1][i].f[2] + height;
            {
                float bearing = FastAddRotations(mat_fast_helper_a(vec_d[0], vec_d[1]), 1.5707965f);
                {
                    float radial = g_tether_l12_radial_scale * math_fast_sin_or_cos_a(angle);
                    swirl_offset[0] = math_fast_sin_or_cos_a(bearing) * radial;
                    swirl_offset[1] = math_fast_sin_or_cos_b(bearing) * radial;
                    swirl_offset[2] = 0.0f;
                    qcopy_nc(&g_tether_point_velocities[i], swirl_offset);
                }
            }
            FastVecAdd(&g_tether_l12_rope_points[1][i], &g_tether_l12_rope_points[1][i], swirl_offset);
        } else {
            mirror_index = 0x15 - i;
            qcopy(&g_tether_l12_rope_points[1][i], &g_tether_l12_rope_points[0][i]);
            g_tether_l12_rope_points[1][i].f[2] = g_tether_l12_rope_points[1][i].f[2] + g_tether_l12_height_offsets[mirror_index];
            FastVecAdd(&g_tether_l12_rope_points[1][i], &g_tether_l12_rope_points[1][i], &g_tether_point_velocities[mirror_index]);
            qcopy(swirl_offset, &g_tether_point_velocities[i]);
        }
        if (i >= 2 && (i == 0x13 || !(i & 1))) {
            FastVecSub(vec_b, &g_tether_l12_rope_points[0][i], g_hero_prev_position);
            if (g_hero_l12_lock_flag != 0) {
                float point_up_dot = FastVecDot(vec_b, g_hero_state.ent + 0xE0);
                {
                    char *ax = g_hero_state.ent + 0xE0;
                    FastVecScale(work_vec, ax, point_up_dot);
                    FastVecSub(vec_b, vec_b, work_vec);
                }
            } else {
                *(int *)&vec_b[2] = 0;
            }
            flat_length = FastVecLength(vec_b);
            if (flat_length == 0.0f)
                vec_b[2] = 1.0f;
            else
                FastVecScale(vec_b, vec_b, 1.0f / flat_length);
            vec_b[3] = 5627.925f;
            qcopy(&first_hit, vec_b);
            blocked = CollLine(g_tether_l12_start_points[i], &g_tether_l12_rope_points[0][i], 0x10, self, 0);
            if (blocked != 0) {
                hit_moby = g_hit_l12_result.hit;
                if (hit_moby != 0) {
                    hit_info = moby_get_private_value_0(hit_moby);
                    if (hit_info == 0) {
                        QueueMobyImpact(hit_moby, &first_hit);
                    } else if (hit_moby->cls == 0 || hit_moby->cls->id != 5) {
                        QueueMobyImpact(hit_moby, &first_hit);
                    } else {
                        blocked = 0;
                        passed_targets[passed_count++] = hit_moby;
                        hit_moby->collision = 0;
                    }
                }
                if (blocked != 0) {
                    qcopy(&g_tether_l12_rope_points[0][i], g_hit_l12_result.pos);
                    {
                        short last = i;
                        rope->count = last;
                    }
                    qcopy(rope->end, g_hit_l12_result.pos);
                    if (g_hit_l12_result.hit == 0) {
                        rope->lockA = 0;
                        rope->u.s.h40 = 0;
                    }
                    break;
                }
            }
        }
    }
    }
    /* Targets the chain passed through had their collision pointer cleared during the trace; put
       it back. */
    for (n = 0; n < passed_count; n++)
        passed_targets[n]->collision = passed_targets[n]->cls->collision;
    if (blocked == 0)
        qcopy(rope->end, &g_tether_l12_end_point);
    if (rope->lockA != 0 && (rope->u.q & 0x0000FFFF0000FFFFUL) == 0) {
        up_part = hit_buf.q;
        FastVecSub(work_vec, rope->lockA->pos, g_hero_prev_position);
        if (g_hero_l12_lock_flag != 0) {
            up_dot_a = FastVecDot(work_vec, g_hero_state.ent + 0xE0);
            FastVecScale(up_part, g_hero_state.ent + 0xE0, up_dot_a);
            FastVecSub(work_vec, work_vec, up_part);
        } else {
            *(int *)&work_vec[2] = 0;
        }
        vec_scale_to_length(work_vec, work_vec, 1.0f);
        work_vec[3] = 5627.925f;
        make_hit_descriptor(&hit_buf.a.r, self, 0x210000, work_vec, (&g_item_l12_material_table[g_item_slot_to_record.cur])->damage);
        hit_buf.a.r.kind = 5;
        hit_buf.a.r.flag = 3;
        hit_buf.a.r.tag = self->tag;
        delay_a = 5;
        QueueMobyImpact(rope->lockA, &hit_buf.a.r);
        target_info_a = moby_get_private_value_0(rope->lockA);
        if (target_info_a != 0) {
            if (((short *)target_info_a)[2] == 1)
                delay_a = 1;
        }
        {
            short result = delay_a;
            rope->u.s.h44 = result;
        }
    }
    if (rope->lockB != 0 && (rope->u.q & 0xFFFF0000FFFF0000UL) == 0) {
        FastVecSub(work_vec, rope->lockB->pos, g_hero_prev_position);
        if (g_hero_l12_lock_flag != 0) {
            up_dot_b = FastVecDot(work_vec, g_hero_state.ent + 0xE0);
            FastVecScale(hit_buf.q, g_hero_state.ent + 0xE0, up_dot_b);
            FastVecSub(work_vec, work_vec, hit_buf.q);
        } else {
            *(int *)&work_vec[2] = 0;
        }
        vec_scale_to_length(work_vec, work_vec, 1.0f);
        work_vec[3] = 5627.925f;
        make_hit_descriptor(&hit_buf.b.r, self, 0x210000, work_vec, (&g_item_l12_material_table[g_item_slot_to_record.cur])->damage);
        hit_buf.b.r.kind = 5;
        hit_buf.b.r.flag = 3;
        hit_buf.b.r.tag = self->tag;
        delay_b = 5;
        QueueMobyImpact(rope->lockB, &hit_buf.b.r);
        target_info_b = moby_get_private_value_0(rope->lockB);
        if (target_info_b != 0) {
            if (((short *)target_info_b)[2] == 1)
                delay_b = 1;
        }
        {
            short result = delay_b;
            rope->u.s.h46 = result;
        }
    }
    /* Four jagged arcs of five points, two at the hand and two at the far end, redrawn from
       scratch when their timer runs out and jittered otherwise. */
    for (k = 0; k < 4; k++) {
        if (k < 2) {
            {
                float *from = rope->start;
                qcopy(hit_buf.q, from);
            }
            arc_reach = 0.4f;
        } else {
            qcopy(hit_buf.q, rope->end);
            arc_reach = 0.5f;
        }
        if (FastDecTimer(&g_tether_l12_segment_timers[k]) != 0) {
            g_tether_l12_segment_timers[k] = g_tether_segment_timer_reset[k];
            g_tether_l12_segment_fades[k] = 0;
            spread_angle_a = math_random_signed_float_range(0.52359885f, 1.0471977f);
            spread_angle_b = math_random_float_range(-1.0471977f, 0.17453295f);
            FastVecScale(work_vec, direction, arc_reach);
            math_apply_axis_rotation_to_quat(work_vec, work_vec, g_tether_axis_vectors, spread_angle_b);
            math_apply_axis_rotation_to_quat(work_vec, work_vec, g_tether_axis_vectors + 0x10, spread_angle_a);
            qcopy(&g_tether_l12_nodes[k].v[0], hit_buf.q);
            zigzag_sign = 1.0f;
            FastVecAdd(&g_tether_l12_nodes[k].v[1], hit_buf.q, work_vec);
            for (j1 = 2; j1 < 5; j1++) {
                FastVecSub(hit_buf.q + 4, &g_tether_l12_hit_headers[k].p[j1 - 1], g_hero_prev_position);
                fraction = math_random_float_range(0.17453295f, 0.9599312f) * zigzag_sign;
                zigzag_sign = -zigzag_sign;
                math_apply_axis_rotation_to_quat(work_vec, work_vec, hit_buf.q + 4, fraction);
                FastVecAdd(g_tether_l12_nodes[k].v + j1, &g_tether_l12_hit_headers[k].p[j1 - 1], work_vec);
            }
        } else {
            for (j2 = 1; j2 < 5; j2++) {
                offset = tmp[j2];
                FastVecSub(offset, g_tether_l12_nodes[k].v + j2, &g_tether_l12_hit_headers[k].p[j2 - 1]);
                offset[0] = offset[0] + math_random_signed_float_range(0.0f, 0.1f);
                offset[1] = offset[1] + math_random_signed_float_range(0.0f, 0.1f);
                offset[2] = offset[2] + math_random_signed_float_range(0.0f, 0.1f);
            }
            qcopy(&g_tether_l12_nodes[k].v[0], hit_buf.q);
            for (j2 = 1; j2 < 5; j2++)
                FastVecAdd(g_tether_l12_nodes[k].v + j2, &g_tether_l12_hit_headers[k].p[j2 - 1], tmp[j2]);
            {
                int elapsed = g_tether_l12_segment_x_offsets[k];
                int timer = g_tether_l12_segment_timers[k];
                if (elapsed < timer)
                    elapsed = timer - elapsed;
                else
                    elapsed = elapsed - timer;
                fraction = IntToFloat(elapsed);
                fraction = fraction / IntToFloat(0xF);
            }
            {
                fade = FloatToInt((1.0f - fraction) * 32.0f);
                g_tether_l12_segment_fades[k] = fade;
            }
        }
    }
    {
        spread_angle_a = math_random_signed_float_range(0.52359885f, 1.0471977f);
        spread_angle_b = math_random_float_range(-0.52359885f, 1.0471977f);
        FastVecScale(work_vec, direction, g_tether_l12_vec_scale);
        math_apply_axis_rotation_to_quat(work_vec, work_vec, g_tether_axis_vectors, spread_angle_b);
        math_apply_axis_rotation_to_quat(work_vec, work_vec, g_tether_axis_vectors + 0x10, spread_angle_a);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        glow_size = math_random_float_range(0.2f, 0.6f);
        part_spawn_ground_effect(rope, 0xF, glow_size * 0.3f, glow_size, g_tether_l12_color | 0x7F000000, 0, spin, work_vec, 1, 0.0f);
        spin = -spin;
        part_spawn_ground_effect(rope, 0xF, glow_size * 0.15f, glow_size * 0.5f, 0x307F7F7F, 0, spin, work_vec, 1, 0.0f);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        glow_size = math_random_float_range(0.15f, 3.0f);
        part_spawn_ground_effect(rope->end, 0xC, glow_size * 0.1f, glow_size, g_tether_l12_color | 0x7F000000, 0, spin, g_zero_l12_vec, 1, 0.0f);
    }
}

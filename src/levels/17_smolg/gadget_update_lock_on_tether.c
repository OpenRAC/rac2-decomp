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
    short class_id;                           /* 0x46 */
} TgtClass;

typedef struct Rope {
    float start[4];                     /* 0x00 */
    float end[4];                       /* 0x10 */
    Tgt *lock_a;                        /* 0x20 */
    char pad1[0x38 - 0x24];
    Tgt *lock_b;                         /* 0x38 */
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
extern Slot g_item_l17_material_table[];
extern Cam g_hero_state;
extern char g_tether_axis_vectors[];
extern int g_tether_l17_active_flag;
extern float g_effect_color_params[] MACRO_ADDR;
extern int g_tether_l17_timer;
extern short g_tether_slot_timer[] MACRO_ADDR;
extern short g_tether_l17_slot_fade[] MACRO_ADDR;
extern short g_tether_slot_timer_reset[] MACRO_ADDR;
extern short g_tether_slot_x[] MACRO_ADDR;
extern float g_hero_l17_state_floats[];
extern char g_tether_origin_pos[];
/* The collision query's result: what the segment hit, and where. */
typedef struct HitResult {
    Tgt *hit;                           /* 0x0 */
    int pad;
    float pos[4];                       /* 0x8 */
} HitResult;
extern HitResult g_aim_hit_result;
extern Tgt *g_target_l17_list[];
extern float g_tether_line_start_points[][4], g_tether_segment_vecs[][4];
extern Vec g_tether_l17_rope_points[2][20];
extern V4 g_tether_hit_pos;
extern float g_tether_prev_height[];
extern Vec g_tether_offset_vecs[];
extern float g_tether_l17_height_table[];
typedef struct { V4 v[5]; } Node5;
typedef struct { V4 hdr; V4 p[4]; } Hdr5;
extern Hdr5 g_tether_link_point_table[];
extern Node5 g_tether_l17_node_table[];

extern float g_tether_max_range __attribute__((sda));
extern float g_tether_max_aim_angle __attribute__((sda));
extern float g_tether_l17_max_angle __attribute__((sda));
extern float g_tether_wave_step_a __attribute__((sda));
extern float g_tether_l17_amp_start __attribute__((sda));
extern float g_tether_l17_amp_end __attribute__((sda));
extern float g_tether_l17_wave_phase_a __attribute__((sda));
extern float g_tether_l17_wave_speed_a __attribute__((sda));
extern float g_tether_l17_wave_phase_b __attribute__((sda));
extern float g_tether_l17_wave_speed_b __attribute__((sda));
extern float g_tether_wave_step_b __attribute__((sda));
extern float g_tether_wave_scale_c __attribute__((sda));
extern float g_tether_l17_radial_scale __attribute__((sda));
extern float g_tether_l17_wave_phase_c __attribute__((sda));
extern float g_tether_l17_wave_speed_c __attribute__((sda));
extern float g_tether_wave_step_c __attribute__((sda));
extern float g_tether_l17_jitter_min __attribute__((sda));
extern float g_tether_l17_jitter_max __attribute__((sda));
extern float g_tether_l17_vec_scale __attribute__((sda));
extern float g_tether_l17_angle_weight __attribute__((sda));
extern int g_tether_flare_color __attribute__((sda));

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

/* Updates the lock-on tether. It picks up to two nearby targets in front of the player and
   hangs a wobbling chain of twenty points from the player's hand to them. The chain stops where
   it hits something. It also spawns the glow spots and sparks along the way. */
void gadget_l17_update_lock_on_tether(Moby *self)
{
    int dual_lock = g_item_l17_material_table[g_item_slot_to_record.cur].on != 0;
    float link_length = g_tether_max_range * 0.05f;
    Rope *rope = self->rope;
    float aim_point_a[4] __attribute__((aligned(16)));
    float aim_point_b[4] __attribute__((aligned(16)));
    float work_vec[4] __attribute__((aligned(16)));
    Hit hit_desc __attribute__((aligned(16)));
    float direction[4] __attribute__((aligned(16)));
    float segment[4] __attribute__((aligned(16)));
    float link_vec[4] __attribute__((aligned(16)));
    float link_heading[4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    Tgt *passed_targets[128];
    float scratch[4] __attribute__((aligned(16)));
    union {
        float raw[16];
        struct { Hit r; } b;
        struct { float pad[4]; Hit r; } a;
    } lock_hit __attribute__((aligned(16)));
    float node_offsets[5][4] __attribute__((aligned(16)));
    Tgt *best = 0, *second = 0;
    int hit_found, passed_count;
    float bestScore = 0.0f, secondScore = 0.0f;
    float first_leg_length;
    float angle0, angle1;
    int passed_index;
    Tgt *target;
    int target_index;
    float dist, ang, aim_angle, side_dot, side_length, score, proj, angle_score, dist_score;
    float first_dist;
    float *lock_info_a, *lock_info_b;
    Tgt *locked_a, *locked_b;
    float length, blend;
    float wave_amplitude, wave_height, angle, previous_height, divisor;
    int mirror_index;
    Tgt *hit_target;
    float *hit_info;
    float *temp_vec, proj_a, *hit_info_a;
    int hit_kind_a;
    float proj_b, *hit_info_b;
    int hit_kind_b;
    float spark_size, spark_amount, spark_sign;
    int link_index, point_index;
    float *raw;
    int spin;
    float flare_size, divisor_b;
    Vec *prev;
    float proj_aim, seg_length;
    /* Declared here, not in its block: k's pseudo number sets the bucket of k + 1 in the
       gcse hash, which orders the spill slots at 0x394 and 0x398. */
    short fade;
    int k;

    g_tether_l17_wave_phase_a = FastAddRotations(g_tether_l17_wave_phase_a, g_tether_l17_wave_speed_a);
    g_tether_l17_wave_phase_b = fast_subtract_rotations(g_tether_l17_wave_phase_b, g_tether_l17_wave_speed_b);
    g_tether_l17_wave_phase_c = FastAddRotations(g_tether_l17_wave_phase_c, g_tether_l17_wave_speed_c);

    /* A free lock slot: move lock B up to A, or else score the candidate targets by angle and
       distance. */
    if (rope->lock_a == 0 || (dual_lock && rope->lock_b == 0)) {
        if (rope->lock_b != 0) {
            rope->lock_a = rope->lock_b;
            rope->u.s.h40 = rope->u.s.h42;
            rope->lock_b = 0;
            rope->u.s.h42 = 0;
        } else {
            target_index = 0;
            for (target = g_target_l17_list[0]; target != 0; target = g_target_l17_list[++target_index]) {
                if (target != rope->lock_a && target != rope->lock_b) {
                    if (target != 0 && target->cls != 0 && target->cls->class_id == 5) {
                        if (target->kind != 0xFE) {
                        if (target->kind != 0xFD) {
                            if (moby_get_private_value_0(target) != 0) {
                                FastVecSub(aim_point_a, target->pos, rope);
                                if (g_tether_l17_active_flag != 0) {
                                    proj = FastVecDot(aim_point_a, g_hero_state.ent + 0xE0);
                                    FastVecScale(aim_point_b, g_hero_state.ent + 0xE0, proj);
                                    FastVecSub(work_vec, aim_point_a, aim_point_b);
                                    dist = FastVecLength(work_vec);
                                } else {
                                    dist = vec_length_xy(aim_point_a);
                                }
                                if (!(g_tether_max_range < dist)) {
                                    ang = FastDiffRots(g_hero_l17_state_floats[0x158 / 4], mat_fast_helper_a(target->pos[0] - g_hero_l17_state_floats[0x140 / 4], target->pos[1] - g_hero_l17_state_floats[0x144 / 4]));
                                    if (!(g_tether_l17_max_angle < ang)) {
                                        /* Dead on every path, but retail keeps it: the zero is reused by the
                                           `sideLength` test below ($f21, c.eq.s). */
                                        aim_angle = 0.0f;
                                        if (g_tether_l17_active_flag != 0) {
                                            FastVecSub(aim_point_b, target->pos, &g_hero_state.x);
                                            proj_aim = FastVecDot(aim_point_b, g_hero_state.ent + 0xE0);
                                            FastVecScale(work_vec, g_hero_state.ent + 0xE0, proj_aim);
                                            FastVecSub(aim_point_b, aim_point_b, work_vec);
                                            side_dot = FastVecDot(aim_point_b, g_hero_state.ent + 0xC0);
                                            side_length = FastVecLength(aim_point_b);
                                            if (side_length == 0.0f)
                                                continue;
                                            aim_angle = 1.5707964f - math_fast_angle_helper(side_dot / side_length);
                                        } else {
                                            aim_angle = FastDiffRots(mat_fast_helper_a(target->pos[0] - g_hero_state.x, target->pos[1] - g_hero_state.y), g_hero_state.f98);
                                        }
                                            if (!(g_tether_max_aim_angle < aim_angle)) {
                                                angle_score = (g_tether_l17_max_angle - ang) / g_tether_l17_max_angle;
                                                dist_score = (g_tether_max_range - dist) / g_tether_max_range;
                                                score = angle_score * g_tether_l17_angle_weight + dist_score;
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
        if (rope->lock_a != 0) {
            second = best;
        } else {
            rope->lock_a = best;
            rope->u.s.h40 = 0;
            if (math_fast_float_d(&g_tether_l17_timer) != 0)
                g_tether_l17_timer = 0xA;
        }
    }
    if (second != 0 && dual_lock) {
        first_dist = fast_vec_dist(rope, best->pos);
        if (first_dist < g_tether_max_range && first_dist + fast_vec_dist(best->pos, second->pos) < g_tether_max_range) {
            rope->u.s.h42 = 0;
            rope->lock_b = second;
        }
    }
    first_leg_length = 0.0f;
    if (rope->lock_a != 0) {
        lock_info_a = moby_get_private_value_0(rope->lock_a);
        locked_a = rope->lock_a;
        qcopy(aim_point_a, locked_a->pos);
        FastVecScale(aim_point_b, (char *)locked_a + 0xE0, lock_info_a[4]);
        FastVecAdd(aim_point_a, aim_point_a, aim_point_b);
        first_leg_length = fast_vec_dist(rope, aim_point_a);
        link_length = first_leg_length * 0.05f;
    }
    if (rope->lock_b != 0) {
        lock_info_b = moby_get_private_value_0(rope->lock_b);
        locked_b = rope->lock_b;
        qcopy(aim_point_b, locked_b->pos);
        FastVecScale(work_vec, (char *)locked_b + 0xE0, lock_info_b[4]);
        FastVecAdd(aim_point_b, aim_point_b, work_vec);
        link_length = (fast_vec_dist(aim_point_a, aim_point_b) + first_leg_length) * 0.05f;
    }
    if (dual_lock)
        g_tether_flare_color = 0x207F20;
    else
        g_tether_flare_color = 0x7F2020;
    vec_clear_128(work_vec);
    make_hit_descriptor(&hit_desc, self, 0x210000, work_vec, (&g_item_l17_material_table[g_item_slot_to_record.cur])->f70);
    hit_desc.kind = 5;
    hit_desc.flag = 1;
    hit_desc.tag = self->tag;
    rope->point_count = 0x14;
    coll_process_hit(rope, 0x10, g_hero_state.ent, &hit_desc, 0.3f);
    FastVecSub(direction, rope->end, rope);
    vec_scale_to_length(direction, direction, 1.0f);
    if (rope->lock_a != 0 || rope->lock_b != 0) {
        FastVecCross(segment, direction, (char *)&g_hero_state + 0x2C0);
        math_apply_axis_rotation_to_quat(direction, direction, segment, 0.17453295f);
    }
    hit_found = 0;
    FastVecScale(link_heading, direction, link_length);
    passed_count = 0;
    /* These named pointers, and the short locals below, are live but also steer: each adds
       insns that exist at gcse and die later (asm operands keep the copy; the sign extension
       dies at combine). gcse's hash needs 677 buckets, max_cuid >= 1352, for retail's spill
       slots. See F4 in docs/contributing/matching-blockers.md. */
    {
        float *anchor = rope->start;
        qcopy(&g_tether_l17_rope_points[0][0], anchor);
    }
    {
        float *anchor = rope->start;
        qcopy(&g_tether_l17_rope_points[1][0], anchor);
    }
    {
    int i;
    for (i = 1; i < 20; i++) {
        wave_amplitude = g_tether_l17_amp_start + (g_tether_l17_amp_end - g_tether_l17_amp_start) * (IntToFloat(i) * 0.05f);
        wave_height = wave_amplitude * math_fast_sin_or_cos_b(math_wrap_angle_to_pi(g_tether_l17_wave_phase_a + (float)i * g_tether_wave_step_a));
        wave_height += math_random_signed_float_range(g_tether_l17_jitter_min, g_tether_l17_jitter_max);
        previous_height = g_tether_prev_height[i];
        g_tether_prev_height[i] = wave_height;
        g_tether_l17_rope_points[0][i].f[2] = g_tether_l17_rope_points[0][i].f[2] - previous_height;
        vec_transform_or_copy(&g_tether_l17_rope_points[0][i], &g_tether_l17_rope_points[0][i]);
        FastVecSub(segment, &g_tether_l17_rope_points[0][i], g_tether_segment_vecs[i]);
        lerp_vector(link_vec, segment, link_heading, 0.85f);
        {
            float link_vec_length = FastVecLength(link_vec);
            if (link_vec_length == 0.0f) {
                prev = &g_tether_l17_rope_points[0][i - 1];
                qcopy(&g_tether_l17_rope_points[0][i], prev);
            } else {
                FastVecScale(link_vec, link_vec, link_length / link_vec_length);
                FastVecAdd(&g_tether_l17_rope_points[0][i], g_tether_segment_vecs[i], link_vec);
                qcopy(link_heading, link_vec);
            }
        }
        g_tether_l17_rope_points[0][i].f[2] = g_tether_l17_rope_points[0][i].f[2] + wave_height;
        FastVecSub(segment, &g_tether_l17_rope_points[0][i], g_tether_segment_vecs[i]);
        if (rope->lock_a != 0) {
            if (!dual_lock || rope->lock_b == 0) {
                FastVecSub(scratch, aim_point_a, &g_tether_l17_rope_points[0][i]);
                length = FastVecLength(scratch);
                if (length != 0.0f) {
                    if (i == 0x13) {
                        blend = 0.5f;
                        link_length = length;
                    } else if (i >= 0x10) {
                        blend = 0.5f;
                        divisor = IntToFloat(0x13 - i);
                        link_length = length / divisor;
                    } else {
                        blend = 0.1f;
                    }
                    FastVecScale(scratch, scratch, link_length / length);
                    lerp_vector(link_heading, link_heading, scratch, blend);
                }
            } else {
                if (i >= 10)
                    FastVecSub(scratch, aim_point_b, &g_tether_l17_rope_points[0][i]);
                else
                    FastVecSub(scratch, aim_point_a, &g_tether_l17_rope_points[0][i]);
                length = FastVecLength(scratch);
                if (length != 0.0f) {
                    if (i == 9 || i == 0x13) {
                        blend = 0.7f;
                        link_length = length;
                    } else if (i >= 5 && i < 10) {
                        blend = 0.7f;
                        divisor = IntToFloat(9 - i);
                        link_length = length / divisor;
                    } else if (i >= 0xF) {
                        blend = 0.7f;
                        divisor_b = IntToFloat(0x13 - i);
                        link_length = length / divisor_b;
                    } else {
                        blend = 0.2f;
                    }
                    FastVecScale(scratch, scratch, link_length / length);
                    lerp_vector(link_heading, link_heading, scratch, blend);
                }
            }
        }
        if (i < 10) {
            angle = math_wrap_angle_to_pi(g_tether_l17_wave_phase_b + (float)i * g_tether_wave_step_b);
            wave_amplitude = g_tether_wave_scale_c * math_fast_sin_or_cos_b(math_wrap_angle_to_pi(g_tether_l17_wave_phase_c + (float)i * g_tether_wave_step_c));
            qcopy(&g_tether_l17_rope_points[1][i], &g_tether_l17_rope_points[0][i]);
            wave_height = wave_amplitude * math_fast_sin_or_cos_b(angle) + math_random_signed_float_range(0.0f, 0.1f);
            g_tether_l17_height_table[i] = wave_height;
            g_tether_l17_rope_points[1][i].f[2] = g_tether_l17_rope_points[1][i].f[2] + wave_height;
            {
                float bearing = FastAddRotations(mat_fast_helper_a(segment[0], segment[1]), 1.5707965f);
                {
                    float radial = g_tether_l17_radial_scale * math_fast_sin_or_cos_a(angle);
                    offset[0] = math_fast_sin_or_cos_a(bearing) * radial;
                    offset[1] = math_fast_sin_or_cos_b(bearing) * radial;
                    offset[2] = 0.0f;
                    qcopy_nc(&g_tether_offset_vecs[i], offset);
                }
            }
            FastVecAdd(&g_tether_l17_rope_points[1][i], &g_tether_l17_rope_points[1][i], offset);
        } else {
            mirror_index = 0x15 - i;
            qcopy(&g_tether_l17_rope_points[1][i], &g_tether_l17_rope_points[0][i]);
            g_tether_l17_rope_points[1][i].f[2] = g_tether_l17_rope_points[1][i].f[2] + g_tether_l17_height_table[mirror_index];
            FastVecAdd(&g_tether_l17_rope_points[1][i], &g_tether_l17_rope_points[1][i], &g_tether_offset_vecs[mirror_index]);
            qcopy(offset, &g_tether_offset_vecs[i]);
        }
        if (i >= 2 && (i == 0x13 || !(i & 1))) {
            FastVecSub(work_vec, &g_tether_l17_rope_points[0][i], g_tether_origin_pos);
            if (g_tether_l17_active_flag != 0) {
                float cpj = FastVecDot(work_vec, g_hero_state.ent + 0xE0);
                {
                    char *ax = g_hero_state.ent + 0xE0;
                    FastVecScale(scratch, ax, cpj);
                    FastVecSub(work_vec, work_vec, scratch);
                }
            } else {
                *(int *)&work_vec[2] = 0;
            }
            seg_length = FastVecLength(work_vec);
            if (seg_length == 0.0f)
                work_vec[2] = 1.0f;
            else
                FastVecScale(work_vec, work_vec, 1.0f / seg_length);
            work_vec[3] = 5627.925f;
            qcopy(&hit_desc, work_vec);
            hit_found = CollLine(g_tether_line_start_points[i], &g_tether_l17_rope_points[0][i], 0x10, self, 0);
            if (hit_found != 0) {
                hit_target = g_aim_hit_result.hit;
                if (hit_target != 0) {
                    hit_info = moby_get_private_value_0(hit_target);
                    if (hit_info == 0) {
                        QueueMobyImpact(hit_target, &hit_desc);
                    } else if (hit_target->cls == 0 || hit_target->cls->class_id != 5) {
                        QueueMobyImpact(hit_target, &hit_desc);
                    } else {
                        hit_found = 0;
                        passed_targets[passed_count++] = hit_target;
                        hit_target->f98 = 0;
                    }
                }
                if (hit_found != 0) {
                    qcopy(&g_tether_l17_rope_points[0][i], g_aim_hit_result.pos);
                    {
                        short last = i;
                        rope->point_count = last;
                    }
                    qcopy(rope->end, g_aim_hit_result.pos);
                    if (g_aim_hit_result.hit == 0) {
                        rope->lock_a = 0;
                        rope->u.s.h40 = 0;
                    }
                    break;
                }
            }
        }
    }
    }
    for (passed_index = 0; passed_index < passed_count; passed_index++)
        passed_targets[passed_index]->f98 = passed_targets[passed_index]->cls->f10;
    if (hit_found == 0)
        qcopy(rope->end, &g_tether_hit_pos);
    if (rope->lock_a != 0 && (rope->u.q & 0x0000FFFF0000FFFFUL) == 0) {
        temp_vec = lock_hit.raw;
        FastVecSub(scratch, rope->lock_a->pos, g_tether_origin_pos);
        if (g_tether_l17_active_flag != 0) {
            proj_a = FastVecDot(scratch, g_hero_state.ent + 0xE0);
            FastVecScale(temp_vec, g_hero_state.ent + 0xE0, proj_a);
            FastVecSub(scratch, scratch, temp_vec);
        } else {
            *(int *)&scratch[2] = 0;
        }
        vec_scale_to_length(scratch, scratch, 1.0f);
        scratch[3] = 5627.925f;
        make_hit_descriptor(&lock_hit.a.r, self, 0x210000, scratch, (&g_item_l17_material_table[g_item_slot_to_record.cur])->f70);
        lock_hit.a.r.kind = 5;
        lock_hit.a.r.flag = 3;
        lock_hit.a.r.tag = self->tag;
        hit_kind_a = 5;
        QueueMobyImpact(rope->lock_a, &lock_hit.a.r);
        hit_info_a = moby_get_private_value_0(rope->lock_a);
        if (hit_info_a != 0) {
            if (((short *)hit_info_a)[2] == 1)
                hit_kind_a = 1;
        }
        {
            short result = hit_kind_a;
            rope->u.s.h44 = result;
        }
    }
    if (rope->lock_b != 0 && (rope->u.q & 0xFFFF0000FFFF0000UL) == 0) {
        FastVecSub(scratch, rope->lock_b->pos, g_tether_origin_pos);
        if (g_tether_l17_active_flag != 0) {
            proj_b = FastVecDot(scratch, g_hero_state.ent + 0xE0);
            FastVecScale(lock_hit.raw, g_hero_state.ent + 0xE0, proj_b);
            FastVecSub(scratch, scratch, lock_hit.raw);
        } else {
            *(int *)&scratch[2] = 0;
        }
        vec_scale_to_length(scratch, scratch, 1.0f);
        scratch[3] = 5627.925f;
        make_hit_descriptor(&lock_hit.b.r, self, 0x210000, scratch, (&g_item_l17_material_table[g_item_slot_to_record.cur])->f70);
        lock_hit.b.r.kind = 5;
        lock_hit.b.r.flag = 3;
        lock_hit.b.r.tag = self->tag;
        hit_kind_b = 5;
        QueueMobyImpact(rope->lock_b, &lock_hit.b.r);
        hit_info_b = moby_get_private_value_0(rope->lock_b);
        if (hit_info_b != 0) {
            if (((short *)hit_info_b)[2] == 1)
                hit_kind_b = 1;
        }
        {
            short result = hit_kind_b;
            rope->u.s.h46 = result;
        }
    }
    /* Four crackling sparks of five points each, two at the start of the chain and two at its
       end. */
    for (k = 0; k < 4; k++) {
        if (k < 2) {
            {
                float *from = rope->start;
                qcopy(lock_hit.raw, from);
            }
            spark_size = 0.4f;
        } else {
            qcopy(lock_hit.raw, rope->end);
            spark_size = 0.5f;
        }
        if (FastDecTimer(&g_tether_slot_timer[k]) != 0) {
            g_tether_slot_timer[k] = g_tether_slot_timer_reset[k];
            g_tether_l17_slot_fade[k] = 0;
            angle0 = math_random_signed_float_range(0.52359885f, 1.0471977f);
            angle1 = math_random_float_range(-1.0471977f, 0.17453295f);
            FastVecScale(scratch, direction, spark_size);
            math_apply_axis_rotation_to_quat(scratch, scratch, g_tether_axis_vectors, angle1);
            math_apply_axis_rotation_to_quat(scratch, scratch, g_tether_axis_vectors + 0x10, angle0);
            qcopy(&g_tether_l17_node_table[k].v[0], lock_hit.raw);
            spark_sign = 1.0f;
            FastVecAdd(&g_tether_l17_node_table[k].v[1], lock_hit.raw, scratch);
            for (link_index = 2; link_index < 5; link_index++) {
                FastVecSub(lock_hit.raw + 4, &g_tether_link_point_table[k].p[link_index - 1], g_tether_origin_pos);
                spark_amount = math_random_float_range(0.17453295f, 0.9599312f) * spark_sign;
                spark_sign = -spark_sign;
                math_apply_axis_rotation_to_quat(scratch, scratch, lock_hit.raw + 4, spark_amount);
                FastVecAdd(g_tether_l17_node_table[k].v + link_index, &g_tether_link_point_table[k].p[link_index - 1], scratch);
            }
        } else {
            for (point_index = 1; point_index < 5; point_index++) {
                raw = node_offsets[point_index];
                FastVecSub(raw, g_tether_l17_node_table[k].v + point_index, &g_tether_link_point_table[k].p[point_index - 1]);
                raw[0] = raw[0] + math_random_signed_float_range(0.0f, 0.1f);
                raw[1] = raw[1] + math_random_signed_float_range(0.0f, 0.1f);
                raw[2] = raw[2] + math_random_signed_float_range(0.0f, 0.1f);
            }
            qcopy(&g_tether_l17_node_table[k].v[0], lock_hit.raw);
            for (point_index = 1; point_index < 5; point_index++)
                FastVecAdd(g_tether_l17_node_table[k].v + point_index, &g_tether_link_point_table[k].p[point_index - 1], node_offsets[point_index]);
            {
                int x = g_tether_slot_x[k];
                int y = g_tether_slot_timer[k];
                if (x < y)
                    x = y - x;
                else
                    x = x - y;
                spark_amount = IntToFloat(x);
                spark_amount = spark_amount / IntToFloat(0xF);
            }
            {
                fade = FloatToInt((1.0f - spark_amount) * 32.0f);
                g_tether_l17_slot_fade[k] = fade;
            }
        }
    }
    {
        angle0 = math_random_signed_float_range(0.52359885f, 1.0471977f);
        angle1 = math_random_float_range(-0.52359885f, 1.0471977f);
        FastVecScale(scratch, direction, g_tether_l17_vec_scale);
        math_apply_axis_rotation_to_quat(scratch, scratch, g_tether_axis_vectors, angle1);
        math_apply_axis_rotation_to_quat(scratch, scratch, g_tether_axis_vectors + 0x10, angle0);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        flare_size = math_random_float_range(0.2f, 0.6f);
        part_spawn_ground_effect(rope, 0xF, flare_size * 0.3f, flare_size, g_tether_flare_color | 0x7F000000, 0, spin, scratch, 1, 0.0f);
        spin = -spin;
        part_spawn_ground_effect(rope, 0xF, flare_size * 0.15f, flare_size * 0.5f, 0x307F7F7F, 0, spin, scratch, 1, 0.0f);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        flare_size = math_random_float_range(0.15f, 3.0f);
        part_spawn_ground_effect(rope->end, 0xC, flare_size * 0.1f, flare_size, g_tether_flare_color | 0x7F000000, 0, spin, g_effect_color_params, 1, 0.0f);
    }
}

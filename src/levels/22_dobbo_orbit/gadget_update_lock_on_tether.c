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
extern Slot g_weapon_l22_table[];
extern Cam g_hero_state;
extern char g_tether_axis_vectors[];
extern int g_hero_flag_a;
extern float g_effect_position_params[] MACRO_ADDR;
extern int g_tether_l22_timer;
extern short g_tether_dot_timers[] MACRO_ADDR;
extern short g_tether_dot_fades[] MACRO_ADDR;
extern short g_tether_dot_timer_resets[] MACRO_ADDR;
extern short g_tether_dot_x_positions[] MACRO_ADDR;
extern float g_hero_l22_state_block[];
extern char g_tether_origin[];
/* The collision query's result: what the segment hit, and where. */
typedef struct HitResult {
    Tgt *hit;                           /* 0x0 */
    int pad;
    float pos[4];                       /* 0x8 */
} HitResult;
extern HitResult g_collision_l22_hit;
extern Tgt *g_nearby_l22_moby_list[];
extern float g_tether_l22_ray_starts[][4], g_tether_l22_ray_offsets[][4];
extern Vec g_tether_l22_points[2][20];
extern V4 g_tether_l22_anchor_vec;
extern float g_tether_l22_heights[];
extern Vec g_tether_l22_point_offsets[];
extern float g_tether_l22_height_offsets[];
typedef struct { V4 v[5]; } Node5;
typedef struct { V4 hdr; V4 p[4]; } Hdr5;
extern Hdr5 g_tether_l22_segment_headers[];
extern Node5 g_tether_l22_nodes[];

extern float g_lock_on_reach_distance __attribute__((sda));
extern float g_lock_on_max_angle_a __attribute__((sda));
extern float g_lock_on_max_angle_b __attribute__((sda));
extern float g_tether_wave_height_step __attribute__((sda));
extern float g_tether_l22_wave_amp_start __attribute__((sda));
extern float g_tether_l22_wave_amp_end __attribute__((sda));
extern float g_tether_l22_wave_height_phase __attribute__((sda));
extern float g_tether_l22_wave_height_speed __attribute__((sda));
extern float g_tether_l22_spiral_phase __attribute__((sda));
extern float g_tether_l22_spiral_speed __attribute__((sda));
extern float g_tether_l22_spiral_step __attribute__((sda));
extern float g_tether_side_amp __attribute__((sda));
extern float g_tether_l22_radial_scale __attribute__((sda));
extern float g_tether_side_phase __attribute__((sda));
extern float g_tether_side_speed __attribute__((sda));
extern float g_tether_side_step __attribute__((sda));
extern float g_tether_l22_noise_min __attribute__((sda));
extern float g_tether_l22_noise_max __attribute__((sda));
extern float g_tether_l22_vector_scale __attribute__((sda));
extern float g_lock_on_angle_score_weight __attribute__((sda));
extern int g_tether_l22_ground_effect_color __attribute__((sda));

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

/* Updates the lock-on tether every frame: it picks up to two targets, bends the chain of points toward them, and creates the glow and sparks. */
void gadget_l22_update_lock_on_tether(Moby *moby)
{
    int dual_lock = g_weapon_l22_table[g_item_slot_to_record.cur].on != 0;
    float point_spacing = g_lock_on_reach_distance * 0.05f;
    Rope *rope = moby->rope;
    float lock_point_a[4] __attribute__((aligned(16)));
    float lock_point_b[4] __attribute__((aligned(16)));
    float work_vec[4] __attribute__((aligned(16)));
    Hit hit_desc __attribute__((aligned(16)));
    float beam_direction[4] __attribute__((aligned(16)));
    float from_root[4] __attribute__((aligned(16)));
    float link[4] __attribute__((aligned(16)));
    float link_direction[4] __attribute__((aligned(16)));
    float ripple_offset[4] __attribute__((aligned(16)));
    Tgt *skipped_targets[128];
    float scratch[4] __attribute__((aligned(16)));
    union {
        float q[16];
        struct { Hit r; } b;
        struct { float pad[4]; Hit r; } a;
    } hb __attribute__((aligned(16)));
    float jitter_offsets[5][4] __attribute__((aligned(16)));
    Tgt *best_target = 0, *second_target = 0;
    int line_hit, skipped_count;
    float best_score = 0.0f, second_score = 0.0f;
    float first_length;
    float spread_angle_a, spread_angle_b;
    int restore_index;
    Tgt *candidate;
    int candidate_index;
    float lateral_distance, heading_error, side_angle, side_dot, side_length, score, along_aim, angle_closeness, distance_closeness;
    float first_distance;
    float *lock_info_a, *lock_info_b;
    Tgt *target_a, *target_b;
    float to_target_length, blend;
    float amp, height, spiral_angle, previous_height, links_left;
    int mirror_index;
    Tgt *struck;
    float *struck_info;
    float *tv, along_a, *impact_info_a;
    int rehit_delay_a;
    float along_b, *impact_info_b;
    int rehit_delay_b;
    float bolt_scale, kf, bend_sign;
    int joint, jitter_joint;
    float *offset;
    int spin;
    float spark_size, end_links_left;
    Vec *previous_point;
    float along_aim_side, radial_length;
    /* Declared here, not in its block: k's pseudo number sets the bucket of k + 1 in the
       gcse hash, which orders the spill slots at 0x394 and 0x398. */
    short fade;
    int k;

    g_tether_l22_wave_height_phase = FastAddRotations(g_tether_l22_wave_height_phase, g_tether_l22_wave_height_speed);
    g_tether_l22_spiral_phase = fast_subtract_rotations(g_tether_l22_spiral_phase, g_tether_l22_spiral_speed);
    g_tether_side_phase = FastAddRotations(g_tether_side_phase, g_tether_side_speed);

    if (rope->lockA == 0 || (dual_lock && rope->lockB == 0)) {
        if (rope->lockB != 0) {
            rope->lockA = rope->lockB;
            rope->u.s.h40 = rope->u.s.h42;
            rope->lockB = 0;
            rope->u.s.h42 = 0;
        } else {
            candidate_index = 0;
            for (candidate = g_nearby_l22_moby_list[0]; candidate != 0; candidate = g_nearby_l22_moby_list[++candidate_index]) {
                if (candidate != rope->lockA && candidate != rope->lockB) {
                    if (candidate != 0 && candidate->cls != 0 && candidate->cls->id == 5) {
                        if (candidate->kind != 0xFE) {
                        if (candidate->kind != 0xFD) {
                            if (moby_get_private_value_0(candidate) != 0) {
                                FastVecSub(lock_point_a, candidate->pos, rope);
                                if (g_hero_flag_a != 0) {
                                    along_aim = FastVecDot(lock_point_a, g_hero_state.ent + 0xE0);
                                    FastVecScale(lock_point_b, g_hero_state.ent + 0xE0, along_aim);
                                    FastVecSub(work_vec, lock_point_a, lock_point_b);
                                    lateral_distance = FastVecLength(work_vec);
                                } else {
                                    lateral_distance = vec_length_xy(lock_point_a);
                                }
                                if (!(g_lock_on_reach_distance < lateral_distance)) {
                                    heading_error = FastDiffRots(g_hero_l22_state_block[0x158 / 4], mat_fast_helper_a(candidate->pos[0] - g_hero_l22_state_block[0x140 / 4], candidate->pos[1] - g_hero_l22_state_block[0x144 / 4]));
                                    if (!(g_lock_on_max_angle_b < heading_error)) {
                                        /* Dead on every path, but retail keeps it: the zero is reused by the
                                           `side_length` test below ($f21, c.eq.s). */
                                        side_angle = 0.0f;
                                        if (g_hero_flag_a != 0) {
                                            FastVecSub(lock_point_b, candidate->pos, &g_hero_state.x);
                                            along_aim_side = FastVecDot(lock_point_b, g_hero_state.ent + 0xE0);
                                            FastVecScale(work_vec, g_hero_state.ent + 0xE0, along_aim_side);
                                            FastVecSub(lock_point_b, lock_point_b, work_vec);
                                            side_dot = FastVecDot(lock_point_b, g_hero_state.ent + 0xC0);
                                            side_length = FastVecLength(lock_point_b);
                                            if (side_length == 0.0f)
                                                continue;
                                            side_angle = 1.5707964f - math_fast_angle_helper(side_dot / side_length);
                                        } else {
                                            side_angle = FastDiffRots(mat_fast_helper_a(candidate->pos[0] - g_hero_state.x, candidate->pos[1] - g_hero_state.y), g_hero_state.f98);
                                        }
                                            if (!(g_lock_on_max_angle_a < side_angle)) {
                                                angle_closeness = (g_lock_on_max_angle_b - heading_error) / g_lock_on_max_angle_b;
                                                distance_closeness = (g_lock_on_reach_distance - lateral_distance) / g_lock_on_reach_distance;
                                                score = angle_closeness * g_lock_on_angle_score_weight + distance_closeness;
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
        if (rope->lockA != 0) {
            second_target = best_target;
        } else {
            rope->lockA = best_target;
            rope->u.s.h40 = 0;
            if (math_fast_float_d(&g_tether_l22_timer) != 0)
                g_tether_l22_timer = 0xA;
        }
    }
    if (second_target != 0 && dual_lock) {
        first_distance = fast_vec_dist(rope, best_target->pos);
        if (first_distance < g_lock_on_reach_distance && first_distance + fast_vec_dist(best_target->pos, second_target->pos) < g_lock_on_reach_distance) {
            rope->u.s.h42 = 0;
            rope->lockB = second_target;
        }
    }
    first_length = 0.0f;
    if (rope->lockA != 0) {
        lock_info_a = moby_get_private_value_0(rope->lockA);
        target_a = rope->lockA;
        qcopy(lock_point_a, target_a->pos);
        FastVecScale(lock_point_b, (char *)target_a + 0xE0, lock_info_a[4]);
        FastVecAdd(lock_point_a, lock_point_a, lock_point_b);
        first_length = fast_vec_dist(rope, lock_point_a);
        point_spacing = first_length * 0.05f;
    }
    if (rope->lockB != 0) {
        lock_info_b = moby_get_private_value_0(rope->lockB);
        target_b = rope->lockB;
        qcopy(lock_point_b, target_b->pos);
        FastVecScale(work_vec, (char *)target_b + 0xE0, lock_info_b[4]);
        FastVecAdd(lock_point_b, lock_point_b, work_vec);
        point_spacing = (fast_vec_dist(lock_point_a, lock_point_b) + first_length) * 0.05f;
    }
    if (dual_lock)
        g_tether_l22_ground_effect_color = 0x207F20;
    else
        g_tether_l22_ground_effect_color = 0x7F2020;
    vec_clear_128(work_vec);
    make_hit_descriptor(&hit_desc, moby, 0x210000, work_vec, (&g_weapon_l22_table[g_item_slot_to_record.cur])->f70);
    hit_desc.kind = 5;
    hit_desc.flag = 1;
    hit_desc.tag = moby->tag;
    rope->count = 0x14;
    coll_process_hit(rope, 0x10, g_hero_state.ent, &hit_desc, 0.3f);
    FastVecSub(beam_direction, rope->end, rope);
    vec_scale_to_length(beam_direction, beam_direction, 1.0f);
    if (rope->lockA != 0 || rope->lockB != 0) {
        FastVecCross(from_root, beam_direction, (char *)&g_hero_state + 0x2C0);
        math_apply_axis_rotation_to_quat(beam_direction, beam_direction, from_root, 0.17453295f);
    }
    line_hit = 0;
    FastVecScale(link_direction, beam_direction, point_spacing);
    skipped_count = 0;
    /* These named pointers, and the short locals below, are live but also steer: each adds
       insns that exist at gcse and die later (asm operands keep the copy; the sign extension
       dies at combine). gcse's hash needs 677 buckets, max_cuid >= 1352, for retail's spill
       slots. See F4 in docs/contributing/matching-blockers.md. */
    {
        float *anchor = rope->start;
        qcopy(&g_tether_l22_points[0][0], anchor);
    }
    {
        float *anchor = rope->start;
        qcopy(&g_tether_l22_points[1][0], anchor);
    }
    {
    int i;
    for (i = 1; i < 20; i++) {
        amp = g_tether_l22_wave_amp_start + (g_tether_l22_wave_amp_end - g_tether_l22_wave_amp_start) * (IntToFloat(i) * 0.05f);
        height = amp * math_fast_sin_or_cos_b(math_wrap_angle_to_pi(g_tether_l22_wave_height_phase + (float)i * g_tether_wave_height_step));
        height += math_random_signed_float_range(g_tether_l22_noise_min, g_tether_l22_noise_max);
        previous_height = g_tether_l22_heights[i];
        g_tether_l22_heights[i] = height;
        g_tether_l22_points[0][i].f[2] = g_tether_l22_points[0][i].f[2] - previous_height;
        vec_transform_or_copy(&g_tether_l22_points[0][i], &g_tether_l22_points[0][i]);
        FastVecSub(from_root, &g_tether_l22_points[0][i], g_tether_l22_ray_offsets[i]);
        lerp_vector(link, from_root, link_direction, 0.85f);
        {
            float link_length = FastVecLength(link);
            if (link_length == 0.0f) {
                previous_point = &g_tether_l22_points[0][i - 1];
                qcopy(&g_tether_l22_points[0][i], previous_point);
            } else {
                FastVecScale(link, link, point_spacing / link_length);
                FastVecAdd(&g_tether_l22_points[0][i], g_tether_l22_ray_offsets[i], link);
                qcopy(link_direction, link);
            }
        }
        g_tether_l22_points[0][i].f[2] = g_tether_l22_points[0][i].f[2] + height;
        FastVecSub(from_root, &g_tether_l22_points[0][i], g_tether_l22_ray_offsets[i]);
        if (rope->lockA != 0) {
            if (!dual_lock || rope->lockB == 0) {
                FastVecSub(scratch, lock_point_a, &g_tether_l22_points[0][i]);
                to_target_length = FastVecLength(scratch);
                if (to_target_length != 0.0f) {
                    if (i == 0x13) {
                        blend = 0.5f;
                        point_spacing = to_target_length;
                    } else if (i >= 0x10) {
                        blend = 0.5f;
                        links_left = IntToFloat(0x13 - i);
                        point_spacing = to_target_length / links_left;
                    } else {
                        blend = 0.1f;
                    }
                    FastVecScale(scratch, scratch, point_spacing / to_target_length);
                    lerp_vector(link_direction, link_direction, scratch, blend);
                }
            } else {
                if (i >= 10)
                    FastVecSub(scratch, lock_point_b, &g_tether_l22_points[0][i]);
                else
                    FastVecSub(scratch, lock_point_a, &g_tether_l22_points[0][i]);
                to_target_length = FastVecLength(scratch);
                if (to_target_length != 0.0f) {
                    if (i == 9 || i == 0x13) {
                        blend = 0.7f;
                        point_spacing = to_target_length;
                    } else if (i >= 5 && i < 10) {
                        blend = 0.7f;
                        links_left = IntToFloat(9 - i);
                        point_spacing = to_target_length / links_left;
                    } else if (i >= 0xF) {
                        blend = 0.7f;
                        end_links_left = IntToFloat(0x13 - i);
                        point_spacing = to_target_length / end_links_left;
                    } else {
                        blend = 0.2f;
                    }
                    FastVecScale(scratch, scratch, point_spacing / to_target_length);
                    lerp_vector(link_direction, link_direction, scratch, blend);
                }
            }
        }
        if (i < 10) {
            spiral_angle = math_wrap_angle_to_pi(g_tether_l22_spiral_phase + (float)i * g_tether_l22_spiral_step);
            amp = g_tether_side_amp * math_fast_sin_or_cos_b(math_wrap_angle_to_pi(g_tether_side_phase + (float)i * g_tether_side_step));
            qcopy(&g_tether_l22_points[1][i], &g_tether_l22_points[0][i]);
            height = amp * math_fast_sin_or_cos_b(spiral_angle) + math_random_signed_float_range(0.0f, 0.1f);
            g_tether_l22_height_offsets[i] = height;
            g_tether_l22_points[1][i].f[2] = g_tether_l22_points[1][i].f[2] + height;
            {
                float bearing = FastAddRotations(mat_fast_helper_a(from_root[0], from_root[1]), 1.5707965f);
                {
                    float radial = g_tether_l22_radial_scale * math_fast_sin_or_cos_a(spiral_angle);
                    ripple_offset[0] = math_fast_sin_or_cos_a(bearing) * radial;
                    ripple_offset[1] = math_fast_sin_or_cos_b(bearing) * radial;
                    ripple_offset[2] = 0.0f;
                    qcopy_nc(&g_tether_l22_point_offsets[i], ripple_offset);
                }
            }
            FastVecAdd(&g_tether_l22_points[1][i], &g_tether_l22_points[1][i], ripple_offset);
        } else {
            mirror_index = 0x15 - i;
            qcopy(&g_tether_l22_points[1][i], &g_tether_l22_points[0][i]);
            g_tether_l22_points[1][i].f[2] = g_tether_l22_points[1][i].f[2] + g_tether_l22_height_offsets[mirror_index];
            FastVecAdd(&g_tether_l22_points[1][i], &g_tether_l22_points[1][i], &g_tether_l22_point_offsets[mirror_index]);
            qcopy(ripple_offset, &g_tether_l22_point_offsets[i]);
        }
        if (i >= 2 && (i == 0x13 || !(i & 1))) {
            FastVecSub(work_vec, &g_tether_l22_points[0][i], g_tether_origin);
            if (g_hero_flag_a != 0) {
                float along_aim_point = FastVecDot(work_vec, g_hero_state.ent + 0xE0);
                {
                    char *aim_axis = g_hero_state.ent + 0xE0;
                    FastVecScale(scratch, aim_axis, along_aim_point);
                    FastVecSub(work_vec, work_vec, scratch);
                }
            } else {
                *(int *)&work_vec[2] = 0;
            }
            radial_length = FastVecLength(work_vec);
            if (radial_length == 0.0f)
                work_vec[2] = 1.0f;
            else
                FastVecScale(work_vec, work_vec, 1.0f / radial_length);
            work_vec[3] = 5627.925f;
            qcopy(&hit_desc, work_vec);
            line_hit = CollLine(g_tether_l22_ray_starts[i], &g_tether_l22_points[0][i], 0x10, moby, 0);
            if (line_hit != 0) {
                struck = g_collision_l22_hit.hit;
                if (struck != 0) {
                    struck_info = moby_get_private_value_0(struck);
                    if (struck_info == 0) {
                        QueueMobyImpact(struck, &hit_desc);
                    } else if (struck->cls == 0 || struck->cls->id != 5) {
                        QueueMobyImpact(struck, &hit_desc);
                    } else {
                        line_hit = 0;
                        skipped_targets[skipped_count++] = struck;
                        struck->f98 = 0;
                    }
                }
                if (line_hit != 0) {
                    qcopy(&g_tether_l22_points[0][i], g_collision_l22_hit.pos);
                    {
                        short last = i;
                        rope->count = last;
                    }
                    qcopy(rope->end, g_collision_l22_hit.pos);
                    if (g_collision_l22_hit.hit == 0) {
                        rope->lockA = 0;
                        rope->u.s.h40 = 0;
                    }
                    break;
                }
            }
        }
    }
    }
    for (restore_index = 0; restore_index < skipped_count; restore_index++)
        skipped_targets[restore_index]->f98 = skipped_targets[restore_index]->cls->f10;
    if (line_hit == 0)
        qcopy(rope->end, &g_tether_l22_anchor_vec);
    if (rope->lockA != 0 && (rope->u.q & 0x0000FFFF0000FFFFUL) == 0) {
        tv = hb.q;
        FastVecSub(scratch, rope->lockA->pos, g_tether_origin);
        if (g_hero_flag_a != 0) {
            along_a = FastVecDot(scratch, g_hero_state.ent + 0xE0);
            FastVecScale(tv, g_hero_state.ent + 0xE0, along_a);
            FastVecSub(scratch, scratch, tv);
        } else {
            *(int *)&scratch[2] = 0;
        }
        vec_scale_to_length(scratch, scratch, 1.0f);
        scratch[3] = 5627.925f;
        make_hit_descriptor(&hb.a.r, moby, 0x210000, scratch, (&g_weapon_l22_table[g_item_slot_to_record.cur])->f70);
        hb.a.r.kind = 5;
        hb.a.r.flag = 3;
        hb.a.r.tag = moby->tag;
        rehit_delay_a = 5;
        QueueMobyImpact(rope->lockA, &hb.a.r);
        impact_info_a = moby_get_private_value_0(rope->lockA);
        if (impact_info_a != 0) {
            if (((short *)impact_info_a)[2] == 1)
                rehit_delay_a = 1;
        }
        {
            short result = rehit_delay_a;
            rope->u.s.h44 = result;
        }
    }
    if (rope->lockB != 0 && (rope->u.q & 0xFFFF0000FFFF0000UL) == 0) {
        FastVecSub(scratch, rope->lockB->pos, g_tether_origin);
        if (g_hero_flag_a != 0) {
            along_b = FastVecDot(scratch, g_hero_state.ent + 0xE0);
            FastVecScale(hb.q, g_hero_state.ent + 0xE0, along_b);
            FastVecSub(scratch, scratch, hb.q);
        } else {
            *(int *)&scratch[2] = 0;
        }
        vec_scale_to_length(scratch, scratch, 1.0f);
        scratch[3] = 5627.925f;
        make_hit_descriptor(&hb.b.r, moby, 0x210000, scratch, (&g_weapon_l22_table[g_item_slot_to_record.cur])->f70);
        hb.b.r.kind = 5;
        hb.b.r.flag = 3;
        hb.b.r.tag = moby->tag;
        rehit_delay_b = 5;
        QueueMobyImpact(rope->lockB, &hb.b.r);
        impact_info_b = moby_get_private_value_0(rope->lockB);
        if (impact_info_b != 0) {
            if (((short *)impact_info_b)[2] == 1)
                rehit_delay_b = 1;
        }
        {
            short result = rehit_delay_b;
            rope->u.s.h46 = result;
        }
    }
    /* Four crackling arcs of five points: two start at the hand and two at the far end. */
    for (k = 0; k < 4; k++) {
        if (k < 2) {
            {
                float *from = rope->start;
                qcopy(hb.q, from);
            }
            bolt_scale = 0.4f;
        } else {
            qcopy(hb.q, rope->end);
            bolt_scale = 0.5f;
        }
        if (FastDecTimer(&g_tether_dot_timers[k]) != 0) {
            g_tether_dot_timers[k] = g_tether_dot_timer_resets[k];
            g_tether_dot_fades[k] = 0;
            spread_angle_a = math_random_signed_float_range(0.52359885f, 1.0471977f);
            spread_angle_b = math_random_float_range(-1.0471977f, 0.17453295f);
            FastVecScale(scratch, beam_direction, bolt_scale);
            math_apply_axis_rotation_to_quat(scratch, scratch, g_tether_axis_vectors, spread_angle_b);
            math_apply_axis_rotation_to_quat(scratch, scratch, g_tether_axis_vectors + 0x10, spread_angle_a);
            qcopy(&g_tether_l22_nodes[k].v[0], hb.q);
            bend_sign = 1.0f;
            FastVecAdd(&g_tether_l22_nodes[k].v[1], hb.q, scratch);
            for (joint = 2; joint < 5; joint++) {
                FastVecSub(hb.q + 4, &g_tether_l22_segment_headers[k].p[joint - 1], g_tether_origin);
                kf = math_random_float_range(0.17453295f, 0.9599312f) * bend_sign;
                bend_sign = -bend_sign;
                math_apply_axis_rotation_to_quat(scratch, scratch, hb.q + 4, kf);
                FastVecAdd(g_tether_l22_nodes[k].v + joint, &g_tether_l22_segment_headers[k].p[joint - 1], scratch);
            }
        } else {
            for (jitter_joint = 1; jitter_joint < 5; jitter_joint++) {
                offset = jitter_offsets[jitter_joint];
                FastVecSub(offset, g_tether_l22_nodes[k].v + jitter_joint, &g_tether_l22_segment_headers[k].p[jitter_joint - 1]);
                offset[0] = offset[0] + math_random_signed_float_range(0.0f, 0.1f);
                offset[1] = offset[1] + math_random_signed_float_range(0.0f, 0.1f);
                offset[2] = offset[2] + math_random_signed_float_range(0.0f, 0.1f);
            }
            qcopy(&g_tether_l22_nodes[k].v[0], hb.q);
            for (jitter_joint = 1; jitter_joint < 5; jitter_joint++)
                FastVecAdd(g_tether_l22_nodes[k].v + jitter_joint, &g_tether_l22_segment_headers[k].p[jitter_joint - 1], jitter_offsets[jitter_joint]);
            {
                int frames_apart = g_tether_dot_x_positions[k];
                int timer_value = g_tether_dot_timers[k];
                if (frames_apart < timer_value)
                    frames_apart = timer_value - frames_apart;
                else
                    frames_apart = frames_apart - timer_value;
                kf = IntToFloat(frames_apart);
                kf = kf / IntToFloat(0xF);
            }
            {
                fade = FloatToInt((1.0f - kf) * 32.0f);
                g_tether_dot_fades[k] = fade;
            }
        }
    }
    {
        spread_angle_a = math_random_signed_float_range(0.52359885f, 1.0471977f);
        spread_angle_b = math_random_float_range(-0.52359885f, 1.0471977f);
        FastVecScale(scratch, beam_direction, g_tether_l22_vector_scale);
        math_apply_axis_rotation_to_quat(scratch, scratch, g_tether_axis_vectors, spread_angle_b);
        math_apply_axis_rotation_to_quat(scratch, scratch, g_tether_axis_vectors + 0x10, spread_angle_a);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        spark_size = math_random_float_range(0.2f, 0.6f);
        part_spawn_ground_effect(rope, 0xF, spark_size * 0.3f, spark_size, g_tether_l22_ground_effect_color | 0x7F000000, 0, spin, scratch, 1, 0.0f);
        spin = -spin;
        part_spawn_ground_effect(rope, 0xF, spark_size * 0.15f, spark_size * 0.5f, 0x307F7F7F, 0, spin, scratch, 1, 0.0f);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        spark_size = math_random_float_range(0.15f, 3.0f);
        part_spawn_ground_effect(rope->end, 0xC, spark_size * 0.1f, spark_size, g_tether_l22_ground_effect_color | 0x7F000000, 0, spin, g_effect_position_params, 1, 0.0f);
    }
}

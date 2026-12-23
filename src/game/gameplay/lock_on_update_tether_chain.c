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
    float facing_yaw;
    char pad2[0x2290 - 0x9C];
    char *hero_moby;
} Cam;

typedef struct Level { char pad0[0x12]; unsigned char cur; } Level;
typedef struct Slot { char pad0[4]; unsigned char two_targets; char pad1[0x70 - 5]; float f70; char pad2[0xE0 - 0x74]; } Slot;

extern Level g_item_slot_to_record;
extern Slot g_weapon_table[];
extern Cam g_hero_state;
extern char g_tether_axis_vectors[];
extern int g_ground_check_inhibit;
extern float g_default_effect_vector[] MACRO_ADDR;
extern int g_tether_timer;
extern short g_tether_slot_timers[] MACRO_ADDR;
extern short g_tether_slot_fade[] MACRO_ADDR;
extern short g_tether_reset_times[] MACRO_ADDR;
extern short g_tether_x_offsets[] MACRO_ADDR;
extern float g_active_camera[];
extern char g_camera_eye_state[];
/* The collision query's result: what the segment hit, and where. */
typedef struct HitResult {
    Tgt *hit;                           /* 0x0 */
    int pad;
    float pos[4];                       /* 0x8 */
} HitResult;
extern HitResult g_hit_result;
extern Tgt *g_target_list[];
extern float g_tether_chain_points[][4], g_tether_chain_steps[][4];
extern Vec g_tether_chain_positions[2][20];
extern V4 g_tether_chain_anchor;
extern float g_tether_chain_heights[];
extern Vec g_tether_chain_offsets[];
extern float g_tether_chain_mirror_heights[];
typedef struct { V4 v[5]; } Node5;
typedef struct { V4 hdr; V4 p[4]; } Hdr5;
extern Hdr5 g_tether_hit_headers[];
extern Node5 g_tether_hit_nodes[];

extern float g_tether_reach __attribute__((sda));
extern float g_tether_side_limit __attribute__((sda));
extern float g_tether_angle_limit __attribute__((sda));
extern float g_tether_height_phase_step __attribute__((sda));
extern float g_tether_amp_start __attribute__((sda));
extern float g_tether_amp_end __attribute__((sda));
extern float g_tether_height_phase __attribute__((sda));
extern float g_tether_height_phase_speed __attribute__((sda));
extern float g_tether_angle_phase __attribute__((sda));
extern float g_tether_angle_phase_speed __attribute__((sda));
extern float g_tether_angle_step __attribute__((sda));
extern float g_tether_wave_amp __attribute__((sda));
extern float g_tether_radial_scale __attribute__((sda));
extern float g_tether_wave_phase __attribute__((sda));
extern float g_tether_wave_phase_speed __attribute__((sda));
extern float g_tether_wave_step __attribute__((sda));
extern float g_tether_jitter_min __attribute__((sda));
extern float g_tether_jitter_max __attribute__((sda));
extern float g_tether_scratch_scale __attribute__((sda));
extern float g_tether_angle_weight __attribute__((sda));
extern int g_beam_halo_color __attribute__((sda));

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

/* Moves the tether chain from the player's hand to the best locked-on target, or two targets. Also updates the glow spots and sparks. */
void lock_on_update_tether_chain(Moby *self)
{
    int can_lock_two = g_weapon_table[g_item_slot_to_record.cur].two_targets != 0;
    float reach = g_tether_reach * 0.05f;
    Rope *tether = self->rope;
    float lock_point_a[4] __attribute__((aligned(16)));
    float lock_point_b[4] __attribute__((aligned(16)));
    float scratch_b[4] __attribute__((aligned(16)));
    Hit hit_descriptor __attribute__((aligned(16)));
    float tether_dir[4] __attribute__((aligned(16)));
    float segment_delta[4] __attribute__((aligned(16)));
    float step_vec[4] __attribute__((aligned(16)));
    float last_step[4] __attribute__((aligned(16)));
    float radial_offset[4] __attribute__((aligned(16)));
    Tgt *passed_targets[128];
    float scratch_a[4] __attribute__((aligned(16)));
    union {
        float q[16];
        struct { Hit r; } b;
        struct { float pad[4]; Hit r; } a;
    } hit_buffer __attribute__((aligned(16)));
    float arc_offsets[5][4] __attribute__((aligned(16)));
    Tgt *best_target = 0, *second_target = 0;
    int hit_something, passed_count;
    float best_score = 0.0f, second_score = 0.0f;
    float first_length;
    float angle0, angle1;
    int passed_index;
    Tgt *candidate;
    int target_index;
    float flat_distance, camera_angle_diff, facing_angle_diff, forward_dot, flat_length, score, up_component, angle_score, distance_score;
    float first_distance;
    float *pvars_a, *pvars_b;
    Tgt *target_a, *target_b;
    float distance_to_lock, blend;
    float amplitude, height_offset, angle, previous_height, segments_left;
    int mirror_index;
    Tgt *hit_target;
    float *hit_target_pvars;
    float *up_part, up_dot_a, *hit_pvars_a;
    int hit_frames_a;
    float up_dot_b, *hit_pvars_b;
    int hit_frames_b;
    float arc_reach, arc_fraction, side_sign;
    int j1, j2;
    float *arc_offset;
    int spark_spin;
    float spark_size, tail_segments_left;
    Vec *prev;
    float hero_up_component, view_length;
    /* Declared here, not in its block: k's pseudo number sets the bucket of k + 1 in the
       gcse hash, which orders the spill slots at 0x394 and 0x398. */
    short fade;
    int k;

    g_tether_height_phase = FastAddRotations(g_tether_height_phase, g_tether_height_phase_speed);
    g_tether_angle_phase = fast_subtract_rotations(g_tether_angle_phase, g_tether_angle_phase_speed);
    g_tether_wave_phase = FastAddRotations(g_tether_wave_phase, g_tether_wave_phase_speed);

    if (tether->lockA == 0 || (can_lock_two && tether->lockB == 0)) {
        if (tether->lockB != 0) {
            tether->lockA = tether->lockB;
            tether->u.s.h40 = tether->u.s.h42;
            tether->lockB = 0;
            tether->u.s.h42 = 0;
        } else {
            target_index = 0;
            for (candidate = g_target_list[0]; candidate != 0; candidate = g_target_list[++target_index]) {
                if (candidate != tether->lockA && candidate != tether->lockB) {
                    if (candidate != 0 && candidate->cls != 0 && candidate->cls->id == 5) {
                        if (candidate->kind != 0xFE) {
                        if (candidate->kind != 0xFD) {
                            if (moby_get_private_value_0(candidate) != 0) {
                                FastVecSub(lock_point_a, candidate->pos, tether);
                                if (g_ground_check_inhibit != 0) {
                                    up_component = FastVecDot(lock_point_a, g_hero_state.hero_moby + 0xE0);
                                    FastVecScale(lock_point_b, g_hero_state.hero_moby + 0xE0, up_component);
                                    FastVecSub(scratch_b, lock_point_a, lock_point_b);
                                    flat_distance = FastVecLength(scratch_b);
                                } else {
                                    flat_distance = vec_length_xy(lock_point_a);
                                }
                                if (!(g_tether_reach < flat_distance)) {
                                    camera_angle_diff = FastDiffRots(g_active_camera[0x158 / 4], mat_fast_helper_a(candidate->pos[0] - g_active_camera[0x140 / 4], candidate->pos[1] - g_active_camera[0x144 / 4]));
                                    if (!(g_tether_angle_limit < camera_angle_diff)) {
                                        /* Dead on every path, but retail keeps it: the zero is reused by the
                                           `flat_length` test below ($f21, c.eq.s). */
                                        facing_angle_diff = 0.0f;
                                        if (g_ground_check_inhibit != 0) {
                                            FastVecSub(lock_point_b, candidate->pos, &g_hero_state.x);
                                            hero_up_component = FastVecDot(lock_point_b, g_hero_state.hero_moby + 0xE0);
                                            FastVecScale(scratch_b, g_hero_state.hero_moby + 0xE0, hero_up_component);
                                            FastVecSub(lock_point_b, lock_point_b, scratch_b);
                                            forward_dot = FastVecDot(lock_point_b, g_hero_state.hero_moby + 0xC0);
                                            flat_length = FastVecLength(lock_point_b);
                                            if (flat_length == 0.0f)
                                                continue;
                                            facing_angle_diff = 1.5707964f - math_fast_angle_helper(forward_dot / flat_length);
                                        } else {
                                            facing_angle_diff = FastDiffRots(mat_fast_helper_a(candidate->pos[0] - g_hero_state.x, candidate->pos[1] - g_hero_state.y), g_hero_state.facing_yaw);
                                        }
                                            if (!(g_tether_side_limit < facing_angle_diff)) {
                                                angle_score = (g_tether_angle_limit - camera_angle_diff) / g_tether_angle_limit;
                                                distance_score = (g_tether_reach - flat_distance) / g_tether_reach;
                                                score = angle_score * g_tether_angle_weight + distance_score;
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
        if (tether->lockA != 0) {
            second_target = best_target;
        } else {
            tether->lockA = best_target;
            tether->u.s.h40 = 0;
            if (math_fast_float_d(&g_tether_timer) != 0)
                g_tether_timer = 0xA;
        }
    }
    if (second_target != 0 && can_lock_two) {
        first_distance = fast_vec_dist(tether, best_target->pos);
        if (first_distance < g_tether_reach && first_distance + fast_vec_dist(best_target->pos, second_target->pos) < g_tether_reach) {
            tether->u.s.h42 = 0;
            tether->lockB = second_target;
        }
    }
    first_length = 0.0f;
    if (tether->lockA != 0) {
        pvars_a = moby_get_private_value_0(tether->lockA);
        target_a = tether->lockA;
        qcopy(lock_point_a, target_a->pos);
        FastVecScale(lock_point_b, (char *)target_a + 0xE0, pvars_a[4]);
        FastVecAdd(lock_point_a, lock_point_a, lock_point_b);
        first_length = fast_vec_dist(tether, lock_point_a);
        reach = first_length * 0.05f;
    }
    if (tether->lockB != 0) {
        pvars_b = moby_get_private_value_0(tether->lockB);
        target_b = tether->lockB;
        qcopy(lock_point_b, target_b->pos);
        FastVecScale(scratch_b, (char *)target_b + 0xE0, pvars_b[4]);
        FastVecAdd(lock_point_b, lock_point_b, scratch_b);
        reach = (fast_vec_dist(lock_point_a, lock_point_b) + first_length) * 0.05f;
    }
    if (can_lock_two)
        g_beam_halo_color = 0x207F20;
    else
        g_beam_halo_color = 0x7F2020;
    vec_clear_128(scratch_b);
    make_hit_descriptor(&hit_descriptor, self, 0x210000, scratch_b, (&g_weapon_table[g_item_slot_to_record.cur])->f70);
    hit_descriptor.kind = 5;
    hit_descriptor.flag = 1;
    hit_descriptor.tag = self->tag;
    tether->count = 0x14;
    coll_process_hit(tether, 0x10, g_hero_state.hero_moby, &hit_descriptor, 0.3f);
    FastVecSub(tether_dir, tether->end, tether);
    vec_scale_to_length(tether_dir, tether_dir, 1.0f);
    if (tether->lockA != 0 || tether->lockB != 0) {
        FastVecCross(segment_delta, tether_dir, (char *)&g_hero_state + 0x2C0);
        math_apply_axis_rotation_to_quat(tether_dir, tether_dir, segment_delta, 0.17453295f);
    }
    hit_something = 0;
    FastVecScale(last_step, tether_dir, reach);
    passed_count = 0;
    /* These named pointers, and the short locals below, are live but also steer: each adds
       insns that exist at gcse and die later (asm operands keep the copy; the sign extension
       dies at combine). gcse's hash needs 677 buckets, max_cuid >= 1352, for retail's spill
       slots. See F4 in docs/contributing/matching-blockers.md. */
    {
        float *anchor = tether->start;
        qcopy(&g_tether_chain_positions[0][0], anchor);
    }
    {
        float *anchor = tether->start;
        qcopy(&g_tether_chain_positions[1][0], anchor);
    }
    {
    int i;
    for (i = 1; i < 20; i++) {
        amplitude = g_tether_amp_start + (g_tether_amp_end - g_tether_amp_start) * (IntToFloat(i) * 0.05f);
        height_offset = amplitude * math_fast_sin_or_cos_b(math_wrap_angle_to_pi(g_tether_height_phase + (float)i * g_tether_height_phase_step));
        height_offset += math_random_signed_float_range(g_tether_jitter_min, g_tether_jitter_max);
        previous_height = g_tether_chain_heights[i];
        g_tether_chain_heights[i] = height_offset;
        g_tether_chain_positions[0][i].f[2] = g_tether_chain_positions[0][i].f[2] - previous_height;
        vec_transform_or_copy(&g_tether_chain_positions[0][i], &g_tether_chain_positions[0][i]);
        FastVecSub(segment_delta, &g_tether_chain_positions[0][i], g_tether_chain_steps[i]);
        lerp_vector(step_vec, segment_delta, last_step, 0.85f);
        {
            float step_length = FastVecLength(step_vec);
            if (step_length == 0.0f) {
                prev = &g_tether_chain_positions[0][i - 1];
                qcopy(&g_tether_chain_positions[0][i], prev);
            } else {
                FastVecScale(step_vec, step_vec, reach / step_length);
                FastVecAdd(&g_tether_chain_positions[0][i], g_tether_chain_steps[i], step_vec);
                qcopy(last_step, step_vec);
            }
        }
        g_tether_chain_positions[0][i].f[2] = g_tether_chain_positions[0][i].f[2] + height_offset;
        FastVecSub(segment_delta, &g_tether_chain_positions[0][i], g_tether_chain_steps[i]);
        if (tether->lockA != 0) {
            if (!can_lock_two || tether->lockB == 0) {
                FastVecSub(scratch_a, lock_point_a, &g_tether_chain_positions[0][i]);
                distance_to_lock = FastVecLength(scratch_a);
                if (distance_to_lock != 0.0f) {
                    if (i == 0x13) {
                        blend = 0.5f;
                        reach = distance_to_lock;
                    } else if (i >= 0x10) {
                        blend = 0.5f;
                        segments_left = IntToFloat(0x13 - i);
                        reach = distance_to_lock / segments_left;
                    } else {
                        blend = 0.1f;
                    }
                    FastVecScale(scratch_a, scratch_a, reach / distance_to_lock);
                    lerp_vector(last_step, last_step, scratch_a, blend);
                }
            } else {
                if (i >= 10)
                    FastVecSub(scratch_a, lock_point_b, &g_tether_chain_positions[0][i]);
                else
                    FastVecSub(scratch_a, lock_point_a, &g_tether_chain_positions[0][i]);
                distance_to_lock = FastVecLength(scratch_a);
                if (distance_to_lock != 0.0f) {
                    if (i == 9 || i == 0x13) {
                        blend = 0.7f;
                        reach = distance_to_lock;
                    } else if (i >= 5 && i < 10) {
                        blend = 0.7f;
                        segments_left = IntToFloat(9 - i);
                        reach = distance_to_lock / segments_left;
                    } else if (i >= 0xF) {
                        blend = 0.7f;
                        tail_segments_left = IntToFloat(0x13 - i);
                        reach = distance_to_lock / tail_segments_left;
                    } else {
                        blend = 0.2f;
                    }
                    FastVecScale(scratch_a, scratch_a, reach / distance_to_lock);
                    lerp_vector(last_step, last_step, scratch_a, blend);
                }
            }
        }
        if (i < 10) {
            angle = math_wrap_angle_to_pi(g_tether_angle_phase + (float)i * g_tether_angle_step);
            amplitude = g_tether_wave_amp * math_fast_sin_or_cos_b(math_wrap_angle_to_pi(g_tether_wave_phase + (float)i * g_tether_wave_step));
            qcopy(&g_tether_chain_positions[1][i], &g_tether_chain_positions[0][i]);
            height_offset = amplitude * math_fast_sin_or_cos_b(angle) + math_random_signed_float_range(0.0f, 0.1f);
            g_tether_chain_mirror_heights[i] = height_offset;
            g_tether_chain_positions[1][i].f[2] = g_tether_chain_positions[1][i].f[2] + height_offset;
            {
                float bearing = FastAddRotations(mat_fast_helper_a(segment_delta[0], segment_delta[1]), 1.5707965f);
                {
                    float radial = g_tether_radial_scale * math_fast_sin_or_cos_a(angle);
                    radial_offset[0] = math_fast_sin_or_cos_a(bearing) * radial;
                    radial_offset[1] = math_fast_sin_or_cos_b(bearing) * radial;
                    radial_offset[2] = 0.0f;
                    qcopy_nc(&g_tether_chain_offsets[i], radial_offset);
                }
            }
            FastVecAdd(&g_tether_chain_positions[1][i], &g_tether_chain_positions[1][i], radial_offset);
        } else {
            mirror_index = 0x15 - i;
            qcopy(&g_tether_chain_positions[1][i], &g_tether_chain_positions[0][i]);
            g_tether_chain_positions[1][i].f[2] = g_tether_chain_positions[1][i].f[2] + g_tether_chain_mirror_heights[mirror_index];
            FastVecAdd(&g_tether_chain_positions[1][i], &g_tether_chain_positions[1][i], &g_tether_chain_offsets[mirror_index]);
            qcopy(radial_offset, &g_tether_chain_offsets[i]);
        }
        if (i >= 2 && (i == 0x13 || !(i & 1))) {
            FastVecSub(scratch_b, &g_tether_chain_positions[0][i], g_camera_eye_state);
            if (g_ground_check_inhibit != 0) {
                float cpj = FastVecDot(scratch_b, g_hero_state.hero_moby + 0xE0);
                {
                    char *ax = g_hero_state.hero_moby + 0xE0;
                    FastVecScale(scratch_a, ax, cpj);
                    FastVecSub(scratch_b, scratch_b, scratch_a);
                }
            } else {
                *(int *)&scratch_b[2] = 0;
            }
            view_length = FastVecLength(scratch_b);
            if (view_length == 0.0f)
                scratch_b[2] = 1.0f;
            else
                FastVecScale(scratch_b, scratch_b, 1.0f / view_length);
            scratch_b[3] = 5627.925f;
            qcopy(&hit_descriptor, scratch_b);
            hit_something = CollLine(g_tether_chain_points[i], &g_tether_chain_positions[0][i], 0x10, self, 0);
            if (hit_something != 0) {
                hit_target = g_hit_result.hit;
                if (hit_target != 0) {
                    hit_target_pvars = moby_get_private_value_0(hit_target);
                    if (hit_target_pvars == 0) {
                        QueueMobyImpact(hit_target, &hit_descriptor);
                    } else if (hit_target->cls == 0 || hit_target->cls->id != 5) {
                        QueueMobyImpact(hit_target, &hit_descriptor);
                    } else {
                        hit_something = 0;
                        passed_targets[passed_count++] = hit_target;
                        hit_target->collision = 0;
                    }
                }
                if (hit_something != 0) {
                    qcopy(&g_tether_chain_positions[0][i], g_hit_result.pos);
                    {
                        short last = i;
                        tether->count = last;
                    }
                    qcopy(tether->end, g_hit_result.pos);
                    if (g_hit_result.hit == 0) {
                        tether->lockA = 0;
                        tether->u.s.h40 = 0;
                    }
                    break;
                }
            }
        }
    }
    }
    /* Targets the chain passed through had their collision removed for the line tests; give it
       back from their class. */
    for (passed_index = 0; passed_index < passed_count; passed_index++)
        passed_targets[passed_index]->collision = passed_targets[passed_index]->cls->collision;
    if (hit_something == 0)
        qcopy(tether->end, &g_tether_chain_anchor);
    if (tether->lockA != 0 && (tether->u.q & 0x0000FFFF0000FFFFUL) == 0) {
        up_part = hit_buffer.q;
        FastVecSub(scratch_a, tether->lockA->pos, g_camera_eye_state);
        if (g_ground_check_inhibit != 0) {
            up_dot_a = FastVecDot(scratch_a, g_hero_state.hero_moby + 0xE0);
            FastVecScale(up_part, g_hero_state.hero_moby + 0xE0, up_dot_a);
            FastVecSub(scratch_a, scratch_a, up_part);
        } else {
            *(int *)&scratch_a[2] = 0;
        }
        vec_scale_to_length(scratch_a, scratch_a, 1.0f);
        scratch_a[3] = 5627.925f;
        make_hit_descriptor(&hit_buffer.a.r, self, 0x210000, scratch_a, (&g_weapon_table[g_item_slot_to_record.cur])->f70);
        hit_buffer.a.r.kind = 5;
        hit_buffer.a.r.flag = 3;
        hit_buffer.a.r.tag = self->tag;
        hit_frames_a = 5;
        QueueMobyImpact(tether->lockA, &hit_buffer.a.r);
        hit_pvars_a = moby_get_private_value_0(tether->lockA);
        if (hit_pvars_a != 0) {
            if (((short *)hit_pvars_a)[2] == 1)
                hit_frames_a = 1;
        }
        {
            short result = hit_frames_a;
            tether->u.s.h44 = result;
        }
    }
    if (tether->lockB != 0 && (tether->u.q & 0xFFFF0000FFFF0000UL) == 0) {
        FastVecSub(scratch_a, tether->lockB->pos, g_camera_eye_state);
        if (g_ground_check_inhibit != 0) {
            up_dot_b = FastVecDot(scratch_a, g_hero_state.hero_moby + 0xE0);
            FastVecScale(hit_buffer.q, g_hero_state.hero_moby + 0xE0, up_dot_b);
            FastVecSub(scratch_a, scratch_a, hit_buffer.q);
        } else {
            *(int *)&scratch_a[2] = 0;
        }
        vec_scale_to_length(scratch_a, scratch_a, 1.0f);
        scratch_a[3] = 5627.925f;
        make_hit_descriptor(&hit_buffer.b.r, self, 0x210000, scratch_a, (&g_weapon_table[g_item_slot_to_record.cur])->f70);
        hit_buffer.b.r.kind = 5;
        hit_buffer.b.r.flag = 3;
        hit_buffer.b.r.tag = self->tag;
        hit_frames_b = 5;
        QueueMobyImpact(tether->lockB, &hit_buffer.b.r);
        hit_pvars_b = moby_get_private_value_0(tether->lockB);
        if (hit_pvars_b != 0) {
            if (((short *)hit_pvars_b)[2] == 1)
                hit_frames_b = 1;
        }
        {
            short result = hit_frames_b;
            tether->u.s.h46 = result;
        }
    }
    for (k = 0; k < 4; k++) {
        if (k < 2) {
            {
                float *from = tether->start;
                qcopy(hit_buffer.q, from);
            }
            arc_reach = 0.4f;
        } else {
            qcopy(hit_buffer.q, tether->end);
            arc_reach = 0.5f;
        }
        if (FastDecTimer(&g_tether_slot_timers[k]) != 0) {
            g_tether_slot_timers[k] = g_tether_reset_times[k];
            g_tether_slot_fade[k] = 0;
            angle0 = math_random_signed_float_range(0.52359885f, 1.0471977f);
            angle1 = math_random_float_range(-1.0471977f, 0.17453295f);
            FastVecScale(scratch_a, tether_dir, arc_reach);
            math_apply_axis_rotation_to_quat(scratch_a, scratch_a, g_tether_axis_vectors, angle1);
            math_apply_axis_rotation_to_quat(scratch_a, scratch_a, g_tether_axis_vectors + 0x10, angle0);
            qcopy(&g_tether_hit_nodes[k].v[0], hit_buffer.q);
            side_sign = 1.0f;
            FastVecAdd(&g_tether_hit_nodes[k].v[1], hit_buffer.q, scratch_a);
            for (j1 = 2; j1 < 5; j1++) {
                FastVecSub(hit_buffer.q + 4, &g_tether_hit_headers[k].p[j1 - 1], g_camera_eye_state);
                arc_fraction = math_random_float_range(0.17453295f, 0.9599312f) * side_sign;
                side_sign = -side_sign;
                math_apply_axis_rotation_to_quat(scratch_a, scratch_a, hit_buffer.q + 4, arc_fraction);
                FastVecAdd(g_tether_hit_nodes[k].v + j1, &g_tether_hit_headers[k].p[j1 - 1], scratch_a);
            }
        } else {
            for (j2 = 1; j2 < 5; j2++) {
                arc_offset = arc_offsets[j2];
                FastVecSub(arc_offset, g_tether_hit_nodes[k].v + j2, &g_tether_hit_headers[k].p[j2 - 1]);
                arc_offset[0] = arc_offset[0] + math_random_signed_float_range(0.0f, 0.1f);
                arc_offset[1] = arc_offset[1] + math_random_signed_float_range(0.0f, 0.1f);
                arc_offset[2] = arc_offset[2] + math_random_signed_float_range(0.0f, 0.1f);
            }
            qcopy(&g_tether_hit_nodes[k].v[0], hit_buffer.q);
            for (j2 = 1; j2 < 5; j2++)
                FastVecAdd(g_tether_hit_nodes[k].v + j2, &g_tether_hit_headers[k].p[j2 - 1], arc_offsets[j2]);
            {
                int x = g_tether_x_offsets[k];
                int y = g_tether_slot_timers[k];
                if (x < y)
                    x = y - x;
                else
                    x = x - y;
                arc_fraction = IntToFloat(x);
                arc_fraction = arc_fraction / IntToFloat(0xF);
            }
            {
                fade = FloatToInt((1.0f - arc_fraction) * 32.0f);
                g_tether_slot_fade[k] = fade;
            }
        }
    }
    {
        angle0 = math_random_signed_float_range(0.52359885f, 1.0471977f);
        angle1 = math_random_float_range(-0.52359885f, 1.0471977f);
        FastVecScale(scratch_a, tether_dir, g_tether_scratch_scale);
        math_apply_axis_rotation_to_quat(scratch_a, scratch_a, g_tether_axis_vectors, angle1);
        math_apply_axis_rotation_to_quat(scratch_a, scratch_a, g_tether_axis_vectors + 0x10, angle0);
        spark_spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spark_spin = -spark_spin;
        spark_size = math_random_float_range(0.2f, 0.6f);
        part_spawn_ground_effect(tether, 0xF, spark_size * 0.3f, spark_size, g_beam_halo_color | 0x7F000000, 0, spark_spin, scratch_a, 1, 0.0f);
        spark_spin = -spark_spin;
        part_spawn_ground_effect(tether, 0xF, spark_size * 0.15f, spark_size * 0.5f, 0x307F7F7F, 0, spark_spin, scratch_a, 1, 0.0f);
        spark_spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spark_spin = -spark_spin;
        spark_size = math_random_float_range(0.15f, 3.0f);
        part_spawn_ground_effect(tether->end, 0xC, spark_size * 0.1f, spark_size, g_beam_halo_color | 0x7F000000, 0, spark_spin, g_default_effect_vector, 1, 0.0f);
    }
}

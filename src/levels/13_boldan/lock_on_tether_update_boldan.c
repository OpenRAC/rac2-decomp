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
    float facing_yaw;
    char pad2[0x2290 - 0x9C];
    char *hero_moby;
} Cam;

typedef struct Level { char pad0[0x12]; unsigned char cur; } Level;
typedef struct Slot { char pad0[4]; unsigned char on; char pad1[0x70 - 5]; float f70; char pad2[0xE0 - 0x74]; } Slot;

extern Level g_item_slot_to_record;
extern Slot g_weapon_l13_table[];
extern Cam g_hero_state;
extern char g_tether_axis_vectors[];
extern int g_tether_l13_active;
extern float g_default_l13_effect_vector[] MACRO_ADDR;
extern int g_tether_cooldown_timer;
extern short g_tether_l13_segment_timers[] MACRO_ADDR;
extern short g_tether_l13_segment_fades[] MACRO_ADDR;
extern short g_tether_timer_reset_values[] MACRO_ADDR;
extern short g_tether_l13_segment_x[] MACRO_ADDR;
extern float g_camera_l13_state[];
extern char g_camera_l13_position[];
/* The collision query's result: what the segment hit, and where. */
typedef struct HitResult {
    Tgt *hit;                           /* 0x0 */
    int pad;
    float pos[4];                       /* 0x8 */
} HitResult;
extern HitResult g_hit_l13_result;
extern Tgt *g_target_l13_list[];
extern float g_tether_l13_line_starts[][4], g_tether_l13_node_offsets[][4];
extern Vec g_tether_l13_node_positions[2][20];
extern V4 g_tether_l13_end_point;
extern float g_tether_l13_node_heights[];
extern Vec g_tether_node_velocities[];
extern float g_tether_l13_height_offsets[];
typedef struct { V4 v[5]; } Node5;
typedef struct { V4 hdr; V4 p[4]; } Hdr5;
extern Hdr5 g_tether_l13_hit_headers[];
extern Node5 g_tether_l13_hit_nodes[];

extern float g_tether_l13_reach_dist __attribute__((sda));
extern float g_tether_l13_second_angle_limit __attribute__((sda));
extern float g_tether_l13_angle_limit __attribute__((sda));
extern float g_tether_l13_wave_phase_step __attribute__((sda));
extern float g_tether_l13_wave_amp_start __attribute__((sda));
extern float g_tether_l13_wave_amp_end __attribute__((sda));
extern float g_tether_l13_wave_phase __attribute__((sda));
extern float g_tether_l13_wave_phase_speed __attribute__((sda));
extern float g_tether_l13_spiral_angle __attribute__((sda));
extern float g_tether_l13_spiral_speed __attribute__((sda));
extern float g_tether_spiral_angle_step __attribute__((sda));
extern float g_tether_l13_spiral_amp __attribute__((sda));
extern float g_tether_l13_spiral_radius __attribute__((sda));
extern float g_tether_l13_spiral_phase __attribute__((sda));
extern float g_tether_l13_spiral_phase_speed __attribute__((sda));
extern float g_tether_l13_spiral_phase_step __attribute__((sda));
extern float g_tether_l13_jitter_min __attribute__((sda));
extern float g_tether_l13_jitter_max __attribute__((sda));
extern float g_tether_l13_vec_scale __attribute__((sda));
extern float g_tether_l13_score_weight __attribute__((sda));
extern int g_tether_l13_ground_color __attribute__((sda));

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

/* Draws and updates the lock-on chain that links the player to up to two targets, with glow spots and sparks. */
void lock_on_tether_update_boldan(Moby *moby)
{
    int dual_lock = g_weapon_l13_table[g_item_slot_to_record.cur].on != 0;
    float segment_length = g_tether_l13_reach_dist * 0.05f;
    Rope *rope = moby->rope;
    float point_a[4] __attribute__((aligned(16)));
    float point_b[4] __attribute__((aligned(16)));
    float vb[4] __attribute__((aligned(16)));
    Hit hit __attribute__((aligned(16)));
    float beam_dir[4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    float segment[4] __attribute__((aligned(16)));
    float step[4] __attribute__((aligned(16)));
    float swirl_offset[4] __attribute__((aligned(16)));
    Tgt *struck_mobys[128];
    float s2B0[4] __attribute__((aligned(16)));
    union {
        float q[16];
        struct { Hit r; } b;
        struct { float pad[4]; Hit r; } a;
    } hb __attribute__((aligned(16)));
    float tmp[5][4] __attribute__((aligned(16)));
    Tgt *best_target = 0, *second_target = 0;
    int hit_found, struck_count;
    float best_score = 0.0f, second_score = 0.0f;
    float target_a_distance;
    float angle0, angle1;
    int n;
    Tgt *candidate;
    int candidate_index;
    float flat_distance, heading_diff, facing_diff, side_dot, flat_length, score, up_component, heading_weight, distance_weight;
    float first_distance;
    float *pvars_a, *pvars_b;
    Tgt *target_a, *target_b;
    float distance_to_lock, blend;
    float amplitude, height_offset, angle, old_height, segments_left;
    int mirror_index;
    Tgt *struck;
    float *struck_pvars;
    float *axial_part, axial_a, *info_a;
    int rehit_delay_a;
    float axial_b, *info_b;
    int rehit_delay_b;
    float spark_length, spark_age, kink_sign;
    int j1, j2;
    float *relative;
    int spin;
    float glow_size, tail_segments_left;
    Vec *prev;
    float hero_up_component, flat_length_to_point;
    /* Declared here, not in its block: k's pseudo number sets the bucket of k + 1 in the
       gcse hash, which orders the spill slots at 0x394 and 0x398. */
    short fade;
    int k;

    g_tether_l13_wave_phase = FastAddRotations(g_tether_l13_wave_phase, g_tether_l13_wave_phase_speed);
    g_tether_l13_spiral_angle = fast_subtract_rotations(g_tether_l13_spiral_angle, g_tether_l13_spiral_speed);
    g_tether_l13_spiral_phase = FastAddRotations(g_tether_l13_spiral_phase, g_tether_l13_spiral_phase_speed);

    /* A free target slot: score the candidates in range by how close they are and how little the
       player has to turn to them, keeping the best two. */
    if (rope->lockA == 0 || (dual_lock && rope->lockB == 0)) {
        if (rope->lockB != 0) {
            rope->lockA = rope->lockB;
            rope->u.s.h40 = rope->u.s.h42;
            rope->lockB = 0;
            rope->u.s.h42 = 0;
        } else {
            candidate_index = 0;
            for (candidate = g_target_l13_list[0]; candidate != 0; candidate = g_target_l13_list[++candidate_index]) {
                if (candidate != rope->lockA && candidate != rope->lockB) {
                    if (candidate != 0 && candidate->cls != 0 && candidate->cls->id == 5) {
                        if (candidate->kind != 0xFE) {
                        if (candidate->kind != 0xFD) {
                            if (moby_get_private_value_0(candidate) != 0) {
                                FastVecSub(point_a, candidate->pos, rope);
                                if (g_tether_l13_active != 0) {
                                    up_component = FastVecDot(point_a, g_hero_state.hero_moby + 0xE0);
                                    FastVecScale(point_b, g_hero_state.hero_moby + 0xE0, up_component);
                                    FastVecSub(vb, point_a, point_b);
                                    flat_distance = FastVecLength(vb);
                                } else {
                                    flat_distance = vec_length_xy(point_a);
                                }
                                if (!(g_tether_l13_reach_dist < flat_distance)) {
                                    heading_diff = FastDiffRots(g_camera_l13_state[0x158 / 4], mat_fast_helper_a(candidate->pos[0] - g_camera_l13_state[0x140 / 4], candidate->pos[1] - g_camera_l13_state[0x144 / 4]));
                                    if (!(g_tether_l13_angle_limit < heading_diff)) {
                                        /* Dead on every path, but retail keeps it: the zero is reused by the
                                           `flat_length` test below ($f21, c.eq.s). */
                                        facing_diff = 0.0f;
                                        if (g_tether_l13_active != 0) {
                                            FastVecSub(point_b, candidate->pos, &g_hero_state.x);
                                            hero_up_component = FastVecDot(point_b, g_hero_state.hero_moby + 0xE0);
                                            FastVecScale(vb, g_hero_state.hero_moby + 0xE0, hero_up_component);
                                            FastVecSub(point_b, point_b, vb);
                                            side_dot = FastVecDot(point_b, g_hero_state.hero_moby + 0xC0);
                                            flat_length = FastVecLength(point_b);
                                            if (flat_length == 0.0f)
                                                continue;
                                            facing_diff = 1.5707964f - math_fast_angle_helper(side_dot / flat_length);
                                        } else {
                                            facing_diff = FastDiffRots(mat_fast_helper_a(candidate->pos[0] - g_hero_state.x, candidate->pos[1] - g_hero_state.y), g_hero_state.facing_yaw);
                                        }
                                            if (!(g_tether_l13_second_angle_limit < facing_diff)) {
                                                heading_weight = (g_tether_l13_angle_limit - heading_diff) / g_tether_l13_angle_limit;
                                                distance_weight = (g_tether_l13_reach_dist - flat_distance) / g_tether_l13_reach_dist;
                                                score = heading_weight * g_tether_l13_score_weight + distance_weight;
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
            if (math_fast_float_d(&g_tether_cooldown_timer) != 0)
                g_tether_cooldown_timer = 0xA;
        }
    }
    if (second_target != 0 && dual_lock) {
        first_distance = fast_vec_dist(rope, best_target->pos);
        if (first_distance < g_tether_l13_reach_dist && first_distance + fast_vec_dist(best_target->pos, second_target->pos) < g_tether_l13_reach_dist) {
            rope->u.s.h42 = 0;
            rope->lockB = second_target;
        }
    }
    target_a_distance = 0.0f;
    if (rope->lockA != 0) {
        pvars_a = moby_get_private_value_0(rope->lockA);
        target_a = rope->lockA;
        qcopy(point_a, target_a->pos);
        FastVecScale(point_b, (char *)target_a + 0xE0, pvars_a[4]);
        FastVecAdd(point_a, point_a, point_b);
        target_a_distance = fast_vec_dist(rope, point_a);
        segment_length = target_a_distance * 0.05f;
    }
    if (rope->lockB != 0) {
        pvars_b = moby_get_private_value_0(rope->lockB);
        target_b = rope->lockB;
        qcopy(point_b, target_b->pos);
        FastVecScale(vb, (char *)target_b + 0xE0, pvars_b[4]);
        FastVecAdd(point_b, point_b, vb);
        segment_length = (fast_vec_dist(point_a, point_b) + target_a_distance) * 0.05f;
    }
    if (dual_lock)
        g_tether_l13_ground_color = 0x207F20;
    else
        g_tether_l13_ground_color = 0x7F2020;
    vec_clear_128(vb);
    make_hit_descriptor(&hit, moby, 0x210000, vb, (&g_weapon_l13_table[g_item_slot_to_record.cur])->f70);
    hit.kind = 5;
    hit.flag = 1;
    hit.tag = moby->tag;
    rope->count = 0x14;
    coll_process_hit(rope, 0x10, g_hero_state.hero_moby, &hit, 0.3f);
    FastVecSub(beam_dir, rope->end, rope);
    vec_scale_to_length(beam_dir, beam_dir, 1.0f);
    if (rope->lockA != 0 || rope->lockB != 0) {
        FastVecCross(offset, beam_dir, (char *)&g_hero_state + 0x2C0);
        math_apply_axis_rotation_to_quat(beam_dir, beam_dir, offset, 0.17453295f);
    }
    hit_found = 0;
    FastVecScale(step, beam_dir, segment_length);
    struck_count = 0;
    /* These named pointers, and the short locals below, are live but also steer: each adds
       insns that exist at gcse and die later (asm operands keep the copy; the sign extension
       dies at combine). gcse's hash needs 677 buckets, max_cuid >= 1352, for retail's spill
       slots. See F4 in docs/contributing/matching-blockers.md. */
    {
        float *anchor = rope->start;
        qcopy(&g_tether_l13_node_positions[0][0], anchor);
    }
    {
        float *anchor = rope->start;
        qcopy(&g_tether_l13_node_positions[1][0], anchor);
    }
    {
    int i;
    /* Each point gets a traveling wave plus jitter, keeps its distance from the one before and
       bends towards the locked target. A second strand swirls around the first. */
    for (i = 1; i < 20; i++) {
        amplitude = g_tether_l13_wave_amp_start + (g_tether_l13_wave_amp_end - g_tether_l13_wave_amp_start) * (IntToFloat(i) * 0.05f);
        height_offset = amplitude * math_fast_sin_or_cos_b(math_wrap_angle_to_pi(g_tether_l13_wave_phase + (float)i * g_tether_l13_wave_phase_step));
        height_offset += math_random_signed_float_range(g_tether_l13_jitter_min, g_tether_l13_jitter_max);
        old_height = g_tether_l13_node_heights[i];
        g_tether_l13_node_heights[i] = height_offset;
        g_tether_l13_node_positions[0][i].f[2] = g_tether_l13_node_positions[0][i].f[2] - old_height;
        vec_transform_or_copy(&g_tether_l13_node_positions[0][i], &g_tether_l13_node_positions[0][i]);
        FastVecSub(offset, &g_tether_l13_node_positions[0][i], g_tether_l13_node_offsets[i]);
        lerp_vector(segment, offset, step, 0.85f);
        {
            float step_length = FastVecLength(segment);
            if (step_length == 0.0f) {
                prev = &g_tether_l13_node_positions[0][i - 1];
                qcopy(&g_tether_l13_node_positions[0][i], prev);
            } else {
                FastVecScale(segment, segment, segment_length / step_length);
                FastVecAdd(&g_tether_l13_node_positions[0][i], g_tether_l13_node_offsets[i], segment);
                qcopy(step, segment);
            }
        }
        g_tether_l13_node_positions[0][i].f[2] = g_tether_l13_node_positions[0][i].f[2] + height_offset;
        FastVecSub(offset, &g_tether_l13_node_positions[0][i], g_tether_l13_node_offsets[i]);
        if (rope->lockA != 0) {
            if (!dual_lock || rope->lockB == 0) {
                FastVecSub(s2B0, point_a, &g_tether_l13_node_positions[0][i]);
                distance_to_lock = FastVecLength(s2B0);
                if (distance_to_lock != 0.0f) {
                    if (i == 0x13) {
                        blend = 0.5f;
                        segment_length = distance_to_lock;
                    } else if (i >= 0x10) {
                        blend = 0.5f;
                        segments_left = IntToFloat(0x13 - i);
                        segment_length = distance_to_lock / segments_left;
                    } else {
                        blend = 0.1f;
                    }
                    FastVecScale(s2B0, s2B0, segment_length / distance_to_lock);
                    lerp_vector(step, step, s2B0, blend);
                }
            } else {
                if (i >= 10)
                    FastVecSub(s2B0, point_b, &g_tether_l13_node_positions[0][i]);
                else
                    FastVecSub(s2B0, point_a, &g_tether_l13_node_positions[0][i]);
                distance_to_lock = FastVecLength(s2B0);
                if (distance_to_lock != 0.0f) {
                    if (i == 9 || i == 0x13) {
                        blend = 0.7f;
                        segment_length = distance_to_lock;
                    } else if (i >= 5 && i < 10) {
                        blend = 0.7f;
                        segments_left = IntToFloat(9 - i);
                        segment_length = distance_to_lock / segments_left;
                    } else if (i >= 0xF) {
                        blend = 0.7f;
                        tail_segments_left = IntToFloat(0x13 - i);
                        segment_length = distance_to_lock / tail_segments_left;
                    } else {
                        blend = 0.2f;
                    }
                    FastVecScale(s2B0, s2B0, segment_length / distance_to_lock);
                    lerp_vector(step, step, s2B0, blend);
                }
            }
        }
        if (i < 10) {
            angle = math_wrap_angle_to_pi(g_tether_l13_spiral_angle + (float)i * g_tether_spiral_angle_step);
            amplitude = g_tether_l13_spiral_amp * math_fast_sin_or_cos_b(math_wrap_angle_to_pi(g_tether_l13_spiral_phase + (float)i * g_tether_l13_spiral_phase_step));
            qcopy(&g_tether_l13_node_positions[1][i], &g_tether_l13_node_positions[0][i]);
            height_offset = amplitude * math_fast_sin_or_cos_b(angle) + math_random_signed_float_range(0.0f, 0.1f);
            g_tether_l13_height_offsets[i] = height_offset;
            g_tether_l13_node_positions[1][i].f[2] = g_tether_l13_node_positions[1][i].f[2] + height_offset;
            {
                float bearing = FastAddRotations(mat_fast_helper_a(offset[0], offset[1]), 1.5707965f);
                {
                    float radial = g_tether_l13_spiral_radius * math_fast_sin_or_cos_a(angle);
                    swirl_offset[0] = math_fast_sin_or_cos_a(bearing) * radial;
                    swirl_offset[1] = math_fast_sin_or_cos_b(bearing) * radial;
                    swirl_offset[2] = 0.0f;
                    qcopy_nc(&g_tether_node_velocities[i], swirl_offset);
                }
            }
            FastVecAdd(&g_tether_l13_node_positions[1][i], &g_tether_l13_node_positions[1][i], swirl_offset);
        } else {
            mirror_index = 0x15 - i;
            qcopy(&g_tether_l13_node_positions[1][i], &g_tether_l13_node_positions[0][i]);
            g_tether_l13_node_positions[1][i].f[2] = g_tether_l13_node_positions[1][i].f[2] + g_tether_l13_height_offsets[mirror_index];
            FastVecAdd(&g_tether_l13_node_positions[1][i], &g_tether_l13_node_positions[1][i], &g_tether_node_velocities[mirror_index]);
            qcopy(swirl_offset, &g_tether_node_velocities[i]);
        }
        if (i >= 2 && (i == 0x13 || !(i & 1))) {
            FastVecSub(vb, &g_tether_l13_node_positions[0][i], g_camera_l13_position);
            if (g_tether_l13_active != 0) {
                float axial_distance = FastVecDot(vb, g_hero_state.hero_moby + 0xE0);
                {
                    char *ax = g_hero_state.hero_moby + 0xE0;
                    FastVecScale(s2B0, ax, axial_distance);
                    FastVecSub(vb, vb, s2B0);
                }
            } else {
                *(int *)&vb[2] = 0;
            }
            flat_length_to_point = FastVecLength(vb);
            if (flat_length_to_point == 0.0f)
                vb[2] = 1.0f;
            else
                FastVecScale(vb, vb, 1.0f / flat_length_to_point);
            vb[3] = 5627.925f;
            qcopy(&hit, vb);
            hit_found = CollLine(g_tether_l13_line_starts[i], &g_tether_l13_node_positions[0][i], 0x10, moby, 0);
            if (hit_found != 0) {
                struck = g_hit_l13_result.hit;
                if (struck != 0) {
                    struck_pvars = moby_get_private_value_0(struck);
                    if (struck_pvars == 0) {
                        QueueMobyImpact(struck, &hit);
                    } else if (struck->cls == 0 || struck->cls->id != 5) {
                        QueueMobyImpact(struck, &hit);
                    } else {
                        hit_found = 0;
                        struck_mobys[struck_count++] = struck;
                        struck->f98 = 0;
                    }
                }
                if (hit_found != 0) {
                    qcopy(&g_tether_l13_node_positions[0][i], g_hit_l13_result.pos);
                    {
                        short last = i;
                        rope->count = last;
                    }
                    qcopy(rope->end, g_hit_l13_result.pos);
                    if (g_hit_l13_result.hit == 0) {
                        rope->lockA = 0;
                        rope->u.s.h40 = 0;
                    }
                    break;
                }
            }
        }
    }
    }
    /* Restore the word cleared on each damageable moby the rope passed through. */
    for (n = 0; n < struck_count; n++)
        struck_mobys[n]->f98 = struck_mobys[n]->cls->f10;
    if (hit_found == 0)
        qcopy(rope->end, &g_tether_l13_end_point);
    if (rope->lockA != 0 && (rope->u.q & 0x0000FFFF0000FFFFUL) == 0) {
        axial_part = hb.q;
        FastVecSub(s2B0, rope->lockA->pos, g_camera_l13_position);
        if (g_tether_l13_active != 0) {
            axial_a = FastVecDot(s2B0, g_hero_state.hero_moby + 0xE0);
            FastVecScale(axial_part, g_hero_state.hero_moby + 0xE0, axial_a);
            FastVecSub(s2B0, s2B0, axial_part);
        } else {
            *(int *)&s2B0[2] = 0;
        }
        vec_scale_to_length(s2B0, s2B0, 1.0f);
        s2B0[3] = 5627.925f;
        make_hit_descriptor(&hb.a.r, moby, 0x210000, s2B0, (&g_weapon_l13_table[g_item_slot_to_record.cur])->f70);
        hb.a.r.kind = 5;
        hb.a.r.flag = 3;
        hb.a.r.tag = moby->tag;
        rehit_delay_a = 5;
        QueueMobyImpact(rope->lockA, &hb.a.r);
        info_a = moby_get_private_value_0(rope->lockA);
        if (info_a != 0) {
            if (((short *)info_a)[2] == 1)
                rehit_delay_a = 1;
        }
        {
            short result = rehit_delay_a;
            rope->u.s.h44 = result;
        }
    }
    if (rope->lockB != 0 && (rope->u.q & 0xFFFF0000FFFF0000UL) == 0) {
        FastVecSub(s2B0, rope->lockB->pos, g_camera_l13_position);
        if (g_tether_l13_active != 0) {
            axial_b = FastVecDot(s2B0, g_hero_state.hero_moby + 0xE0);
            FastVecScale(hb.q, g_hero_state.hero_moby + 0xE0, axial_b);
            FastVecSub(s2B0, s2B0, hb.q);
        } else {
            *(int *)&s2B0[2] = 0;
        }
        vec_scale_to_length(s2B0, s2B0, 1.0f);
        s2B0[3] = 5627.925f;
        make_hit_descriptor(&hb.b.r, moby, 0x210000, s2B0, (&g_weapon_l13_table[g_item_slot_to_record.cur])->f70);
        hb.b.r.kind = 5;
        hb.b.r.flag = 3;
        hb.b.r.tag = moby->tag;
        rehit_delay_b = 5;
        QueueMobyImpact(rope->lockB, &hb.b.r);
        info_b = moby_get_private_value_0(rope->lockB);
        if (info_b != 0) {
            if (((short *)info_b)[2] == 1)
                rehit_delay_b = 1;
        }
        {
            short result = rehit_delay_b;
            rope->u.s.h46 = result;
        }
    }
    /* Four jagged five-point sparks, two at each end of the rope; each is rebuilt when its timer
       runs out and fades in between. */
    for (k = 0; k < 4; k++) {
        if (k < 2) {
            {
                float *from = rope->start;
                qcopy(hb.q, from);
            }
            spark_length = 0.4f;
        } else {
            qcopy(hb.q, rope->end);
            spark_length = 0.5f;
        }
        if (FastDecTimer(&g_tether_l13_segment_timers[k]) != 0) {
            g_tether_l13_segment_timers[k] = g_tether_timer_reset_values[k];
            g_tether_l13_segment_fades[k] = 0;
            angle0 = math_random_signed_float_range(0.52359885f, 1.0471977f);
            angle1 = math_random_float_range(-1.0471977f, 0.17453295f);
            FastVecScale(s2B0, beam_dir, spark_length);
            math_apply_axis_rotation_to_quat(s2B0, s2B0, g_tether_axis_vectors, angle1);
            math_apply_axis_rotation_to_quat(s2B0, s2B0, g_tether_axis_vectors + 0x10, angle0);
            qcopy(&g_tether_l13_hit_nodes[k].v[0], hb.q);
            kink_sign = 1.0f;
            FastVecAdd(&g_tether_l13_hit_nodes[k].v[1], hb.q, s2B0);
            for (j1 = 2; j1 < 5; j1++) {
                FastVecSub(hb.q + 4, &g_tether_l13_hit_headers[k].p[j1 - 1], g_camera_l13_position);
                spark_age = math_random_float_range(0.17453295f, 0.9599312f) * kink_sign;
                kink_sign = -kink_sign;
                math_apply_axis_rotation_to_quat(s2B0, s2B0, hb.q + 4, spark_age);
                FastVecAdd(g_tether_l13_hit_nodes[k].v + j1, &g_tether_l13_hit_headers[k].p[j1 - 1], s2B0);
            }
        } else {
            for (j2 = 1; j2 < 5; j2++) {
                relative = tmp[j2];
                FastVecSub(relative, g_tether_l13_hit_nodes[k].v + j2, &g_tether_l13_hit_headers[k].p[j2 - 1]);
                relative[0] = relative[0] + math_random_signed_float_range(0.0f, 0.1f);
                relative[1] = relative[1] + math_random_signed_float_range(0.0f, 0.1f);
                relative[2] = relative[2] + math_random_signed_float_range(0.0f, 0.1f);
            }
            qcopy(&g_tether_l13_hit_nodes[k].v[0], hb.q);
            for (j2 = 1; j2 < 5; j2++)
                FastVecAdd(g_tether_l13_hit_nodes[k].v + j2, &g_tether_l13_hit_headers[k].p[j2 - 1], tmp[j2]);
            {
                int x = g_tether_l13_segment_x[k];
                int y = g_tether_l13_segment_timers[k];
                if (x < y)
                    x = y - x;
                else
                    x = x - y;
                spark_age = IntToFloat(x);
                spark_age = spark_age / IntToFloat(0xF);
            }
            {
                fade = FloatToInt((1.0f - spark_age) * 32.0f);
                g_tether_l13_segment_fades[k] = fade;
            }
        }
    }
    {
        angle0 = math_random_signed_float_range(0.52359885f, 1.0471977f);
        angle1 = math_random_float_range(-0.52359885f, 1.0471977f);
        FastVecScale(s2B0, beam_dir, g_tether_l13_vec_scale);
        math_apply_axis_rotation_to_quat(s2B0, s2B0, g_tether_axis_vectors, angle1);
        math_apply_axis_rotation_to_quat(s2B0, s2B0, g_tether_axis_vectors + 0x10, angle0);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        glow_size = math_random_float_range(0.2f, 0.6f);
        part_spawn_ground_effect(rope, 0xF, glow_size * 0.3f, glow_size, g_tether_l13_ground_color | 0x7F000000, 0, spin, s2B0, 1, 0.0f);
        spin = -spin;
        part_spawn_ground_effect(rope, 0xF, glow_size * 0.15f, glow_size * 0.5f, 0x307F7F7F, 0, spin, s2B0, 1, 0.0f);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        glow_size = math_random_float_range(0.15f, 3.0f);
        part_spawn_ground_effect(rope->end, 0xC, glow_size * 0.1f, glow_size, g_tether_l13_ground_color | 0x7F000000, 0, spin, g_default_l13_effect_vector, 1, 0.0f);
    }
}

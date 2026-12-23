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
extern Slot g_item_l19_record_table[];
extern Cam g_hero_state;
extern char g_tether_axis_vectors[];
extern int g_hero_l19_lock_flag;
extern float g_particle_effect_template[] MACRO_ADDR;
extern int g_lock_tether_flash_timer;
extern short g_lock_tether_timers[] MACRO_ADDR;
extern short g_lock_tether_fades[] MACRO_ADDR;
extern short g_lock_tether_timer_resets[] MACRO_ADDR;
extern short g_lock_tether_x_positions[] MACRO_ADDR;
extern float g_hero_l19_state_block[];
extern char g_hero_origin_vec[];
/* The collision query's result: what the segment hit, and where. */
typedef struct HitResult {
    Tgt *hit;                           /* 0x0 */
    int pad;
    float pos[4];                       /* 0x8 */
} HitResult;
extern HitResult g_coll_line_result;
extern Tgt *g_moby_pointer_list[];
extern float g_tether_l19_segment_starts[][4], g_tether_segment_rest[][4];
extern Vec g_tether_l19_points[2][20];
extern V4 g_tether_l19_end_vec;
extern float g_tether_l19_point_heights[];
extern Vec g_tether_wobble_offsets[];
extern float g_tether_l19_height_offsets[];
typedef struct { V4 v[5]; } Node5;
typedef struct { V4 hdr; V4 p[4]; } Hdr5;
extern Hdr5 g_tether_spark_headers[];
extern Node5 g_tether_l19_spark_nodes[];

extern float g_tether_l19_reach_distance __attribute__((sda));
extern float g_tether_l19_score_limit __attribute__((sda));
extern float g_tether_l19_angle_limit __attribute__((sda));
extern float g_tether_l19_wave_spacing __attribute__((sda));
extern float g_tether_l19_amp_start __attribute__((sda));
extern float g_tether_l19_amp_end __attribute__((sda));
extern float g_tether_l19_wave_phase __attribute__((sda));
extern float g_tether_l19_wave_speed __attribute__((sda));
extern float g_tether_l19_twist_phase __attribute__((sda));
extern float g_tether_l19_twist_speed __attribute__((sda));
extern float g_tether_l19_twist_spacing __attribute__((sda));
extern float g_tether_l19_second_amp __attribute__((sda));
extern float g_tether_l19_radial_scale __attribute__((sda));
extern float g_tether_l19_second_phase __attribute__((sda));
extern float g_tether_l19_second_speed __attribute__((sda));
extern float g_tether_l19_second_spacing __attribute__((sda));
extern float g_tether_l19_jitter_min __attribute__((sda));
extern float g_tether_l19_jitter_max __attribute__((sda));
extern float g_tether_l19_direction_scale __attribute__((sda));
extern float g_tether_l19_score_weight __attribute__((sda));
extern int g_tether_l19_effect_color __attribute__((sda));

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

/* Updates the lock-on tether: a rope of twenty points from the player's hand to up to two locked targets, with its sparks and glow spots. */
void lock_l19_on_tether_update(Moby *self)
{
    int locked = g_item_l19_record_table[g_item_slot_to_record.cur].on != 0;
    float reach = g_tether_l19_reach_distance * 0.05f;
    Rope *tether = self->rope;
    float target_vec_a[4] __attribute__((aligned(16)));
    float target_vec_b[4] __attribute__((aligned(16)));
    float temp_vec[4] __attribute__((aligned(16)));
    Hit segment_hit __attribute__((aligned(16)));
    float direction[4] __attribute__((aligned(16)));
    float segment_offset[4] __attribute__((aligned(16)));
    float pull_vec[4] __attribute__((aligned(16)));
    float pull_dir[4] __attribute__((aligned(16)));
    float wobble[4] __attribute__((aligned(16)));
    Tgt *pass_through_mobies[128];
    float scratch[4] __attribute__((aligned(16)));
    union {
        float q[16];
        struct { Hit r; } b;
        struct { float pad[4]; Hit r; } a;
    } hit_buf __attribute__((aligned(16)));
    float spark_offsets[5][4] __attribute__((aligned(16)));
    Tgt *best = 0, *second = 0;
    int hit_something, pass_through_count;
    float bestScore = 0.0f, secondScore = 0.0f;
    float dist_to_target_a;
    float angle0, angle1;
    int n;
    Tgt *candidate;
    int list_index;
    float dist, heading_diff, facing_diff, forward_dot, planar_length, score, up_projection, heading_score, distance_score;
    float dist_to_first;
    float *pvars_a, *pvars_b;
    Tgt *target_a, *target_b;
    float length, blend;
    float amp, height, angle, old, cd;
    int mirror_index;
    Tgt *hit_moby;
    float *hit_pvars;
    float *axis_part, up_projection_a, *info_a;
    int hit_delay_a;
    float up_projection_b, *info_b;
    int hit_delay_b;
    float ksize, kf, side_sign;
    int j1, j2;
    float *spark_offset;
    int spin;
    float spark_size, cd2;
    Vec *prev;
    float candidate_up_projection, planar_dist;
    /* Declared here, not in its block: k's pseudo number sets the bucket of k + 1 in the
       gcse hash, which orders the spill slots at 0x394 and 0x398. */
    short fade;
    int k;

    g_tether_l19_wave_phase = FastAddRotations(g_tether_l19_wave_phase, g_tether_l19_wave_speed);
    g_tether_l19_twist_phase = fast_subtract_rotations(g_tether_l19_twist_phase, g_tether_l19_twist_speed);
    g_tether_l19_second_phase = FastAddRotations(g_tether_l19_second_phase, g_tether_l19_second_speed);

    if (tether->lockA == 0 || (locked && tether->lockB == 0)) {
        if (tether->lockB != 0) {
            tether->lockA = tether->lockB;
            tether->u.s.h40 = tether->u.s.h42;
            tether->lockB = 0;
            tether->u.s.h42 = 0;
        } else {
            /* No target held: score every moby of class id 5 and keep the two best. The target
               vectors serve as scratch here. */
            list_index = 0;
            for (candidate = g_moby_pointer_list[0]; candidate != 0; candidate = g_moby_pointer_list[++list_index]) {
                if (candidate != tether->lockA && candidate != tether->lockB) {
                    if (candidate != 0 && candidate->cls != 0 && candidate->cls->id == 5) {
                        if (candidate->kind != 0xFE) {
                        if (candidate->kind != 0xFD) {
                            if (moby_get_private_value_0(candidate) != 0) {
                                FastVecSub(target_vec_a, candidate->pos, tether);
                                if (g_hero_l19_lock_flag != 0) {
                                    up_projection = FastVecDot(target_vec_a, g_hero_state.ent + 0xE0);
                                    FastVecScale(target_vec_b, g_hero_state.ent + 0xE0, up_projection);
                                    FastVecSub(temp_vec, target_vec_a, target_vec_b);
                                    dist = FastVecLength(temp_vec);
                                } else {
                                    dist = vec_length_xy(target_vec_a);
                                }
                                if (!(g_tether_l19_reach_distance < dist)) {
                                    heading_diff = FastDiffRots(g_hero_l19_state_block[0x158 / 4], mat_fast_helper_a(candidate->pos[0] - g_hero_l19_state_block[0x140 / 4], candidate->pos[1] - g_hero_l19_state_block[0x144 / 4]));
                                    if (!(g_tether_l19_angle_limit < heading_diff)) {
                                        /* Dead on every path, but retail keeps it: the zero is reused by the
                                           `planar_length` test below ($f21, c.eq.s). */
                                        facing_diff = 0.0f;
                                        if (g_hero_l19_lock_flag != 0) {
                                            FastVecSub(target_vec_b, candidate->pos, &g_hero_state.x);
                                            candidate_up_projection = FastVecDot(target_vec_b, g_hero_state.ent + 0xE0);
                                            FastVecScale(temp_vec, g_hero_state.ent + 0xE0, candidate_up_projection);
                                            FastVecSub(target_vec_b, target_vec_b, temp_vec);
                                            forward_dot = FastVecDot(target_vec_b, g_hero_state.ent + 0xC0);
                                            planar_length = FastVecLength(target_vec_b);
                                            if (planar_length == 0.0f)
                                                continue;
                                            facing_diff = 1.5707964f - math_fast_angle_helper(forward_dot / planar_length);
                                        } else {
                                            facing_diff = FastDiffRots(mat_fast_helper_a(candidate->pos[0] - g_hero_state.x, candidate->pos[1] - g_hero_state.y), g_hero_state.f98);
                                        }
                                            if (!(g_tether_l19_score_limit < facing_diff)) {
                                                heading_score = (g_tether_l19_angle_limit - heading_diff) / g_tether_l19_angle_limit;
                                                distance_score = (g_tether_l19_reach_distance - dist) / g_tether_l19_reach_distance;
                                                score = heading_score * g_tether_l19_score_weight + distance_score;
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
            if (math_fast_float_d(&g_lock_tether_flash_timer) != 0)
                g_lock_tether_flash_timer = 0xA;
        }
    }
    if (second != 0 && locked) {
        dist_to_first = fast_vec_dist(tether, best->pos);
        if (dist_to_first < g_tether_l19_reach_distance && dist_to_first + fast_vec_dist(best->pos, second->pos) < g_tether_l19_reach_distance) {
            tether->u.s.h42 = 0;
            tether->lockB = second;
        }
    }
    dist_to_target_a = 0.0f;
    if (tether->lockA != 0) {
        pvars_a = moby_get_private_value_0(tether->lockA);
        target_a = tether->lockA;
        qcopy(target_vec_a, target_a->pos);
        FastVecScale(target_vec_b, (char *)target_a + 0xE0, pvars_a[4]);
        FastVecAdd(target_vec_a, target_vec_a, target_vec_b);
        dist_to_target_a = fast_vec_dist(tether, target_vec_a);
        reach = dist_to_target_a * 0.05f;
    }
    if (tether->lockB != 0) {
        pvars_b = moby_get_private_value_0(tether->lockB);
        target_b = tether->lockB;
        qcopy(target_vec_b, target_b->pos);
        FastVecScale(temp_vec, (char *)target_b + 0xE0, pvars_b[4]);
        FastVecAdd(target_vec_b, target_vec_b, temp_vec);
        reach = (fast_vec_dist(target_vec_a, target_vec_b) + dist_to_target_a) * 0.05f;
    }
    if (locked)
        g_tether_l19_effect_color = 0x207F20;
    else
        g_tether_l19_effect_color = 0x7F2020;
    vec_clear_128(temp_vec);
    make_hit_descriptor(&segment_hit, self, 0x210000, temp_vec, (&g_item_l19_record_table[g_item_slot_to_record.cur])->f70);
    segment_hit.kind = 5;
    segment_hit.flag = 1;
    segment_hit.tag = self->tag;
    tether->count = 0x14;
    coll_process_hit(tether, 0x10, g_hero_state.ent, &segment_hit, 0.3f);
    FastVecSub(direction, tether->end, tether);
    vec_scale_to_length(direction, direction, 1.0f);
    if (tether->lockA != 0 || tether->lockB != 0) {
        FastVecCross(segment_offset, direction, (char *)&g_hero_state + 0x2C0);
        math_apply_axis_rotation_to_quat(direction, direction, segment_offset, 0.17453295f);
    }
    hit_something = 0;
    FastVecScale(pull_dir, direction, reach);
    pass_through_count = 0;
    /* These named pointers, and the short locals below, are live but also steer: each adds
       insns that exist at gcse and die later (asm operands keep the copy; the sign extension
       dies at combine). gcse's hash needs 677 buckets, max_cuid >= 1352, for retail's spill
       slots. See F4 in docs/contributing/matching-blockers.md. */
    {
        float *anchor = tether->start;
        qcopy(&g_tether_l19_points[0][0], anchor);
    }
    {
        float *anchor = tether->start;
        qcopy(&g_tether_l19_points[1][0], anchor);
    }
    {
    int i;
    for (i = 1; i < 20; i++) {
        amp = g_tether_l19_amp_start + (g_tether_l19_amp_end - g_tether_l19_amp_start) * (IntToFloat(i) * 0.05f);
        height = amp * math_fast_sin_or_cos_b(math_wrap_angle_to_pi(g_tether_l19_wave_phase + (float)i * g_tether_l19_wave_spacing));
        height += math_random_signed_float_range(g_tether_l19_jitter_min, g_tether_l19_jitter_max);
        old = g_tether_l19_point_heights[i];
        g_tether_l19_point_heights[i] = height;
        g_tether_l19_points[0][i].f[2] = g_tether_l19_points[0][i].f[2] - old;
        vec_transform_or_copy(&g_tether_l19_points[0][i], &g_tether_l19_points[0][i]);
        FastVecSub(segment_offset, &g_tether_l19_points[0][i], g_tether_segment_rest[i]);
        lerp_vector(pull_vec, segment_offset, pull_dir, 0.85f);
        {
            float cm = FastVecLength(pull_vec);
            if (cm == 0.0f) {
                prev = &g_tether_l19_points[0][i - 1];
                qcopy(&g_tether_l19_points[0][i], prev);
            } else {
                FastVecScale(pull_vec, pull_vec, reach / cm);
                FastVecAdd(&g_tether_l19_points[0][i], g_tether_segment_rest[i], pull_vec);
                qcopy(pull_dir, pull_vec);
            }
        }
        g_tether_l19_points[0][i].f[2] = g_tether_l19_points[0][i].f[2] + height;
        FastVecSub(segment_offset, &g_tether_l19_points[0][i], g_tether_segment_rest[i]);
        if (tether->lockA != 0) {
            if (!locked || tether->lockB == 0) {
                FastVecSub(scratch, target_vec_a, &g_tether_l19_points[0][i]);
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
                    lerp_vector(pull_dir, pull_dir, scratch, blend);
                }
            } else {
                if (i >= 10)
                    FastVecSub(scratch, target_vec_b, &g_tether_l19_points[0][i]);
                else
                    FastVecSub(scratch, target_vec_a, &g_tether_l19_points[0][i]);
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
                    lerp_vector(pull_dir, pull_dir, scratch, blend);
                }
            }
        }
        if (i < 10) {
            angle = math_wrap_angle_to_pi(g_tether_l19_twist_phase + (float)i * g_tether_l19_twist_spacing);
            amp = g_tether_l19_second_amp * math_fast_sin_or_cos_b(math_wrap_angle_to_pi(g_tether_l19_second_phase + (float)i * g_tether_l19_second_spacing));
            qcopy(&g_tether_l19_points[1][i], &g_tether_l19_points[0][i]);
            height = amp * math_fast_sin_or_cos_b(angle) + math_random_signed_float_range(0.0f, 0.1f);
            g_tether_l19_height_offsets[i] = height;
            g_tether_l19_points[1][i].f[2] = g_tether_l19_points[1][i].f[2] + height;
            {
                float bearing = FastAddRotations(mat_fast_helper_a(segment_offset[0], segment_offset[1]), 1.5707965f);
                {
                    float radial = g_tether_l19_radial_scale * math_fast_sin_or_cos_a(angle);
                    wobble[0] = math_fast_sin_or_cos_a(bearing) * radial;
                    wobble[1] = math_fast_sin_or_cos_b(bearing) * radial;
                    wobble[2] = 0.0f;
                    qcopy_nc(&g_tether_wobble_offsets[i], wobble);
                }
            }
            FastVecAdd(&g_tether_l19_points[1][i], &g_tether_l19_points[1][i], wobble);
        } else {
            mirror_index = 0x15 - i;
            qcopy(&g_tether_l19_points[1][i], &g_tether_l19_points[0][i]);
            g_tether_l19_points[1][i].f[2] = g_tether_l19_points[1][i].f[2] + g_tether_l19_height_offsets[mirror_index];
            FastVecAdd(&g_tether_l19_points[1][i], &g_tether_l19_points[1][i], &g_tether_wobble_offsets[mirror_index]);
            qcopy(wobble, &g_tether_wobble_offsets[i]);
        }
        if (i >= 2 && (i == 0x13 || !(i & 1))) {
            FastVecSub(temp_vec, &g_tether_l19_points[0][i], g_hero_origin_vec);
            if (g_hero_l19_lock_flag != 0) {
                float cpj = FastVecDot(temp_vec, g_hero_state.ent + 0xE0);
                {
                    char *ax = g_hero_state.ent + 0xE0;
                    FastVecScale(scratch, ax, cpj);
                    FastVecSub(temp_vec, temp_vec, scratch);
                }
            } else {
                *(int *)&temp_vec[2] = 0;
            }
            planar_dist = FastVecLength(temp_vec);
            if (planar_dist == 0.0f)
                temp_vec[2] = 1.0f;
            else
                FastVecScale(temp_vec, temp_vec, 1.0f / planar_dist);
            temp_vec[3] = 5627.925f;
            qcopy(&segment_hit, temp_vec);
            hit_something = CollLine(g_tether_l19_segment_starts[i], &g_tether_l19_points[0][i], 0x10, self, 0);
            if (hit_something != 0) {
                hit_moby = g_coll_line_result.hit;
                if (hit_moby != 0) {
                    hit_pvars = moby_get_private_value_0(hit_moby);
                    if (hit_pvars == 0) {
                        QueueMobyImpact(hit_moby, &segment_hit);
                    } else if (hit_moby->cls == 0 || hit_moby->cls->id != 5) {
                        QueueMobyImpact(hit_moby, &segment_hit);
                    } else {
                        hit_something = 0;
                        pass_through_mobies[pass_through_count++] = hit_moby;
                        hit_moby->f98 = 0;
                    }
                }
                if (hit_something != 0) {
                    qcopy(&g_tether_l19_points[0][i], g_coll_line_result.pos);
                    {
                        short last = i;
                        tether->count = last;
                    }
                    qcopy(tether->end, g_coll_line_result.pos);
                    if (g_coll_line_result.hit == 0) {
                        tether->lockA = 0;
                        tether->u.s.h40 = 0;
                    }
                    break;
                }
            }
        }
    }
    }
    /* Restore the word at 0x98, zeroed above so later segments' line checks pass these mobies. */
    for (n = 0; n < pass_through_count; n++)
        pass_through_mobies[n]->f98 = pass_through_mobies[n]->cls->f10;
    if (hit_something == 0)
        qcopy(tether->end, &g_tether_l19_end_vec);
    /* Sends a hit to the first target only while its halfwords at 0x40 and 0x44 are both zero;
       0x44 is then set to 5 or 1, probably a delay until the next hit. */
    if (tether->lockA != 0 && (tether->u.q & 0x0000FFFF0000FFFFUL) == 0) {
        axis_part = hit_buf.q;
        FastVecSub(scratch, tether->lockA->pos, g_hero_origin_vec);
        if (g_hero_l19_lock_flag != 0) {
            up_projection_a = FastVecDot(scratch, g_hero_state.ent + 0xE0);
            FastVecScale(axis_part, g_hero_state.ent + 0xE0, up_projection_a);
            FastVecSub(scratch, scratch, axis_part);
        } else {
            *(int *)&scratch[2] = 0;
        }
        vec_scale_to_length(scratch, scratch, 1.0f);
        scratch[3] = 5627.925f;
        make_hit_descriptor(&hit_buf.a.r, self, 0x210000, scratch, (&g_item_l19_record_table[g_item_slot_to_record.cur])->f70);
        hit_buf.a.r.kind = 5;
        hit_buf.a.r.flag = 3;
        hit_buf.a.r.tag = self->tag;
        hit_delay_a = 5;
        QueueMobyImpact(tether->lockA, &hit_buf.a.r);
        info_a = moby_get_private_value_0(tether->lockA);
        if (info_a != 0) {
            if (((short *)info_a)[2] == 1)
                hit_delay_a = 1;
        }
        {
            short result = hit_delay_a;
            tether->u.s.h44 = result;
        }
    }
    if (tether->lockB != 0 && (tether->u.q & 0xFFFF0000FFFF0000UL) == 0) {
        FastVecSub(scratch, tether->lockB->pos, g_hero_origin_vec);
        if (g_hero_l19_lock_flag != 0) {
            up_projection_b = FastVecDot(scratch, g_hero_state.ent + 0xE0);
            FastVecScale(hit_buf.q, g_hero_state.ent + 0xE0, up_projection_b);
            FastVecSub(scratch, scratch, hit_buf.q);
        } else {
            *(int *)&scratch[2] = 0;
        }
        vec_scale_to_length(scratch, scratch, 1.0f);
        scratch[3] = 5627.925f;
        make_hit_descriptor(&hit_buf.b.r, self, 0x210000, scratch, (&g_item_l19_record_table[g_item_slot_to_record.cur])->f70);
        hit_buf.b.r.kind = 5;
        hit_buf.b.r.flag = 3;
        hit_buf.b.r.tag = self->tag;
        hit_delay_b = 5;
        QueueMobyImpact(tether->lockB, &hit_buf.b.r);
        info_b = moby_get_private_value_0(tether->lockB);
        if (info_b != 0) {
            if (((short *)info_b)[2] == 1)
                hit_delay_b = 1;
        }
        {
            short result = hit_delay_b;
            tether->u.s.h46 = result;
        }
    }
    for (k = 0; k < 4; k++) {
        if (k < 2) {
            {
                float *from = tether->start;
                qcopy(hit_buf.q, from);
            }
            ksize = 0.4f;
        } else {
            qcopy(hit_buf.q, tether->end);
            ksize = 0.5f;
        }
        if (FastDecTimer(&g_lock_tether_timers[k]) != 0) {
            g_lock_tether_timers[k] = g_lock_tether_timer_resets[k];
            g_lock_tether_fades[k] = 0;
            angle0 = math_random_signed_float_range(0.52359885f, 1.0471977f);
            angle1 = math_random_float_range(-1.0471977f, 0.17453295f);
            FastVecScale(scratch, direction, ksize);
            math_apply_axis_rotation_to_quat(scratch, scratch, g_tether_axis_vectors, angle1);
            math_apply_axis_rotation_to_quat(scratch, scratch, g_tether_axis_vectors + 0x10, angle0);
            qcopy(&g_tether_l19_spark_nodes[k].v[0], hit_buf.q);
            side_sign = 1.0f;
            FastVecAdd(&g_tether_l19_spark_nodes[k].v[1], hit_buf.q, scratch);
            for (j1 = 2; j1 < 5; j1++) {
                FastVecSub(hit_buf.q + 4, &g_tether_spark_headers[k].p[j1 - 1], g_hero_origin_vec);
                kf = math_random_float_range(0.17453295f, 0.9599312f) * side_sign;
                side_sign = -side_sign;
                math_apply_axis_rotation_to_quat(scratch, scratch, hit_buf.q + 4, kf);
                FastVecAdd(g_tether_l19_spark_nodes[k].v + j1, &g_tether_spark_headers[k].p[j1 - 1], scratch);
            }
        } else {
            for (j2 = 1; j2 < 5; j2++) {
                spark_offset = spark_offsets[j2];
                FastVecSub(spark_offset, g_tether_l19_spark_nodes[k].v + j2, &g_tether_spark_headers[k].p[j2 - 1]);
                spark_offset[0] = spark_offset[0] + math_random_signed_float_range(0.0f, 0.1f);
                spark_offset[1] = spark_offset[1] + math_random_signed_float_range(0.0f, 0.1f);
                spark_offset[2] = spark_offset[2] + math_random_signed_float_range(0.0f, 0.1f);
            }
            qcopy(&g_tether_l19_spark_nodes[k].v[0], hit_buf.q);
            for (j2 = 1; j2 < 5; j2++)
                FastVecAdd(g_tether_l19_spark_nodes[k].v + j2, &g_tether_spark_headers[k].p[j2 - 1], spark_offsets[j2]);
            {
                int x = g_lock_tether_x_positions[k];
                int y = g_lock_tether_timers[k];
                if (x < y)
                    x = y - x;
                else
                    x = x - y;
                kf = IntToFloat(x);
                kf = kf / IntToFloat(0xF);
            }
            {
                fade = FloatToInt((1.0f - kf) * 32.0f);
                g_lock_tether_fades[k] = fade;
            }
        }
    }
    {
        angle0 = math_random_signed_float_range(0.52359885f, 1.0471977f);
        angle1 = math_random_float_range(-0.52359885f, 1.0471977f);
        FastVecScale(scratch, direction, g_tether_l19_direction_scale);
        math_apply_axis_rotation_to_quat(scratch, scratch, g_tether_axis_vectors, angle1);
        math_apply_axis_rotation_to_quat(scratch, scratch, g_tether_axis_vectors + 0x10, angle0);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        spark_size = math_random_float_range(0.2f, 0.6f);
        part_spawn_ground_effect(tether, 0xF, spark_size * 0.3f, spark_size, g_tether_l19_effect_color | 0x7F000000, 0, spin, scratch, 1, 0.0f);
        spin = -spin;
        part_spawn_ground_effect(tether, 0xF, spark_size * 0.15f, spark_size * 0.5f, 0x307F7F7F, 0, spin, scratch, 1, 0.0f);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        spark_size = math_random_float_range(0.15f, 3.0f);
        part_spawn_ground_effect(tether->end, 0xC, spark_size * 0.1f, spark_size, g_tether_l19_effect_color | 0x7F000000, 0, spin, g_particle_effect_template, 1, 0.0f);
    }
}

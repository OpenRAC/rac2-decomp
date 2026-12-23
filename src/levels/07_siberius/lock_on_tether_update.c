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
extern Slot g_weapon_record_table[];
extern Cam g_hero_state;
extern char g_tether_axis_vectors[];
extern int g_hero_l07_lock_flag;
extern float g_default_hit_direction[] MACRO_ADDR;
extern int g_tether_l07_timer;
extern short g_tether_l07_countdown_table[] MACRO_ADDR;
extern short g_tether_l07_fade_table[] MACRO_ADDR;
extern short g_tether_reload_table[] MACRO_ADDR;
extern short g_tether_l07_offset_table[] MACRO_ADDR;
extern float g_hero_l07_state_block[];
extern char g_hero_position_block[];
/* The collision query's result: what the segment hit, and where. */
typedef struct HitResult {
    Tgt *hit;                           /* 0x0 */
    int pad;
    float pos[4];                       /* 0x8 */
} HitResult;
extern HitResult g_hit_l07_result;
extern Tgt *g_target_l07_list[];
extern float g_tether_l07_start_points[][4], g_tether_l07_link_offsets[][4];
extern Vec g_tether_l07_link_positions[2][20];
extern V4 g_tether_default_point;
extern float g_tether_heights_a[];
extern Vec g_tether_l07_side_shifts[];
extern float g_tether_heights_b[];
typedef struct { V4 v[5]; } Node5;
typedef struct { V4 hdr; V4 p[4]; } Hdr5;
extern Hdr5 g_tether_l07_hit_headers[];
extern Node5 g_tether_l07_nodes[];

extern float g_tether_l07_reach __attribute__((sda));
extern float g_tether_l07_side_angle_limit __attribute__((sda));
extern float g_tether_l07_angle_limit __attribute__((sda));
extern float g_tether_l07_wave_spacing __attribute__((sda));
extern float g_tether_l07_amp_start __attribute__((sda));
extern float g_tether_l07_amp_end __attribute__((sda));
extern float g_tether_l07_wave_phase __attribute__((sda));
extern float g_tether_l07_wave_speed __attribute__((sda));
extern float g_tether_l07_twist_phase __attribute__((sda));
extern float g_tether_l07_twist_speed __attribute__((sda));
extern float g_tether_l07_twist_spacing __attribute__((sda));
extern float g_tether_radial_amp_scale __attribute__((sda));
extern float g_tether_l07_radial_scale __attribute__((sda));
extern float g_tether_radial_phase __attribute__((sda));
extern float g_tether_radial_speed __attribute__((sda));
extern float g_tether_radial_spacing __attribute__((sda));
extern float g_tether_l07_jitter_min __attribute__((sda));
extern float g_tether_l07_jitter_max __attribute__((sda));
extern float g_tether_l07_aim_scale __attribute__((sda));
extern float g_tether_l07_score_weight __attribute__((sda));
extern int g_tether_l07_color __attribute__((sda));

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

/* Per-frame update of the lock-on tether: picks up to two targets, lays out the twenty-point
   chain with waves and collision, and spawns sparks. */
void lock_l07_on_tether_update(Moby *moby)
{
    int dual_lock = g_weapon_record_table[g_item_slot_to_record.cur].on != 0;
    float reach = g_tether_l07_reach * 0.05f;
    Rope *tether = moby->rope;
    float first_target_pos[4] __attribute__((aligned(16)));
    float second_target_pos[4] __attribute__((aligned(16)));
    float scratch_vec[4] __attribute__((aligned(16)));
    Hit shot_query __attribute__((aligned(16)));
    float aim_dir[4] __attribute__((aligned(16)));
    float link_offset[4] __attribute__((aligned(16)));
    float step_vec[4] __attribute__((aligned(16)));
    float chain_dir[4] __attribute__((aligned(16)));
    float side_shift[4] __attribute__((aligned(16)));
    Tgt *passed_targets[128];
    float temp_vec[4] __attribute__((aligned(16)));
    union {
        float q[16];
        struct { Hit r; } b;
        struct { float pad[4]; Hit r; } a;
    } hit_buf __attribute__((aligned(16)));
    float jitter[5][4] __attribute__((aligned(16)));
    Tgt *best_target = 0, *second_target = 0;
    int chain_blocked, passed_count;
    float best_score = 0.0f, second_score = 0.0f;
    float first_target_dist;
    float angle0, angle1;
    int passed_index;
    Tgt *candidate;
    int target_index;
    float dist, ang, side_angle, forward_dot, side_len, score, up_dot, angle_score, distance_score;
    float dist_to_best;
    float *first_target_info, *second_target_info;
    Tgt *locked_first, *locked_second;
    float length, blend;
    float amp, height, angle, old_height, links_left;
    int mirror_idx;
    Tgt *hit_target;
    float *hit_info;
    float *up_part, first_up_dot, *first_hit_info;
    int first_hit_code;
    float second_up_dot, *second_hit_info;
    int second_hit_code;
    float arc_length, bend_angle, bend_sign;
    int j1, j2;
    float *jitter_offset;
    int spin;
    float spark_size, end_links_left;
    Vec *prev;
    float aim_up_dot, side_dist;
    /* Declared here, not in its block: k's pseudo number sets the bucket of k + 1 in the
       gcse hash, which orders the spill slots at 0x394 and 0x398. */
    short fade;
    int k;

    g_tether_l07_wave_phase = FastAddRotations(g_tether_l07_wave_phase, g_tether_l07_wave_speed);
    g_tether_l07_twist_phase = fast_subtract_rotations(g_tether_l07_twist_phase, g_tether_l07_twist_speed);
    g_tether_radial_phase = FastAddRotations(g_tether_radial_phase, g_tether_radial_speed);

    if (tether->lockA == 0 || (dual_lock && tether->lockB == 0)) {
        if (tether->lockB != 0) {
            tether->lockA = tether->lockB;
            tether->u.s.h40 = tether->u.s.h42;
            tether->lockB = 0;
            tether->u.s.h42 = 0;
        } else {
            target_index = 0;
            for (candidate = g_target_l07_list[0]; candidate != 0; candidate = g_target_l07_list[++target_index]) {
                if (candidate != tether->lockA && candidate != tether->lockB) {
                    if (candidate != 0 && candidate->cls != 0 && candidate->cls->id == 5) {
                        if (candidate->kind != 0xFE) {
                        if (candidate->kind != 0xFD) {
                            if (moby_get_private_value_0(candidate) != 0) {
                                FastVecSub(first_target_pos, candidate->pos, tether);
                                if (g_hero_l07_lock_flag != 0) {
                                    up_dot = FastVecDot(first_target_pos, g_hero_state.ent + 0xE0);
                                    FastVecScale(second_target_pos, g_hero_state.ent + 0xE0, up_dot);
                                    FastVecSub(scratch_vec, first_target_pos, second_target_pos);
                                    dist = FastVecLength(scratch_vec);
                                } else {
                                    dist = vec_length_xy(first_target_pos);
                                }
                                if (!(g_tether_l07_reach < dist)) {
                                    ang = FastDiffRots(g_hero_l07_state_block[0x158 / 4], mat_fast_helper_a(candidate->pos[0] - g_hero_l07_state_block[0x140 / 4], candidate->pos[1] - g_hero_l07_state_block[0x144 / 4]));
                                    if (!(g_tether_l07_angle_limit < ang)) {
                                        /* Dead on every path, but retail keeps it: the zero is reused by the
                                           `sm` test below ($f21, c.eq.s). */
                                        side_angle = 0.0f;
                                        if (g_hero_l07_lock_flag != 0) {
                                            FastVecSub(second_target_pos, candidate->pos, &g_hero_state.x);
                                            aim_up_dot = FastVecDot(second_target_pos, g_hero_state.ent + 0xE0);
                                            FastVecScale(scratch_vec, g_hero_state.ent + 0xE0, aim_up_dot);
                                            FastVecSub(second_target_pos, second_target_pos, scratch_vec);
                                            forward_dot = FastVecDot(second_target_pos, g_hero_state.ent + 0xC0);
                                            side_len = FastVecLength(second_target_pos);
                                            if (side_len == 0.0f)
                                                continue;
                                            side_angle = 1.5707964f - math_fast_angle_helper(forward_dot / side_len);
                                        } else {
                                            side_angle = FastDiffRots(mat_fast_helper_a(candidate->pos[0] - g_hero_state.x, candidate->pos[1] - g_hero_state.y), g_hero_state.f98);
                                        }
                                            if (!(g_tether_l07_side_angle_limit < side_angle)) {
                                                angle_score = (g_tether_l07_angle_limit - ang) / g_tether_l07_angle_limit;
                                                distance_score = (g_tether_l07_reach - dist) / g_tether_l07_reach;
                                                score = angle_score * g_tether_l07_score_weight + distance_score;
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
            if (math_fast_float_d(&g_tether_l07_timer) != 0)
                g_tether_l07_timer = 0xA;
        }
    }
    if (second_target != 0 && dual_lock) {
        dist_to_best = fast_vec_dist(tether, best_target->pos);
        if (dist_to_best < g_tether_l07_reach && dist_to_best + fast_vec_dist(best_target->pos, second_target->pos) < g_tether_l07_reach) {
            tether->u.s.h42 = 0;
            tether->lockB = second_target;
        }
    }
    first_target_dist = 0.0f;
    if (tether->lockA != 0) {
        first_target_info = moby_get_private_value_0(tether->lockA);
        locked_first = tether->lockA;
        qcopy(first_target_pos, locked_first->pos);
        FastVecScale(second_target_pos, (char *)locked_first + 0xE0, first_target_info[4]);
        FastVecAdd(first_target_pos, first_target_pos, second_target_pos);
        first_target_dist = fast_vec_dist(tether, first_target_pos);
        reach = first_target_dist * 0.05f;
    }
    if (tether->lockB != 0) {
        second_target_info = moby_get_private_value_0(tether->lockB);
        locked_second = tether->lockB;
        qcopy(second_target_pos, locked_second->pos);
        FastVecScale(scratch_vec, (char *)locked_second + 0xE0, second_target_info[4]);
        FastVecAdd(second_target_pos, second_target_pos, scratch_vec);
        reach = (fast_vec_dist(first_target_pos, second_target_pos) + first_target_dist) * 0.05f;
    }
    if (dual_lock)
        g_tether_l07_color = 0x207F20;
    else
        g_tether_l07_color = 0x7F2020;
    vec_clear_128(scratch_vec);
    make_hit_descriptor(&shot_query, moby, 0x210000, scratch_vec, (&g_weapon_record_table[g_item_slot_to_record.cur])->f70);
    shot_query.kind = 5;
    shot_query.flag = 1;
    shot_query.tag = moby->tag;
    tether->count = 0x14;
    coll_process_hit(tether, 0x10, g_hero_state.ent, &shot_query, 0.3f);
    FastVecSub(aim_dir, tether->b, tether);
    vec_scale_to_length(aim_dir, aim_dir, 1.0f);
    if (tether->lockA != 0 || tether->lockB != 0) {
        FastVecCross(link_offset, aim_dir, (char *)&g_hero_state + 0x2C0);
        math_apply_axis_rotation_to_quat(aim_dir, aim_dir, link_offset, 0.17453295f);
    }
    chain_blocked = 0;
    FastVecScale(chain_dir, aim_dir, reach);
    passed_count = 0;
    /* These named pointers, and the short locals below, are live but also steer: each adds
       insns that exist at gcse and die later (asm operands keep the copy; the sign extension
       dies at combine). gcse's hash needs 677 buckets, max_cuid >= 1352, for retail's spill
       slots. See F4 in docs/contributing/matching-blockers.md. */
    {
        float *anchor = tether->a;
        qcopy(&g_tether_l07_link_positions[0][0], anchor);
    }
    {
        float *anchor = tether->a;
        qcopy(&g_tether_l07_link_positions[1][0], anchor);
    }
    {
    int i;
    for (i = 1; i < 20; i++) {
        amp = g_tether_l07_amp_start + (g_tether_l07_amp_end - g_tether_l07_amp_start) * (IntToFloat(i) * 0.05f);
        height = amp * math_fast_sin_or_cos_b(math_wrap_angle_to_pi(g_tether_l07_wave_phase + (float)i * g_tether_l07_wave_spacing));
        height += math_random_signed_float_range(g_tether_l07_jitter_min, g_tether_l07_jitter_max);
        old_height = g_tether_heights_a[i];
        g_tether_heights_a[i] = height;
        g_tether_l07_link_positions[0][i].f[2] = g_tether_l07_link_positions[0][i].f[2] - old_height;
        vec_transform_or_copy(&g_tether_l07_link_positions[0][i], &g_tether_l07_link_positions[0][i]);
        FastVecSub(link_offset, &g_tether_l07_link_positions[0][i], g_tether_l07_link_offsets[i]);
        lerp_vector(step_vec, link_offset, chain_dir, 0.85f);
        {
            float chain_len = FastVecLength(step_vec);
            if (chain_len == 0.0f) {
                prev = &g_tether_l07_link_positions[0][i - 1];
                qcopy(&g_tether_l07_link_positions[0][i], prev);
            } else {
                FastVecScale(step_vec, step_vec, reach / chain_len);
                FastVecAdd(&g_tether_l07_link_positions[0][i], g_tether_l07_link_offsets[i], step_vec);
                qcopy(chain_dir, step_vec);
            }
        }
        g_tether_l07_link_positions[0][i].f[2] = g_tether_l07_link_positions[0][i].f[2] + height;
        FastVecSub(link_offset, &g_tether_l07_link_positions[0][i], g_tether_l07_link_offsets[i]);
        if (tether->lockA != 0) {
            if (!dual_lock || tether->lockB == 0) {
                FastVecSub(temp_vec, first_target_pos, &g_tether_l07_link_positions[0][i]);
                length = FastVecLength(temp_vec);
                if (length != 0.0f) {
                    if (i == 0x13) {
                        blend = 0.5f;
                        reach = length;
                    } else if (i >= 0x10) {
                        blend = 0.5f;
                        links_left = IntToFloat(0x13 - i);
                        reach = length / links_left;
                    } else {
                        blend = 0.1f;
                    }
                    FastVecScale(temp_vec, temp_vec, reach / length);
                    lerp_vector(chain_dir, chain_dir, temp_vec, blend);
                }
            } else {
                if (i >= 10)
                    FastVecSub(temp_vec, second_target_pos, &g_tether_l07_link_positions[0][i]);
                else
                    FastVecSub(temp_vec, first_target_pos, &g_tether_l07_link_positions[0][i]);
                length = FastVecLength(temp_vec);
                if (length != 0.0f) {
                    if (i == 9 || i == 0x13) {
                        blend = 0.7f;
                        reach = length;
                    } else if (i >= 5 && i < 10) {
                        blend = 0.7f;
                        links_left = IntToFloat(9 - i);
                        reach = length / links_left;
                    } else if (i >= 0xF) {
                        blend = 0.7f;
                        end_links_left = IntToFloat(0x13 - i);
                        reach = length / end_links_left;
                    } else {
                        blend = 0.2f;
                    }
                    FastVecScale(temp_vec, temp_vec, reach / length);
                    lerp_vector(chain_dir, chain_dir, temp_vec, blend);
                }
            }
        }
        if (i < 10) {
            angle = math_wrap_angle_to_pi(g_tether_l07_twist_phase + (float)i * g_tether_l07_twist_spacing);
            amp = g_tether_radial_amp_scale * math_fast_sin_or_cos_b(math_wrap_angle_to_pi(g_tether_radial_phase + (float)i * g_tether_radial_spacing));
            qcopy(&g_tether_l07_link_positions[1][i], &g_tether_l07_link_positions[0][i]);
            height = amp * math_fast_sin_or_cos_b(angle) + math_random_signed_float_range(0.0f, 0.1f);
            g_tether_heights_b[i] = height;
            g_tether_l07_link_positions[1][i].f[2] = g_tether_l07_link_positions[1][i].f[2] + height;
            {
                float bearing = FastAddRotations(mat_fast_helper_a(link_offset[0], link_offset[1]), 1.5707965f);
                {
                    float radial = g_tether_l07_radial_scale * math_fast_sin_or_cos_a(angle);
                    side_shift[0] = math_fast_sin_or_cos_a(bearing) * radial;
                    side_shift[1] = math_fast_sin_or_cos_b(bearing) * radial;
                    side_shift[2] = 0.0f;
                    qcopy_nc(&g_tether_l07_side_shifts[i], side_shift);
                }
            }
            FastVecAdd(&g_tether_l07_link_positions[1][i], &g_tether_l07_link_positions[1][i], side_shift);
        } else {
            mirror_idx = 0x15 - i;
            qcopy(&g_tether_l07_link_positions[1][i], &g_tether_l07_link_positions[0][i]);
            g_tether_l07_link_positions[1][i].f[2] = g_tether_l07_link_positions[1][i].f[2] + g_tether_heights_b[mirror_idx];
            FastVecAdd(&g_tether_l07_link_positions[1][i], &g_tether_l07_link_positions[1][i], &g_tether_l07_side_shifts[mirror_idx]);
            qcopy(side_shift, &g_tether_l07_side_shifts[i]);
        }
        if (i >= 2 && (i == 0x13 || !(i & 1))) {
            FastVecSub(scratch_vec, &g_tether_l07_link_positions[0][i], g_hero_position_block);
            if (g_hero_l07_lock_flag != 0) {
                float ray_proj = FastVecDot(scratch_vec, g_hero_state.ent + 0xE0);
                {
                    char *up_axis = g_hero_state.ent + 0xE0;
                    FastVecScale(temp_vec, up_axis, ray_proj);
                    FastVecSub(scratch_vec, scratch_vec, temp_vec);
                }
            } else {
                *(int *)&scratch_vec[2] = 0;
            }
            side_dist = FastVecLength(scratch_vec);
            if (side_dist == 0.0f)
                scratch_vec[2] = 1.0f;
            else
                FastVecScale(scratch_vec, scratch_vec, 1.0f / side_dist);
            scratch_vec[3] = 5627.925f;
            qcopy(&shot_query, scratch_vec);
            chain_blocked = CollLine(g_tether_l07_start_points[i], &g_tether_l07_link_positions[0][i], 0x10, moby, 0);
            if (chain_blocked != 0) {
                hit_target = g_hit_l07_result.hit;
                if (hit_target != 0) {
                    hit_info = moby_get_private_value_0(hit_target);
                    if (hit_info == 0) {
                        QueueMobyImpact(hit_target, &shot_query);
                    } else if (hit_target->cls == 0 || hit_target->cls->id != 5) {
                        QueueMobyImpact(hit_target, &shot_query);
                    } else {
                        chain_blocked = 0;
                        passed_targets[passed_count++] = hit_target;
                        hit_target->f98 = 0;
                    }
                }
                if (chain_blocked != 0) {
                    qcopy(&g_tether_l07_link_positions[0][i], g_hit_l07_result.pos);
                    {
                        short last = i;
                        tether->count = last;
                    }
                    qcopy(tether->b, g_hit_l07_result.pos);
                    if (g_hit_l07_result.hit == 0) {
                        tether->lockA = 0;
                        tether->u.s.h40 = 0;
                    }
                    break;
                }
            }
        }
    }
    }
    for (passed_index = 0; passed_index < passed_count; passed_index++)
        passed_targets[passed_index]->f98 = passed_targets[passed_index]->cls->f10;
    if (chain_blocked == 0)
        qcopy(tether->b, &g_tether_default_point);
    /* Sends each locked target one impact, only while its halfwords at +0x40 and +0x44 (second
       target: +0x42 and +0x46) are both zero. */
    if (tether->lockA != 0 && (tether->u.q & 0x0000FFFF0000FFFFUL) == 0) {
        up_part = hit_buf.q;
        FastVecSub(temp_vec, tether->lockA->pos, g_hero_position_block);
        if (g_hero_l07_lock_flag != 0) {
            first_up_dot = FastVecDot(temp_vec, g_hero_state.ent + 0xE0);
            FastVecScale(up_part, g_hero_state.ent + 0xE0, first_up_dot);
            FastVecSub(temp_vec, temp_vec, up_part);
        } else {
            *(int *)&temp_vec[2] = 0;
        }
        vec_scale_to_length(temp_vec, temp_vec, 1.0f);
        temp_vec[3] = 5627.925f;
        make_hit_descriptor(&hit_buf.a.r, moby, 0x210000, temp_vec, (&g_weapon_record_table[g_item_slot_to_record.cur])->f70);
        hit_buf.a.r.kind = 5;
        hit_buf.a.r.flag = 3;
        hit_buf.a.r.tag = moby->tag;
        first_hit_code = 5;
        QueueMobyImpact(tether->lockA, &hit_buf.a.r);
        first_hit_info = moby_get_private_value_0(tether->lockA);
        if (first_hit_info != 0) {
            if (((short *)first_hit_info)[2] == 1)
                first_hit_code = 1;
        }
        {
            short result = first_hit_code;
            tether->u.s.h44 = result;
        }
    }
    if (tether->lockB != 0 && (tether->u.q & 0xFFFF0000FFFF0000UL) == 0) {
        FastVecSub(temp_vec, tether->lockB->pos, g_hero_position_block);
        if (g_hero_l07_lock_flag != 0) {
            second_up_dot = FastVecDot(temp_vec, g_hero_state.ent + 0xE0);
            FastVecScale(hit_buf.q, g_hero_state.ent + 0xE0, second_up_dot);
            FastVecSub(temp_vec, temp_vec, hit_buf.q);
        } else {
            *(int *)&temp_vec[2] = 0;
        }
        vec_scale_to_length(temp_vec, temp_vec, 1.0f);
        temp_vec[3] = 5627.925f;
        make_hit_descriptor(&hit_buf.b.r, moby, 0x210000, temp_vec, (&g_weapon_record_table[g_item_slot_to_record.cur])->f70);
        hit_buf.b.r.kind = 5;
        hit_buf.b.r.flag = 3;
        hit_buf.b.r.tag = moby->tag;
        second_hit_code = 5;
        QueueMobyImpact(tether->lockB, &hit_buf.b.r);
        second_hit_info = moby_get_private_value_0(tether->lockB);
        if (second_hit_info != 0) {
            if (((short *)second_hit_info)[2] == 1)
                second_hit_code = 1;
        }
        {
            short result = second_hit_code;
            tether->u.s.h46 = result;
        }
    }
    /* Four jagged five-point arcs, two at the start of the chain and two at its end. Each is
       re-rolled when its countdown expires and only jittered in between. */
    for (k = 0; k < 4; k++) {
        if (k < 2) {
            {
                float *from = tether->a;
                qcopy(hit_buf.q, from);
            }
            arc_length = 0.4f;
        } else {
            qcopy(hit_buf.q, tether->b);
            arc_length = 0.5f;
        }
        if (FastDecTimer(&g_tether_l07_countdown_table[k]) != 0) {
            g_tether_l07_countdown_table[k] = g_tether_reload_table[k];
            g_tether_l07_fade_table[k] = 0;
            angle0 = math_random_signed_float_range(0.52359885f, 1.0471977f);
            angle1 = math_random_float_range(-1.0471977f, 0.17453295f);
            FastVecScale(temp_vec, aim_dir, arc_length);
            math_apply_axis_rotation_to_quat(temp_vec, temp_vec, g_tether_axis_vectors, angle1);
            math_apply_axis_rotation_to_quat(temp_vec, temp_vec, g_tether_axis_vectors + 0x10, angle0);
            qcopy(&g_tether_l07_nodes[k].v[0], hit_buf.q);
            bend_sign = 1.0f;
            FastVecAdd(&g_tether_l07_nodes[k].v[1], hit_buf.q, temp_vec);
            for (j1 = 2; j1 < 5; j1++) {
                FastVecSub(hit_buf.q + 4, &g_tether_l07_hit_headers[k].p[j1 - 1], g_hero_position_block);
                bend_angle = math_random_float_range(0.17453295f, 0.9599312f) * bend_sign;
                bend_sign = -bend_sign;
                math_apply_axis_rotation_to_quat(temp_vec, temp_vec, hit_buf.q + 4, bend_angle);
                FastVecAdd(g_tether_l07_nodes[k].v + j1, &g_tether_l07_hit_headers[k].p[j1 - 1], temp_vec);
            }
        } else {
            for (j2 = 1; j2 < 5; j2++) {
                jitter_offset = jitter[j2];
                FastVecSub(jitter_offset, g_tether_l07_nodes[k].v + j2, &g_tether_l07_hit_headers[k].p[j2 - 1]);
                jitter_offset[0] = jitter_offset[0] + math_random_signed_float_range(0.0f, 0.1f);
                jitter_offset[1] = jitter_offset[1] + math_random_signed_float_range(0.0f, 0.1f);
                jitter_offset[2] = jitter_offset[2] + math_random_signed_float_range(0.0f, 0.1f);
            }
            qcopy(&g_tether_l07_nodes[k].v[0], hit_buf.q);
            for (j2 = 1; j2 < 5; j2++)
                FastVecAdd(g_tether_l07_nodes[k].v + j2, &g_tether_l07_hit_headers[k].p[j2 - 1], jitter[j2]);
            {
                int x = g_tether_l07_offset_table[k];
                int y = g_tether_l07_countdown_table[k];
                if (x < y)
                    x = y - x;
                else
                    x = x - y;
                bend_angle = IntToFloat(x);
                bend_angle = bend_angle / IntToFloat(0xF);
            }
            {
                fade = FloatToInt((1.0f - bend_angle) * 32.0f);
                g_tether_l07_fade_table[k] = fade;
            }
        }
    }
    {
        angle0 = math_random_signed_float_range(0.52359885f, 1.0471977f);
        angle1 = math_random_float_range(-0.52359885f, 1.0471977f);
        FastVecScale(temp_vec, aim_dir, g_tether_l07_aim_scale);
        math_apply_axis_rotation_to_quat(temp_vec, temp_vec, g_tether_axis_vectors, angle1);
        math_apply_axis_rotation_to_quat(temp_vec, temp_vec, g_tether_axis_vectors + 0x10, angle0);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        spark_size = math_random_float_range(0.2f, 0.6f);
        part_spawn_ground_effect(tether, 0xF, spark_size * 0.3f, spark_size, g_tether_l07_color | 0x7F000000, 0, spin, temp_vec, 1, 0.0f);
        spin = -spin;
        part_spawn_ground_effect(tether, 0xF, spark_size * 0.15f, spark_size * 0.5f, 0x307F7F7F, 0, spin, temp_vec, 1, 0.0f);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        spark_size = math_random_float_range(0.15f, 3.0f);
        part_spawn_ground_effect(tether->b, 0xC, spark_size * 0.1f, spark_size, g_tether_l07_color | 0x7F000000, 0, spin, g_default_hit_direction, 1, 0.0f);
    }
}

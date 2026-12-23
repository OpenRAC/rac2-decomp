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
    float yaw;
    char pad2[0x2290 - 0x9C];
    char *ent;
} Cam;

typedef struct Level { char pad0[0x12]; unsigned char cur; } Level;
typedef struct Slot { char pad0[4]; unsigned char on; char pad1[0x70 - 5]; float f70; char pad2[0xE0 - 0x74]; } Slot;

extern Level g_item_slot_to_record;
extern Slot g_item_l20_record_table[];
extern Cam g_hero_state;
extern char g_tether_axis_vectors[];
extern int g_hero_l20_lock_flag_a;
extern float g_effect_color_table[] MACRO_ADDR;
extern int g_tether_l20_timer;
extern short g_tether_fade_timers[] MACRO_ADDR;
extern short g_tether_fade_values[] MACRO_ADDR;
extern short g_tether_l20_timer_resets[] MACRO_ADDR;
extern short g_tether_l20_x_positions[] MACRO_ADDR;
extern float g_hero_l20_extra_state[];
extern char g_camera_l20_position[];
/* The collision query's result: what the segment hit, and where. */
typedef struct HitResult {
    Tgt *hit;                           /* 0x0 */
    int pad;
    float pos[4];                       /* 0x8 */
} HitResult;
extern HitResult g_hit_l20_result;
extern Tgt *g_moby_target_lists[];
extern float g_tether_coll_line_starts[][4], g_tether_coll_line_offsets[][4];
extern Vec g_tether_l20_node_positions[2][20];
extern V4 g_tether_l20_end_point;
extern float g_tether_node_old_heights[];
extern Vec g_tether_l20_node_offsets[];
extern float g_tether_l20_node_heights[];
typedef struct { V4 v[5]; } Node5;
typedef struct { V4 hdr; V4 p[4]; } Hdr5;
extern Hdr5 g_tether_l20_hit_headers[];
extern Node5 g_tether_l20_hit_nodes[];

extern float g_tether_l20_reach __attribute__((sda));
extern float g_tether_l20_side_limit __attribute__((sda));
extern float g_tether_l20_angle_limit __attribute__((sda));
extern float g_tether_l20_wave_spacing_a __attribute__((sda));
extern float g_tether_l20_amp_start __attribute__((sda));
extern float g_tether_l20_amp_end __attribute__((sda));
extern float g_tether_l20_wave_phase_a __attribute__((sda));
extern float g_tether_l20_wave_speed_a __attribute__((sda));
extern float g_tether_l20_wave_phase_b __attribute__((sda));
extern float g_tether_l20_wave_speed_b __attribute__((sda));
extern float g_tether_l20_wave_spacing_b __attribute__((sda));
extern float g_tether_wave_amp_c __attribute__((sda));
extern float g_tether_l20_radial_scale __attribute__((sda));
extern float g_tether_l20_wave_phase_c __attribute__((sda));
extern float g_tether_l20_wave_speed_c __attribute__((sda));
extern float g_tether_l20_wave_spacing_c __attribute__((sda));
extern float g_tether_l20_jitter_min __attribute__((sda));
extern float g_tether_l20_jitter_max __attribute__((sda));
extern float g_tether_l20_vec_scale __attribute__((sda));
extern float g_tether_l20_score_weight __attribute__((sda));
extern int g_tether_l20_effect_color __attribute__((sda));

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

/* Updates the lock-on tether. It picks the best one or two targets in front of the player and animates the chain of points between the player and them. */
void lock_l20_on_tether_update(Moby *self)
{
    int locked = g_item_l20_record_table[g_item_slot_to_record.cur].on != 0;
    float reach = g_tether_l20_reach * 0.05f;
    Rope *tether = self->rope;
    float point_a[4] __attribute__((aligned(16)));
    float point_b[4] __attribute__((aligned(16)));
    float scratch[4] __attribute__((aligned(16)));
    Hit probe_hit __attribute__((aligned(16)));
    float aim_dir[4] __attribute__((aligned(16)));
    float node_offset[4] __attribute__((aligned(16)));
    float next_step[4] __attribute__((aligned(16)));
    float step[4] __attribute__((aligned(16)));
    float wave_offset[4] __attribute__((aligned(16)));
    Tgt *passed_targets[128];
    float pull[4] __attribute__((aligned(16)));
    union {
        float q[16];
        struct { Hit r; } b;
        struct { float pad[4]; Hit r; } a;
    } hit_scratch __attribute__((aligned(16)));
    float jitter_points[5][4] __attribute__((aligned(16)));
    Tgt *best = 0, *second = 0;
    int blocked, passed_count;
    float bestScore = 0.0f, secondScore = 0.0f;
    float chain_length;
    float spark_angle_a, spark_angle_b;
    int n;
    Tgt *candidate;
    int list_index;
    float dist, ang, side_angle, side_dot, planar_length, score, up_amount, angle_score, distance_score;
    float first_distance;
    float *pvars_a, *pvars_b;
    Tgt *target_a, *target_b;
    float length, blend;
    float amp, height, angle, old_height, nodes_left;
    int mirror_index;
    Tgt *hit_moby;
    float *hit_pvars;
    float *up_part, up_amount_a, *lock_pvars_a;
    int hit_interval_a;
    float up_amount_b, *lock_pvars_b;
    int hit_interval_b;
    float spark_length, kf, kink_sign;
    int j1, j2;
    float *jitter;
    int spin;
    float glow_size, end_nodes_left;
    Vec *previous_node;
    float hero_up_amount, view_length;
    /* Declared here, not in its block: k's pseudo number sets the bucket of k + 1 in the
       gcse hash, which orders the spill slots at 0x394 and 0x398. */
    short fade;
    int k;

    g_tether_l20_wave_phase_a = FastAddRotations(g_tether_l20_wave_phase_a, g_tether_l20_wave_speed_a);
    g_tether_l20_wave_phase_b = fast_subtract_rotations(g_tether_l20_wave_phase_b, g_tether_l20_wave_speed_b);
    g_tether_l20_wave_phase_c = FastAddRotations(g_tether_l20_wave_phase_c, g_tether_l20_wave_speed_c);

    if (tether->lockA == 0 || (locked && tether->lockB == 0)) {
        if (tether->lockB != 0) {
            tether->lockA = tether->lockB;
            tether->u.s.h40 = tether->u.s.h42;
            tether->lockB = 0;
            tether->u.s.h42 = 0;
        } else {
            list_index = 0;
            for (candidate = g_moby_target_lists[0]; candidate != 0; candidate = g_moby_target_lists[++list_index]) {
                if (candidate != tether->lockA && candidate != tether->lockB) {
                    if (candidate != 0 && candidate->cls != 0 && candidate->cls->id == 5) {
                        if (candidate->kind != 0xFE) {
                        if (candidate->kind != 0xFD) {
                            if (moby_get_private_value_0(candidate) != 0) {
                                FastVecSub(point_a, candidate->pos, tether);
                                if (g_hero_l20_lock_flag_a != 0) {
                                    up_amount = FastVecDot(point_a, g_hero_state.ent + 0xE0);
                                    FastVecScale(point_b, g_hero_state.ent + 0xE0, up_amount);
                                    FastVecSub(scratch, point_a, point_b);
                                    dist = FastVecLength(scratch);
                                } else {
                                    dist = vec_length_xy(point_a);
                                }
                                if (!(g_tether_l20_reach < dist)) {
                                    ang = FastDiffRots(g_hero_l20_extra_state[0x158 / 4], mat_fast_helper_a(candidate->pos[0] - g_hero_l20_extra_state[0x140 / 4], candidate->pos[1] - g_hero_l20_extra_state[0x144 / 4]));
                                    if (!(g_tether_l20_angle_limit < ang)) {
                                        /* Dead on every path, but retail keeps it: the zero is reused by the
                                           `planar_length` test below ($f21, c.eq.s). */
                                        side_angle = 0.0f;
                                        if (g_hero_l20_lock_flag_a != 0) {
                                            FastVecSub(point_b, candidate->pos, &g_hero_state.x);
                                            hero_up_amount = FastVecDot(point_b, g_hero_state.ent + 0xE0);
                                            FastVecScale(scratch, g_hero_state.ent + 0xE0, hero_up_amount);
                                            FastVecSub(point_b, point_b, scratch);
                                            side_dot = FastVecDot(point_b, g_hero_state.ent + 0xC0);
                                            planar_length = FastVecLength(point_b);
                                            if (planar_length == 0.0f)
                                                continue;
                                            side_angle = 1.5707964f - math_fast_angle_helper(side_dot / planar_length);
                                        } else {
                                            side_angle = FastDiffRots(mat_fast_helper_a(candidate->pos[0] - g_hero_state.x, candidate->pos[1] - g_hero_state.y), g_hero_state.yaw);
                                        }
                                            if (!(g_tether_l20_side_limit < side_angle)) {
                                                angle_score = (g_tether_l20_angle_limit - ang) / g_tether_l20_angle_limit;
                                                distance_score = (g_tether_l20_reach - dist) / g_tether_l20_reach;
                                                score = angle_score * g_tether_l20_score_weight + distance_score;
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
            if (math_fast_float_d(&g_tether_l20_timer) != 0)
                g_tether_l20_timer = 0xA;
        }
    }
    if (second != 0 && locked) {
        first_distance = fast_vec_dist(tether, best->pos);
        if (first_distance < g_tether_l20_reach && first_distance + fast_vec_dist(best->pos, second->pos) < g_tether_l20_reach) {
            tether->u.s.h42 = 0;
            tether->lockB = second;
        }
    }
    chain_length = 0.0f;
    if (tether->lockA != 0) {
        pvars_a = moby_get_private_value_0(tether->lockA);
        target_a = tether->lockA;
        qcopy(point_a, target_a->pos);
        FastVecScale(point_b, (char *)target_a + 0xE0, pvars_a[4]);
        FastVecAdd(point_a, point_a, point_b);
        chain_length = fast_vec_dist(tether, point_a);
        reach = chain_length * 0.05f;
    }
    if (tether->lockB != 0) {
        pvars_b = moby_get_private_value_0(tether->lockB);
        target_b = tether->lockB;
        qcopy(point_b, target_b->pos);
        FastVecScale(scratch, (char *)target_b + 0xE0, pvars_b[4]);
        FastVecAdd(point_b, point_b, scratch);
        reach = (fast_vec_dist(point_a, point_b) + chain_length) * 0.05f;
    }
    if (locked)
        g_tether_l20_effect_color = 0x207F20;
    else
        g_tether_l20_effect_color = 0x7F2020;
    vec_clear_128(scratch);
    make_hit_descriptor(&probe_hit, self, 0x210000, scratch, (&g_item_l20_record_table[g_item_slot_to_record.cur])->f70);
    probe_hit.kind = 5;
    probe_hit.flag = 1;
    probe_hit.tag = self->tag;
    tether->count = 0x14;
    coll_process_hit(tether, 0x10, g_hero_state.ent, &probe_hit, 0.3f);
    FastVecSub(aim_dir, tether->b, tether);
    vec_scale_to_length(aim_dir, aim_dir, 1.0f);
    if (tether->lockA != 0 || tether->lockB != 0) {
        FastVecCross(node_offset, aim_dir, (char *)&g_hero_state + 0x2C0);
        math_apply_axis_rotation_to_quat(aim_dir, aim_dir, node_offset, 0.17453295f);
    }
    blocked = 0;
    FastVecScale(step, aim_dir, reach);
    passed_count = 0;
    /* These named pointers, and the short locals below, are live but also steer: each adds
       insns that exist at gcse and die later (asm operands keep the copy; the sign extension
       dies at combine). gcse's hash needs 677 buckets, max_cuid >= 1352, for retail's spill
       slots. See F4 in docs/contributing/matching-blockers.md. */
    {
        float *anchor = tether->a;
        qcopy(&g_tether_l20_node_positions[0][0], anchor);
    }
    {
        float *anchor = tether->a;
        qcopy(&g_tether_l20_node_positions[1][0], anchor);
    }
    {
    int i;
    for (i = 1; i < 20; i++) {
        amp = g_tether_l20_amp_start + (g_tether_l20_amp_end - g_tether_l20_amp_start) * (IntToFloat(i) * 0.05f);
        height = amp * math_fast_sin_or_cos_b(math_wrap_angle_to_pi(g_tether_l20_wave_phase_a + (float)i * g_tether_l20_wave_spacing_a));
        height += math_random_signed_float_range(g_tether_l20_jitter_min, g_tether_l20_jitter_max);
        old_height = g_tether_node_old_heights[i];
        g_tether_node_old_heights[i] = height;
        g_tether_l20_node_positions[0][i].f[2] = g_tether_l20_node_positions[0][i].f[2] - old_height;
        vec_transform_or_copy(&g_tether_l20_node_positions[0][i], &g_tether_l20_node_positions[0][i]);
        FastVecSub(node_offset, &g_tether_l20_node_positions[0][i], g_tether_coll_line_offsets[i]);
        lerp_vector(next_step, node_offset, step, 0.85f);
        {
            float segment_length = FastVecLength(next_step);
            if (segment_length == 0.0f) {
                previous_node = &g_tether_l20_node_positions[0][i - 1];
                qcopy(&g_tether_l20_node_positions[0][i], previous_node);
            } else {
                FastVecScale(next_step, next_step, reach / segment_length);
                FastVecAdd(&g_tether_l20_node_positions[0][i], g_tether_coll_line_offsets[i], next_step);
                qcopy(step, next_step);
            }
        }
        g_tether_l20_node_positions[0][i].f[2] = g_tether_l20_node_positions[0][i].f[2] + height;
        FastVecSub(node_offset, &g_tether_l20_node_positions[0][i], g_tether_coll_line_offsets[i]);
        if (tether->lockA != 0) {
            if (!locked || tether->lockB == 0) {
                FastVecSub(pull, point_a, &g_tether_l20_node_positions[0][i]);
                length = FastVecLength(pull);
                if (length != 0.0f) {
                    if (i == 0x13) {
                        blend = 0.5f;
                        reach = length;
                    } else if (i >= 0x10) {
                        blend = 0.5f;
                        nodes_left = IntToFloat(0x13 - i);
                        reach = length / nodes_left;
                    } else {
                        blend = 0.1f;
                    }
                    FastVecScale(pull, pull, reach / length);
                    lerp_vector(step, step, pull, blend);
                }
            } else {
                if (i >= 10)
                    FastVecSub(pull, point_b, &g_tether_l20_node_positions[0][i]);
                else
                    FastVecSub(pull, point_a, &g_tether_l20_node_positions[0][i]);
                length = FastVecLength(pull);
                if (length != 0.0f) {
                    if (i == 9 || i == 0x13) {
                        blend = 0.7f;
                        reach = length;
                    } else if (i >= 5 && i < 10) {
                        blend = 0.7f;
                        nodes_left = IntToFloat(9 - i);
                        reach = length / nodes_left;
                    } else if (i >= 0xF) {
                        blend = 0.7f;
                        end_nodes_left = IntToFloat(0x13 - i);
                        reach = length / end_nodes_left;
                    } else {
                        blend = 0.2f;
                    }
                    FastVecScale(pull, pull, reach / length);
                    lerp_vector(step, step, pull, blend);
                }
            }
        }
        if (i < 10) {
            angle = math_wrap_angle_to_pi(g_tether_l20_wave_phase_b + (float)i * g_tether_l20_wave_spacing_b);
            amp = g_tether_wave_amp_c * math_fast_sin_or_cos_b(math_wrap_angle_to_pi(g_tether_l20_wave_phase_c + (float)i * g_tether_l20_wave_spacing_c));
            qcopy(&g_tether_l20_node_positions[1][i], &g_tether_l20_node_positions[0][i]);
            height = amp * math_fast_sin_or_cos_b(angle) + math_random_signed_float_range(0.0f, 0.1f);
            g_tether_l20_node_heights[i] = height;
            g_tether_l20_node_positions[1][i].f[2] = g_tether_l20_node_positions[1][i].f[2] + height;
            {
                float bearing = FastAddRotations(mat_fast_helper_a(node_offset[0], node_offset[1]), 1.5707965f);
                {
                    float radial = g_tether_l20_radial_scale * math_fast_sin_or_cos_a(angle);
                    wave_offset[0] = math_fast_sin_or_cos_a(bearing) * radial;
                    wave_offset[1] = math_fast_sin_or_cos_b(bearing) * radial;
                    wave_offset[2] = 0.0f;
                    qcopy_nc(&g_tether_l20_node_offsets[i], wave_offset);
                }
            }
            FastVecAdd(&g_tether_l20_node_positions[1][i], &g_tether_l20_node_positions[1][i], wave_offset);
        } else {
            mirror_index = 0x15 - i;
            qcopy(&g_tether_l20_node_positions[1][i], &g_tether_l20_node_positions[0][i]);
            g_tether_l20_node_positions[1][i].f[2] = g_tether_l20_node_positions[1][i].f[2] + g_tether_l20_node_heights[mirror_index];
            FastVecAdd(&g_tether_l20_node_positions[1][i], &g_tether_l20_node_positions[1][i], &g_tether_l20_node_offsets[mirror_index]);
            qcopy(wave_offset, &g_tether_l20_node_offsets[i]);
        }
        if (i >= 2 && (i == 0x13 || !(i & 1))) {
            FastVecSub(scratch, &g_tether_l20_node_positions[0][i], g_camera_l20_position);
            if (g_hero_l20_lock_flag_a != 0) {
                float cpj = FastVecDot(scratch, g_hero_state.ent + 0xE0);
                {
                    char *ax = g_hero_state.ent + 0xE0;
                    FastVecScale(pull, ax, cpj);
                    FastVecSub(scratch, scratch, pull);
                }
            } else {
                *(int *)&scratch[2] = 0;
            }
            view_length = FastVecLength(scratch);
            if (view_length == 0.0f)
                scratch[2] = 1.0f;
            else
                FastVecScale(scratch, scratch, 1.0f / view_length);
            scratch[3] = 5627.925f;
            qcopy(&probe_hit, scratch);
            blocked = CollLine(g_tether_coll_line_starts[i], &g_tether_l20_node_positions[0][i], 0x10, self, 0);
            if (blocked != 0) {
                hit_moby = g_hit_l20_result.hit;
                if (hit_moby != 0) {
                    hit_pvars = moby_get_private_value_0(hit_moby);
                    if (hit_pvars == 0) {
                        QueueMobyImpact(hit_moby, &probe_hit);
                    } else if (hit_moby->cls == 0 || hit_moby->cls->id != 5) {
                        QueueMobyImpact(hit_moby, &probe_hit);
                    } else {
                        blocked = 0;
                        passed_targets[passed_count++] = hit_moby;
                        hit_moby->collision = 0;
                    }
                }
                if (blocked != 0) {
                    qcopy(&g_tether_l20_node_positions[0][i], g_hit_l20_result.pos);
                    {
                        short last = i;
                        tether->count = last;
                    }
                    qcopy(tether->b, g_hit_l20_result.pos);
                    if (g_hit_l20_result.hit == 0) {
                        tether->lockA = 0;
                        tether->u.s.h40 = 0;
                    }
                    break;
                }
            }
        }
    }
    }
    /* Restore the collision of the lockable targets that the chain passed through. */
    for (n = 0; n < passed_count; n++)
        passed_targets[n]->collision = passed_targets[n]->cls->collision;
    if (blocked == 0)
        qcopy(tether->b, &g_tether_l20_end_point);
    if (tether->lockA != 0 && (tether->u.q & 0x0000FFFF0000FFFFUL) == 0) {
        up_part = hit_scratch.q;
        FastVecSub(pull, tether->lockA->pos, g_camera_l20_position);
        if (g_hero_l20_lock_flag_a != 0) {
            up_amount_a = FastVecDot(pull, g_hero_state.ent + 0xE0);
            FastVecScale(up_part, g_hero_state.ent + 0xE0, up_amount_a);
            FastVecSub(pull, pull, up_part);
        } else {
            *(int *)&pull[2] = 0;
        }
        vec_scale_to_length(pull, pull, 1.0f);
        pull[3] = 5627.925f;
        make_hit_descriptor(&hit_scratch.a.r, self, 0x210000, pull, (&g_item_l20_record_table[g_item_slot_to_record.cur])->f70);
        hit_scratch.a.r.kind = 5;
        hit_scratch.a.r.flag = 3;
        hit_scratch.a.r.tag = self->tag;
        hit_interval_a = 5;
        QueueMobyImpact(tether->lockA, &hit_scratch.a.r);
        lock_pvars_a = moby_get_private_value_0(tether->lockA);
        if (lock_pvars_a != 0) {
            if (((short *)lock_pvars_a)[2] == 1)
                hit_interval_a = 1;
        }
        {
            short result = hit_interval_a;
            tether->u.s.h44 = result;
        }
    }
    if (tether->lockB != 0 && (tether->u.q & 0xFFFF0000FFFF0000UL) == 0) {
        FastVecSub(pull, tether->lockB->pos, g_camera_l20_position);
        if (g_hero_l20_lock_flag_a != 0) {
            up_amount_b = FastVecDot(pull, g_hero_state.ent + 0xE0);
            FastVecScale(hit_scratch.q, g_hero_state.ent + 0xE0, up_amount_b);
            FastVecSub(pull, pull, hit_scratch.q);
        } else {
            *(int *)&pull[2] = 0;
        }
        vec_scale_to_length(pull, pull, 1.0f);
        pull[3] = 5627.925f;
        make_hit_descriptor(&hit_scratch.b.r, self, 0x210000, pull, (&g_item_l20_record_table[g_item_slot_to_record.cur])->f70);
        hit_scratch.b.r.kind = 5;
        hit_scratch.b.r.flag = 3;
        hit_scratch.b.r.tag = self->tag;
        hit_interval_b = 5;
        QueueMobyImpact(tether->lockB, &hit_scratch.b.r);
        lock_pvars_b = moby_get_private_value_0(tether->lockB);
        if (lock_pvars_b != 0) {
            if (((short *)lock_pvars_b)[2] == 1)
                hit_interval_b = 1;
        }
        {
            short result = hit_interval_b;
            tether->u.s.h46 = result;
        }
    }
    for (k = 0; k < 4; k++) {
        if (k < 2) {
            {
                float *from = tether->a;
                qcopy(hit_scratch.q, from);
            }
            spark_length = 0.4f;
        } else {
            qcopy(hit_scratch.q, tether->b);
            spark_length = 0.5f;
        }
        if (FastDecTimer(&g_tether_fade_timers[k]) != 0) {
            g_tether_fade_timers[k] = g_tether_l20_timer_resets[k];
            g_tether_fade_values[k] = 0;
            spark_angle_a = math_random_signed_float_range(0.52359885f, 1.0471977f);
            spark_angle_b = math_random_float_range(-1.0471977f, 0.17453295f);
            FastVecScale(pull, aim_dir, spark_length);
            math_apply_axis_rotation_to_quat(pull, pull, g_tether_axis_vectors, spark_angle_b);
            math_apply_axis_rotation_to_quat(pull, pull, g_tether_axis_vectors + 0x10, spark_angle_a);
            qcopy(&g_tether_l20_hit_nodes[k].v[0], hit_scratch.q);
            kink_sign = 1.0f;
            FastVecAdd(&g_tether_l20_hit_nodes[k].v[1], hit_scratch.q, pull);
            for (j1 = 2; j1 < 5; j1++) {
                FastVecSub(hit_scratch.q + 4, &g_tether_l20_hit_headers[k].p[j1 - 1], g_camera_l20_position);
                kf = math_random_float_range(0.17453295f, 0.9599312f) * kink_sign;
                kink_sign = -kink_sign;
                math_apply_axis_rotation_to_quat(pull, pull, hit_scratch.q + 4, kf);
                FastVecAdd(g_tether_l20_hit_nodes[k].v + j1, &g_tether_l20_hit_headers[k].p[j1 - 1], pull);
            }
        } else {
            for (j2 = 1; j2 < 5; j2++) {
                jitter = jitter_points[j2];
                FastVecSub(jitter, g_tether_l20_hit_nodes[k].v + j2, &g_tether_l20_hit_headers[k].p[j2 - 1]);
                jitter[0] = jitter[0] + math_random_signed_float_range(0.0f, 0.1f);
                jitter[1] = jitter[1] + math_random_signed_float_range(0.0f, 0.1f);
                jitter[2] = jitter[2] + math_random_signed_float_range(0.0f, 0.1f);
            }
            qcopy(&g_tether_l20_hit_nodes[k].v[0], hit_scratch.q);
            for (j2 = 1; j2 < 5; j2++)
                FastVecAdd(g_tether_l20_hit_nodes[k].v + j2, &g_tether_l20_hit_headers[k].p[j2 - 1], jitter_points[j2]);
            {
                int x = g_tether_l20_x_positions[k];
                int y = g_tether_fade_timers[k];
                if (x < y)
                    x = y - x;
                else
                    x = x - y;
                kf = IntToFloat(x);
                kf = kf / IntToFloat(0xF);
            }
            {
                fade = FloatToInt((1.0f - kf) * 32.0f);
                g_tether_fade_values[k] = fade;
            }
        }
    }
    {
        spark_angle_a = math_random_signed_float_range(0.52359885f, 1.0471977f);
        spark_angle_b = math_random_float_range(-0.52359885f, 1.0471977f);
        FastVecScale(pull, aim_dir, g_tether_l20_vec_scale);
        math_apply_axis_rotation_to_quat(pull, pull, g_tether_axis_vectors, spark_angle_b);
        math_apply_axis_rotation_to_quat(pull, pull, g_tether_axis_vectors + 0x10, spark_angle_a);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        glow_size = math_random_float_range(0.2f, 0.6f);
        part_spawn_ground_effect(tether, 0xF, glow_size * 0.3f, glow_size, g_tether_l20_effect_color | 0x7F000000, 0, spin, pull, 1, 0.0f);
        spin = -spin;
        part_spawn_ground_effect(tether, 0xF, glow_size * 0.15f, glow_size * 0.5f, 0x307F7F7F, 0, spin, pull, 1, 0.0f);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        glow_size = math_random_float_range(0.15f, 3.0f);
        part_spawn_ground_effect(tether->b, 0xC, glow_size * 0.1f, glow_size, g_tether_l20_effect_color | 0x7F000000, 0, spin, g_effect_color_table, 1, 0.0f);
    }
}

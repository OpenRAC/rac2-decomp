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

typedef struct HeroState {
    char pad0[0x80];
    float x, y;
    char pad1[0x98 - 0x88];
    float yaw;
    char pad2[0x2290 - 0x9C];
    char *moby;
} HeroState;

typedef struct Level { char pad0[0x12]; unsigned char cur; } Level;
typedef struct Slot { char pad0[4]; unsigned char on; char pad1[0x70 - 5]; float f70; char pad2[0xE0 - 0x74]; } Slot;

extern Level g_item_slot_to_record;
extern Slot g_item_l25_slot_table[];
extern HeroState g_hero_state;
extern char g_tether_axis_vectors[];
extern int g_tether_l25_disabled_flag;
extern float g_ground_l25_effect_vec[] MACRO_ADDR;
extern int g_lock_l25_on_tether_timer;
extern short g_lock_l25_on_tether_respawn_timers[] MACRO_ADDR;
extern short g_lock_l25_on_tether_fades[] MACRO_ADDR;
extern short g_lock_l25_on_tether_timer_starts[] MACRO_ADDR;
extern short g_lock_l25_on_tether_x_offsets[] MACRO_ADDR;
extern float g_hero_l25_state[];
extern char g_hero_l25_origin[];
/* The collision query's result: what the segment hit, and where. */
typedef struct HitResult {
    Tgt *hit;                           /* 0x0 */
    int pad;
    float pos[4];                       /* 0x8 */
} HitResult;
extern HitResult g_tether_l25_hit_result;
extern Tgt *g_target_l25_list[];
extern float g_tether_l25_segment_starts[][4], g_tether_l25_link_offsets[][4];
extern Vec g_tether_l25_rope_points[2][20];
extern V4 g_tether_l25_end_point;
extern float g_tether_l25_node_heights[];
extern Vec g_tether_l25_spark_offsets[];
extern float g_tether_mirror_heights[];
typedef struct { V4 v[5]; } Node5;
typedef struct { V4 hdr; V4 p[4]; } Hdr5;
extern Hdr5 g_tether_l25_hit_headers[];
extern Node5 g_tether_l25_rope_nodes[];

extern float g_tether_l25_reach_distance __attribute__((sda));
extern float g_tether_l25_camera_angle_limit __attribute__((sda));
extern float g_tether_l25_angle_limit __attribute__((sda));
extern float g_tether_l25_wave_height_spacing __attribute__((sda));
extern float g_tether_l25_wave_amp_start __attribute__((sda));
extern float g_tether_l25_wave_amp_end __attribute__((sda));
extern float g_tether_l25_wave_height_phase __attribute__((sda));
extern float g_tether_l25_wave_height_speed __attribute__((sda));
extern float g_tether_l25_wave_side_phase __attribute__((sda));
extern float g_tether_l25_wave_side_speed __attribute__((sda));
extern float g_tether_l25_wave_side_spacing __attribute__((sda));
extern float g_tether_l25_wave_amp_scale __attribute__((sda));
extern float g_tether_l25_radial_scale __attribute__((sda));
extern float g_tether_l25_wave_amp_phase __attribute__((sda));
extern float g_tether_l25_wave_amp_speed __attribute__((sda));
extern float g_tether_l25_wave_amp_spacing __attribute__((sda));
extern float g_tether_l25_height_jitter_min __attribute__((sda));
extern float g_tether_l25_height_jitter_max __attribute__((sda));
extern float g_tether_l25_dir_scale __attribute__((sda));
extern float g_tether_l25_angle_score_weight __attribute__((sda));
extern int g_tether_l25_glow_color __attribute__((sda));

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

/* Updates the lock-on tether: picks up to two targets, swings the chain of points toward them and spawns sparks. */
void hero_l25_update_lock_on_tether(Moby *self)
{
    int locked = g_item_l25_slot_table[g_item_slot_to_record.cur].on != 0;
    float reach = g_tether_l25_reach_distance * 0.05f;
    Rope *rope = self->rope;
    float aim_point_a[4] __attribute__((aligned(16)));
    float aim_point_b[4] __attribute__((aligned(16)));
    float scratch_vec[4] __attribute__((aligned(16)));
    Hit probe_hit __attribute__((aligned(16)));
    float rope_dir[4] __attribute__((aligned(16)));
    float link_offset[4] __attribute__((aligned(16)));
    float pull[4] __attribute__((aligned(16)));
    float link_step[4] __attribute__((aligned(16)));
    float sway[4] __attribute__((aligned(16)));
    Tgt *held_targets[128];
    float temp_vec[4] __attribute__((aligned(16)));
    union {
        float q[16];
        struct { Hit r; } b;
        struct { float pad[4]; Hit r; } a;
    } hit_buf __attribute__((aligned(16)));
    float jitter[5][4] __attribute__((aligned(16)));
    Tgt *best_target = 0, *second_target = 0;
    int hit_found, held_count;
    float bestScore = 0.0f, secondScore = 0.0f;
    float lock_a_length;
    float angle0, angle1;
    int held_index;
    Tgt *target;
    int target_index;
    float dist, ang, facing_angle, facing_dot, flat_length, score, up_projection, angle_factor, dist_factor;
    float dist_to_best;
    float *pvars_a, *pvars_b;
    Tgt *target_a, *target_b;
    float length, blend;
    float amp, height, angle, old_height, links_left;
    int mirror_index;
    Tgt *hit_target;
    float *hit_pvars;
    float *temp_ptr, up_projection_a, *impact_pvars_a;
    int hit_delay_a;
    float up_projection_b, *impact_pvars_b;
    int hit_delay_b;
    float spark_size, spark_factor, spark_sign;
    int new_point, old_point;
    float *jitter_vec;
    int spin;
    float glow_size, links_left_end;
    Vec *prev_point;
    float hand_projection, dir_length;
    /* Declared here, not in its block: k's pseudo number sets the bucket of k + 1 in the
       gcse hash, which orders the spill slots at 0x394 and 0x398. */
    short fade;
    int k;

    g_tether_l25_wave_height_phase = FastAddRotations(g_tether_l25_wave_height_phase, g_tether_l25_wave_height_speed);
    g_tether_l25_wave_side_phase = fast_subtract_rotations(g_tether_l25_wave_side_phase, g_tether_l25_wave_side_speed);
    g_tether_l25_wave_amp_phase = FastAddRotations(g_tether_l25_wave_amp_phase, g_tether_l25_wave_amp_speed);

    if (rope->lockA == 0 || (locked && rope->lockB == 0)) {
        if (rope->lockB != 0) {
            rope->lockA = rope->lockB;
            rope->u.s.h40 = rope->u.s.h42;
            rope->lockB = 0;
            rope->u.s.h42 = 0;
        } else {
            target_index = 0;
            for (target = g_target_l25_list[0]; target != 0; target = g_target_l25_list[++target_index]) {
                if (target != rope->lockA && target != rope->lockB) {
                    if (target != 0 && target->cls != 0 && target->cls->id == 5) {
                        if (target->kind != 0xFE) {
                        if (target->kind != 0xFD) {
                            if (moby_get_private_value_0(target) != 0) {
                                FastVecSub(aim_point_a, target->pos, rope);
                                if (g_tether_l25_disabled_flag != 0) {
                                    up_projection = FastVecDot(aim_point_a, g_hero_state.moby + 0xE0);
                                    FastVecScale(aim_point_b, g_hero_state.moby + 0xE0, up_projection);
                                    FastVecSub(scratch_vec, aim_point_a, aim_point_b);
                                    dist = FastVecLength(scratch_vec);
                                } else {
                                    dist = vec_length_xy(aim_point_a);
                                }
                                if (!(g_tether_l25_reach_distance < dist)) {
                                    ang = FastDiffRots(g_hero_l25_state[0x158 / 4], mat_fast_helper_a(target->pos[0] - g_hero_l25_state[0x140 / 4], target->pos[1] - g_hero_l25_state[0x144 / 4]));
                                    if (!(g_tether_l25_angle_limit < ang)) {
                                        /* Dead on every path, but retail keeps it: the zero is reused by the
                                           `flatLength` test below ($f21, c.eq.s). */
                                        facing_angle = 0.0f;
                                        if (g_tether_l25_disabled_flag != 0) {
                                            FastVecSub(aim_point_b, target->pos, &g_hero_state.x);
                                            hand_projection = FastVecDot(aim_point_b, g_hero_state.moby + 0xE0);
                                            FastVecScale(scratch_vec, g_hero_state.moby + 0xE0, hand_projection);
                                            FastVecSub(aim_point_b, aim_point_b, scratch_vec);
                                            facing_dot = FastVecDot(aim_point_b, g_hero_state.moby + 0xC0);
                                            flat_length = FastVecLength(aim_point_b);
                                            if (flat_length == 0.0f)
                                                continue;
                                            facing_angle = 1.5707964f - math_fast_angle_helper(facing_dot / flat_length);
                                        } else {
                                            facing_angle = FastDiffRots(mat_fast_helper_a(target->pos[0] - g_hero_state.x, target->pos[1] - g_hero_state.y), g_hero_state.yaw);
                                        }
                                            if (!(g_tether_l25_camera_angle_limit < facing_angle)) {
                                                angle_factor = (g_tether_l25_angle_limit - ang) / g_tether_l25_angle_limit;
                                                dist_factor = (g_tether_l25_reach_distance - dist) / g_tether_l25_reach_distance;
                                                score = angle_factor * g_tether_l25_angle_score_weight + dist_factor;
                                                if (bestScore < score) {
                                                    secondScore = bestScore;
                                                    bestScore = score;
                                                    second_target = best_target;
                                                    best_target = target;
                                                } else if (secondScore < score) {
                                                    second_target = target;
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

    if (best_target != 0) {
        if (rope->lockA != 0) {
            second_target = best_target;
        } else {
            rope->lockA = best_target;
            rope->u.s.h40 = 0;
            if (math_fast_float_d(&g_lock_l25_on_tether_timer) != 0)
                g_lock_l25_on_tether_timer = 0xA;
        }
    }
    if (second_target != 0 && locked) {
        dist_to_best = fast_vec_dist(rope, best_target->pos);
        if (dist_to_best < g_tether_l25_reach_distance && dist_to_best + fast_vec_dist(best_target->pos, second_target->pos) < g_tether_l25_reach_distance) {
            rope->u.s.h42 = 0;
            rope->lockB = second_target;
        }
    }
    lock_a_length = 0.0f;
    if (rope->lockA != 0) {
        pvars_a = moby_get_private_value_0(rope->lockA);
        target_a = rope->lockA;
        qcopy(aim_point_a, target_a->pos);
        FastVecScale(aim_point_b, (char *)target_a + 0xE0, pvars_a[4]);
        FastVecAdd(aim_point_a, aim_point_a, aim_point_b);
        lock_a_length = fast_vec_dist(rope, aim_point_a);
        reach = lock_a_length * 0.05f;
    }
    if (rope->lockB != 0) {
        pvars_b = moby_get_private_value_0(rope->lockB);
        target_b = rope->lockB;
        qcopy(aim_point_b, target_b->pos);
        FastVecScale(scratch_vec, (char *)target_b + 0xE0, pvars_b[4]);
        FastVecAdd(aim_point_b, aim_point_b, scratch_vec);
        reach = (fast_vec_dist(aim_point_a, aim_point_b) + lock_a_length) * 0.05f;
    }
    if (locked)
        g_tether_l25_glow_color = 0x207F20;
    else
        g_tether_l25_glow_color = 0x7F2020;
    vec_clear_128(scratch_vec);
    make_hit_descriptor(&probe_hit, self, 0x210000, scratch_vec, (&g_item_l25_slot_table[g_item_slot_to_record.cur])->f70);
    probe_hit.kind = 5;
    probe_hit.flag = 1;
    probe_hit.tag = self->tag;
    rope->count = 0x14;
    coll_process_hit(rope, 0x10, g_hero_state.moby, &probe_hit, 0.3f);
    FastVecSub(rope_dir, rope->end, rope);
    vec_scale_to_length(rope_dir, rope_dir, 1.0f);
    if (rope->lockA != 0 || rope->lockB != 0) {
        FastVecCross(link_offset, rope_dir, (char *)&g_hero_state + 0x2C0);
        math_apply_axis_rotation_to_quat(rope_dir, rope_dir, link_offset, 0.17453295f);
    }
    hit_found = 0;
    FastVecScale(link_step, rope_dir, reach);
    held_count = 0;
    /* These named pointers, and the short locals below, are live but also steer: each adds
       insns that exist at gcse and die later (asm operands keep the copy; the sign extension
       dies at combine). gcse's hash needs 677 buckets, max_cuid >= 1352, for retail's spill
       slots. See F4 in docs/contributing/matching-blockers.md. */
    {
        float *anchor = rope->start;
        qcopy(&g_tether_l25_rope_points[0][0], anchor);
    }
    {
        float *anchor = rope->start;
        qcopy(&g_tether_l25_rope_points[1][0], anchor);
    }
    {
    int i;
    for (i = 1; i < 20; i++) {
        amp = g_tether_l25_wave_amp_start + (g_tether_l25_wave_amp_end - g_tether_l25_wave_amp_start) * (IntToFloat(i) * 0.05f);
        height = amp * math_fast_sin_or_cos_b(math_wrap_angle_to_pi(g_tether_l25_wave_height_phase + (float)i * g_tether_l25_wave_height_spacing));
        height += math_random_signed_float_range(g_tether_l25_height_jitter_min, g_tether_l25_height_jitter_max);
        old_height = g_tether_l25_node_heights[i];
        g_tether_l25_node_heights[i] = height;
        g_tether_l25_rope_points[0][i].f[2] = g_tether_l25_rope_points[0][i].f[2] - old_height;
        vec_transform_or_copy(&g_tether_l25_rope_points[0][i], &g_tether_l25_rope_points[0][i]);
        FastVecSub(link_offset, &g_tether_l25_rope_points[0][i], g_tether_l25_link_offsets[i]);
        lerp_vector(pull, link_offset, link_step, 0.85f);
        {
            float chain_length = FastVecLength(pull);
            if (chain_length == 0.0f) {
                prev_point = &g_tether_l25_rope_points[0][i - 1];
                qcopy(&g_tether_l25_rope_points[0][i], prev_point);
            } else {
                FastVecScale(pull, pull, reach / chain_length);
                FastVecAdd(&g_tether_l25_rope_points[0][i], g_tether_l25_link_offsets[i], pull);
                qcopy(link_step, pull);
            }
        }
        g_tether_l25_rope_points[0][i].f[2] = g_tether_l25_rope_points[0][i].f[2] + height;
        FastVecSub(link_offset, &g_tether_l25_rope_points[0][i], g_tether_l25_link_offsets[i]);
        if (rope->lockA != 0) {
            if (!locked || rope->lockB == 0) {
                FastVecSub(temp_vec, aim_point_a, &g_tether_l25_rope_points[0][i]);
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
                    lerp_vector(link_step, link_step, temp_vec, blend);
                }
            } else {
                if (i >= 10)
                    FastVecSub(temp_vec, aim_point_b, &g_tether_l25_rope_points[0][i]);
                else
                    FastVecSub(temp_vec, aim_point_a, &g_tether_l25_rope_points[0][i]);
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
                        links_left_end = IntToFloat(0x13 - i);
                        reach = length / links_left_end;
                    } else {
                        blend = 0.2f;
                    }
                    FastVecScale(temp_vec, temp_vec, reach / length);
                    lerp_vector(link_step, link_step, temp_vec, blend);
                }
            }
        }
        if (i < 10) {
            angle = math_wrap_angle_to_pi(g_tether_l25_wave_side_phase + (float)i * g_tether_l25_wave_side_spacing);
            amp = g_tether_l25_wave_amp_scale * math_fast_sin_or_cos_b(math_wrap_angle_to_pi(g_tether_l25_wave_amp_phase + (float)i * g_tether_l25_wave_amp_spacing));
            qcopy(&g_tether_l25_rope_points[1][i], &g_tether_l25_rope_points[0][i]);
            height = amp * math_fast_sin_or_cos_b(angle) + math_random_signed_float_range(0.0f, 0.1f);
            g_tether_mirror_heights[i] = height;
            g_tether_l25_rope_points[1][i].f[2] = g_tether_l25_rope_points[1][i].f[2] + height;
            {
                float bearing = FastAddRotations(mat_fast_helper_a(link_offset[0], link_offset[1]), 1.5707965f);
                {
                    float radial = g_tether_l25_radial_scale * math_fast_sin_or_cos_a(angle);
                    sway[0] = math_fast_sin_or_cos_a(bearing) * radial;
                    sway[1] = math_fast_sin_or_cos_b(bearing) * radial;
                    sway[2] = 0.0f;
                    qcopy_nc(&g_tether_l25_spark_offsets[i], sway);
                }
            }
            FastVecAdd(&g_tether_l25_rope_points[1][i], &g_tether_l25_rope_points[1][i], sway);
        } else {
            mirror_index = 0x15 - i;
            qcopy(&g_tether_l25_rope_points[1][i], &g_tether_l25_rope_points[0][i]);
            g_tether_l25_rope_points[1][i].f[2] = g_tether_l25_rope_points[1][i].f[2] + g_tether_mirror_heights[mirror_index];
            FastVecAdd(&g_tether_l25_rope_points[1][i], &g_tether_l25_rope_points[1][i], &g_tether_l25_spark_offsets[mirror_index]);
            qcopy(sway, &g_tether_l25_spark_offsets[i]);
        }
        if (i >= 2 && (i == 0x13 || !(i & 1))) {
            FastVecSub(scratch_vec, &g_tether_l25_rope_points[0][i], g_hero_l25_origin);
            if (g_tether_l25_disabled_flag != 0) {
                float projection_c = FastVecDot(scratch_vec, g_hero_state.moby + 0xE0);
                {
                    char *up_axis = g_hero_state.moby + 0xE0;
                    FastVecScale(temp_vec, up_axis, projection_c);
                    FastVecSub(scratch_vec, scratch_vec, temp_vec);
                }
            } else {
                *(int *)&scratch_vec[2] = 0;
            }
            dir_length = FastVecLength(scratch_vec);
            if (dir_length == 0.0f)
                scratch_vec[2] = 1.0f;
            else
                FastVecScale(scratch_vec, scratch_vec, 1.0f / dir_length);
            scratch_vec[3] = 5627.925f;
            qcopy(&probe_hit, scratch_vec);
            hit_found = CollLine(g_tether_l25_segment_starts[i], &g_tether_l25_rope_points[0][i], 0x10, self, 0);
            if (hit_found != 0) {
                hit_target = g_tether_l25_hit_result.hit;
                if (hit_target != 0) {
                    hit_pvars = moby_get_private_value_0(hit_target);
                    if (hit_pvars == 0) {
                        QueueMobyImpact(hit_target, &probe_hit);
                    } else if (hit_target->cls == 0 || hit_target->cls->id != 5) {
                        QueueMobyImpact(hit_target, &probe_hit);
                    } else {
                        hit_found = 0;
                        held_targets[held_count++] = hit_target;
                        hit_target->f98 = 0;
                    }
                }
                if (hit_found != 0) {
                    qcopy(&g_tether_l25_rope_points[0][i], g_tether_l25_hit_result.pos);
                    {
                        short last = i;
                        rope->count = last;
                    }
                    qcopy(rope->end, g_tether_l25_hit_result.pos);
                    if (g_tether_l25_hit_result.hit == 0) {
                        rope->lockA = 0;
                        rope->u.s.h40 = 0;
                    }
                    break;
                }
            }
        }
    }
    }
    for (held_index = 0; held_index < held_count; held_index++)
        held_targets[held_index]->f98 = held_targets[held_index]->cls->f10;
    if (hit_found == 0)
        qcopy(rope->end, &g_tether_l25_end_point);
    if (rope->lockA != 0 && (rope->u.q & 0x0000FFFF0000FFFFUL) == 0) {
        temp_ptr = hit_buf.q;
        FastVecSub(temp_vec, rope->lockA->pos, g_hero_l25_origin);
        if (g_tether_l25_disabled_flag != 0) {
            up_projection_a = FastVecDot(temp_vec, g_hero_state.moby + 0xE0);
            FastVecScale(temp_ptr, g_hero_state.moby + 0xE0, up_projection_a);
            FastVecSub(temp_vec, temp_vec, temp_ptr);
        } else {
            *(int *)&temp_vec[2] = 0;
        }
        vec_scale_to_length(temp_vec, temp_vec, 1.0f);
        temp_vec[3] = 5627.925f;
        make_hit_descriptor(&hit_buf.a.r, self, 0x210000, temp_vec, (&g_item_l25_slot_table[g_item_slot_to_record.cur])->f70);
        hit_buf.a.r.kind = 5;
        hit_buf.a.r.flag = 3;
        hit_buf.a.r.tag = self->tag;
        hit_delay_a = 5;
        QueueMobyImpact(rope->lockA, &hit_buf.a.r);
        impact_pvars_a = moby_get_private_value_0(rope->lockA);
        if (impact_pvars_a != 0) {
            if (((short *)impact_pvars_a)[2] == 1)
                hit_delay_a = 1;
        }
        {
            short result = hit_delay_a;
            rope->u.s.h44 = result;
        }
    }
    if (rope->lockB != 0 && (rope->u.q & 0xFFFF0000FFFF0000UL) == 0) {
        FastVecSub(temp_vec, rope->lockB->pos, g_hero_l25_origin);
        if (g_tether_l25_disabled_flag != 0) {
            up_projection_b = FastVecDot(temp_vec, g_hero_state.moby + 0xE0);
            FastVecScale(hit_buf.q, g_hero_state.moby + 0xE0, up_projection_b);
            FastVecSub(temp_vec, temp_vec, hit_buf.q);
        } else {
            *(int *)&temp_vec[2] = 0;
        }
        vec_scale_to_length(temp_vec, temp_vec, 1.0f);
        temp_vec[3] = 5627.925f;
        make_hit_descriptor(&hit_buf.b.r, self, 0x210000, temp_vec, (&g_item_l25_slot_table[g_item_slot_to_record.cur])->f70);
        hit_buf.b.r.kind = 5;
        hit_buf.b.r.flag = 3;
        hit_buf.b.r.tag = self->tag;
        hit_delay_b = 5;
        QueueMobyImpact(rope->lockB, &hit_buf.b.r);
        impact_pvars_b = moby_get_private_value_0(rope->lockB);
        if (impact_pvars_b != 0) {
            if (((short *)impact_pvars_b)[2] == 1)
                hit_delay_b = 1;
        }
        {
            short result = hit_delay_b;
            rope->u.s.h46 = result;
        }
    }
    for (k = 0; k < 4; k++) {
        if (k < 2) {
            {
                float *from = rope->start;
                qcopy(hit_buf.q, from);
            }
            spark_size = 0.4f;
        } else {
            qcopy(hit_buf.q, rope->end);
            spark_size = 0.5f;
        }
        if (FastDecTimer(&g_lock_l25_on_tether_respawn_timers[k]) != 0) {
            g_lock_l25_on_tether_respawn_timers[k] = g_lock_l25_on_tether_timer_starts[k];
            g_lock_l25_on_tether_fades[k] = 0;
            angle0 = math_random_signed_float_range(0.52359885f, 1.0471977f);
            angle1 = math_random_float_range(-1.0471977f, 0.17453295f);
            FastVecScale(temp_vec, rope_dir, spark_size);
            math_apply_axis_rotation_to_quat(temp_vec, temp_vec, g_tether_axis_vectors, angle1);
            math_apply_axis_rotation_to_quat(temp_vec, temp_vec, g_tether_axis_vectors + 0x10, angle0);
            qcopy(&g_tether_l25_rope_nodes[k].v[0], hit_buf.q);
            spark_sign = 1.0f;
            FastVecAdd(&g_tether_l25_rope_nodes[k].v[1], hit_buf.q, temp_vec);
            for (new_point = 2; new_point < 5; new_point++) {
                FastVecSub(hit_buf.q + 4, &g_tether_l25_hit_headers[k].p[new_point - 1], g_hero_l25_origin);
                spark_factor = math_random_float_range(0.17453295f, 0.9599312f) * spark_sign;
                spark_sign = -spark_sign;
                math_apply_axis_rotation_to_quat(temp_vec, temp_vec, hit_buf.q + 4, spark_factor);
                FastVecAdd(g_tether_l25_rope_nodes[k].v + new_point, &g_tether_l25_hit_headers[k].p[new_point - 1], temp_vec);
            }
        } else {
            for (old_point = 1; old_point < 5; old_point++) {
                jitter_vec = jitter[old_point];
                FastVecSub(jitter_vec, g_tether_l25_rope_nodes[k].v + old_point, &g_tether_l25_hit_headers[k].p[old_point - 1]);
                jitter_vec[0] = jitter_vec[0] + math_random_signed_float_range(0.0f, 0.1f);
                jitter_vec[1] = jitter_vec[1] + math_random_signed_float_range(0.0f, 0.1f);
                jitter_vec[2] = jitter_vec[2] + math_random_signed_float_range(0.0f, 0.1f);
            }
            qcopy(&g_tether_l25_rope_nodes[k].v[0], hit_buf.q);
            for (old_point = 1; old_point < 5; old_point++)
                FastVecAdd(g_tether_l25_rope_nodes[k].v + old_point, &g_tether_l25_hit_headers[k].p[old_point - 1], jitter[old_point]);
            {
                int x = g_lock_l25_on_tether_x_offsets[k];
                int y = g_lock_l25_on_tether_respawn_timers[k];
                if (x < y)
                    x = y - x;
                else
                    x = x - y;
                spark_factor = IntToFloat(x);
                spark_factor = spark_factor / IntToFloat(0xF);
            }
            {
                fade = FloatToInt((1.0f - spark_factor) * 32.0f);
                g_lock_l25_on_tether_fades[k] = fade;
            }
        }
    }
    {
        angle0 = math_random_signed_float_range(0.52359885f, 1.0471977f);
        angle1 = math_random_float_range(-0.52359885f, 1.0471977f);
        FastVecScale(temp_vec, rope_dir, g_tether_l25_dir_scale);
        math_apply_axis_rotation_to_quat(temp_vec, temp_vec, g_tether_axis_vectors, angle1);
        math_apply_axis_rotation_to_quat(temp_vec, temp_vec, g_tether_axis_vectors + 0x10, angle0);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        glow_size = math_random_float_range(0.2f, 0.6f);
        part_spawn_ground_effect(rope, 0xF, glow_size * 0.3f, glow_size, g_tether_l25_glow_color | 0x7F000000, 0, spin, temp_vec, 1, 0.0f);
        spin = -spin;
        part_spawn_ground_effect(rope, 0xF, glow_size * 0.15f, glow_size * 0.5f, 0x307F7F7F, 0, spin, temp_vec, 1, 0.0f);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        glow_size = math_random_float_range(0.15f, 3.0f);
        part_spawn_ground_effect(rope->end, 0xC, glow_size * 0.1f, glow_size, g_tether_l25_glow_color | 0x7F000000, 0, spin, g_ground_l25_effect_vec, 1, 0.0f);
    }
}

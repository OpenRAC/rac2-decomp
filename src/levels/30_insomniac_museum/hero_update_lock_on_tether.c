#include "include_asm.h"
#include "common.h"

typedef int V4 __attribute__((mode(TI)));
typedef union { V4 q; float f[4]; } Vec;

/* The lock-on tether: a chain of twenty points that hangs from the player's hand to up to two
   locked targets, its glow spots and sparks. Only the fields this function touches are named. */
typedef struct Target {
    char pad0[0x10];
    float pos[4];                       /* 0x10 */
    unsigned char kind;                 /* 0x20 */
    char pad1[3];
    struct TargetClass *cls;               /* 0x24 */
    char pad2[0x98 - 0x28];
    int f98;                            /* 0x98 */
} Target;

typedef struct TargetClass {
    char pad0[0x10];
    int f10;                            /* 0x10 */
    char pad1[0x46 - 0x14];
    short id;                           /* 0x46 */
} TargetClass;

typedef struct Tether {
    float start[4];                     /* 0x00 */
    float end[4];                       /* 0x10 */
    Target *lockA;                      /* 0x20 */
    char pad1[0x38 - 0x24];
    Target *lockB;                         /* 0x38 */
    short pad2;
    short point_count;                        /* 0x3E */
    union {
        struct {
            unsigned short h40, h42, h44, h46;
        } s;
        unsigned long q;                /* 0x40 */
    } u;
} Tether;

typedef struct Moby {
    char pad0[0x68];
    Tether *rope;                         /* 0x68 */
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
extern Slot g_item_l30_material_table[];
extern Cam g_hero_state;
extern char g_tether_axis_vectors[];
extern int g_tether_l30_active_flag;
extern float g_particle_spawn_template[] MACRO_ADDR;
extern int g_tether_l30_lock_timer;
extern short g_tether_l30_timer_table[] MACRO_ADDR;
extern short g_tether_l30_fade_table[] MACRO_ADDR;
extern short g_tether_l30_timer_reset_table[] MACRO_ADDR;
extern short g_tether_l30_x_table[] MACRO_ADDR;
extern float g_camera_l30_state[];
extern char g_camera_l30_position[];
/* The collision query's result: what the segment hit, and where. */
typedef struct HitResult {
    Target *hit;                           /* 0x0 */
    int pad;
    float pos[4];                       /* 0x8 */
} HitResult;
extern HitResult g_hit_l30_result;
extern Target *g_target_l30_list[];
extern float g_tether_segment_start_points[][4], g_tether_segment_prev_points[][4];
extern Vec g_tether_l30_points[2][20];
extern V4 g_tether_l30_end_point;
extern float g_tether_l30_point_heights[];
extern Vec g_tether_l30_point_offsets[];
extern float g_tether_target_heights[];
typedef struct { V4 v[5]; } Node5;
typedef struct { V4 hdr; V4 p[4]; } Hdr5;
extern Hdr5 g_tether_hit_table[];
extern Node5 g_tether_l30_node_table[];

extern float g_tether_l30_max_reach __attribute__((sda));
extern float g_tether_l30_score_limit __attribute__((sda));
extern float g_tether_l30_max_angle __attribute__((sda));
extern float g_tether_height_wave_spacing __attribute__((sda));
extern float g_tether_l30_amp_start __attribute__((sda));
extern float g_tether_l30_amp_end __attribute__((sda));
extern float g_tether_l30_height_phase __attribute__((sda));
extern float g_tether_l30_height_phase_speed __attribute__((sda));
extern float g_tether_l30_swirl_phase __attribute__((sda));
extern float g_tether_l30_swirl_phase_speed __attribute__((sda));
extern float g_tether_l30_swirl_spacing __attribute__((sda));
extern float g_tether_l30_amp_scale __attribute__((sda));
extern float g_tether_l30_radial_scale __attribute__((sda));
extern float g_tether_l30_amp_phase __attribute__((sda));
extern float g_tether_l30_amp_phase_speed __attribute__((sda));
extern float g_tether_l30_amp_phase_spacing __attribute__((sda));
extern float g_tether_l30_noise_min __attribute__((sda));
extern float g_tether_l30_noise_max __attribute__((sda));
extern float g_tether_l30_vec_scale __attribute__((sda));
extern float g_tether_l30_score_weight __attribute__((sda));
extern int g_tether_l30_effect_color __attribute__((sda));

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

/* Updates the lock-on tether each frame: picks up to two targets, rebuilds the two 20-point
   chains from the player's hand toward them, stops the chain where it collides, sends hit
   impacts to the locked targets and drives the spark arcs and glow effects. */
void hero_l30_update_lock_on_tether(Moby *moby)
{
    int two_targets = g_item_l30_material_table[g_item_slot_to_record.cur].on != 0;
    float segment_length = g_tether_l30_max_reach * 0.05f;
    Tether *tether = moby->rope;
    float aim_a[4] __attribute__((aligned(16)));
    float aim_b[4] __attribute__((aligned(16)));
    float scratch[4] __attribute__((aligned(16)));
    Hit impact __attribute__((aligned(16)));
    float hand_dir[4] __attribute__((aligned(16)));
    float point_motion[4] __attribute__((aligned(16)));
    float blended_step[4] __attribute__((aligned(16)));
    float segment_step[4] __attribute__((aligned(16)));
    float swirl_offset[4] __attribute__((aligned(16)));
    Target *ignored_targets[128];
    float temp[4] __attribute__((aligned(16)));
    union {
        float q[16];
        struct { Hit r; } b;
        struct { float pad[4]; Hit r; } a;
    } work __attribute__((aligned(16)));
    float jitter[5][4] __attribute__((aligned(16)));
    Target *best = 0, *second = 0;
    int blocked, ignored_count;
    float best_score = 0.0f, second_score = 0.0f;
    float first_reach;
    float angle0, angle1;
    int n;
    Target *target;
    int target_index;
    float side_distance, camera_angle, facing_angle, up_component, side_length, score, up_dot, angle_score, distance_score;
    float first_distance;
    float *pvars_a, *pvars_b;
    Target *target_a, *target_b;
    float length, blend;
    float wave_amplitude, wave_height, angle, old_height, points_left;
    int mirror_index;
    Target *hit_moby;
    float *hit_pvars;
    float *work_vec, up_dot_a, *target_pvars_a;
    int hit_delay_a;
    float up_dot_b, *target_pvars_b;
    int hit_delay_b;
    float arc_length, kf, side_sign;
    int j1, j2;
    float *offset;
    int spin_speed;
    float spark_size, end_points_left;
    Vec *prev_point;
    float proj2, flat_length;
    /* Declared here, not in its block: k's pseudo number sets the bucket of k + 1 in the
       gcse hash, which orders the spill slots at 0x394 and 0x398. */
    short fade;
    int k;

    g_tether_l30_height_phase = FastAddRotations(g_tether_l30_height_phase, g_tether_l30_height_phase_speed);
    g_tether_l30_swirl_phase = fast_subtract_rotations(g_tether_l30_swirl_phase, g_tether_l30_swirl_phase_speed);
    g_tether_l30_amp_phase = FastAddRotations(g_tether_l30_amp_phase, g_tether_l30_amp_phase_speed);

    if (tether->lockA == 0 || (two_targets && tether->lockB == 0)) {
        if (tether->lockB != 0) {
            tether->lockA = tether->lockB;
            tether->u.s.h40 = tether->u.s.h42;
            tether->lockB = 0;
            tether->u.s.h42 = 0;
        } else {
            target_index = 0;
            for (target = g_target_l30_list[0]; target != 0; target = g_target_l30_list[++target_index]) {
                if (target != tether->lockA && target != tether->lockB) {
                    if (target != 0 && target->cls != 0 && target->cls->id == 5) {
                        if (target->kind != 0xFE) {
                        if (target->kind != 0xFD) {
                            if (moby_get_private_value_0(target) != 0) {
                                FastVecSub(aim_a, target->pos, tether);
                                if (g_tether_l30_active_flag != 0) {
                                    up_dot = FastVecDot(aim_a, g_hero_state.ent + 0xE0);
                                    FastVecScale(aim_b, g_hero_state.ent + 0xE0, up_dot);
                                    FastVecSub(scratch, aim_a, aim_b);
                                    side_distance = FastVecLength(scratch);
                                } else {
                                    side_distance = vec_length_xy(aim_a);
                                }
                                if (!(g_tether_l30_max_reach < side_distance)) {
                                    camera_angle = FastDiffRots(g_camera_l30_state[0x158 / 4], mat_fast_helper_a(target->pos[0] - g_camera_l30_state[0x140 / 4], target->pos[1] - g_camera_l30_state[0x144 / 4]));
                                    if (!(g_tether_l30_max_angle < camera_angle)) {
                                        /* Dead on every path, but retail keeps it: the zero is reused by the
                                           `side_length` test below ($f21, c.eq.s). */
                                        facing_angle = 0.0f;
                                        if (g_tether_l30_active_flag != 0) {
                                            FastVecSub(aim_b, target->pos, &g_hero_state.x);
                                            proj2 = FastVecDot(aim_b, g_hero_state.ent + 0xE0);
                                            FastVecScale(scratch, g_hero_state.ent + 0xE0, proj2);
                                            FastVecSub(aim_b, aim_b, scratch);
                                            up_component = FastVecDot(aim_b, g_hero_state.ent + 0xC0);
                                            side_length = FastVecLength(aim_b);
                                            if (side_length == 0.0f)
                                                continue;
                                            facing_angle = 1.5707964f - math_fast_angle_helper(up_component / side_length);
                                        } else {
                                            facing_angle = FastDiffRots(mat_fast_helper_a(target->pos[0] - g_hero_state.x, target->pos[1] - g_hero_state.y), g_hero_state.f98);
                                        }
                                            if (!(g_tether_l30_score_limit < facing_angle)) {
                                                angle_score = (g_tether_l30_max_angle - camera_angle) / g_tether_l30_max_angle;
                                                distance_score = (g_tether_l30_max_reach - side_distance) / g_tether_l30_max_reach;
                                                score = angle_score * g_tether_l30_score_weight + distance_score;
                                                if (best_score < score) {
                                                    second_score = best_score;
                                                    best_score = score;
                                                    second = best;
                                                    best = target;
                                                } else if (second_score < score) {
                                                    second = target;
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

    if (best != 0) {
        if (tether->lockA != 0) {
            second = best;
        } else {
            tether->lockA = best;
            tether->u.s.h40 = 0;
            if (math_fast_float_d(&g_tether_l30_lock_timer) != 0)
                g_tether_l30_lock_timer = 0xA;
        }
    }
    if (second != 0 && two_targets) {
        first_distance = fast_vec_dist(tether, best->pos);
        if (first_distance < g_tether_l30_max_reach && first_distance + fast_vec_dist(best->pos, second->pos) < g_tether_l30_max_reach) {
            tether->u.s.h42 = 0;
            tether->lockB = second;
        }
    }
    first_reach = 0.0f;
    if (tether->lockA != 0) {
        pvars_a = moby_get_private_value_0(tether->lockA);
        target_a = tether->lockA;
        qcopy(aim_a, target_a->pos);
        FastVecScale(aim_b, (char *)target_a + 0xE0, pvars_a[4]);
        FastVecAdd(aim_a, aim_a, aim_b);
        first_reach = fast_vec_dist(tether, aim_a);
        segment_length = first_reach * 0.05f;
    }
    if (tether->lockB != 0) {
        pvars_b = moby_get_private_value_0(tether->lockB);
        target_b = tether->lockB;
        qcopy(aim_b, target_b->pos);
        FastVecScale(scratch, (char *)target_b + 0xE0, pvars_b[4]);
        FastVecAdd(aim_b, aim_b, scratch);
        segment_length = (fast_vec_dist(aim_a, aim_b) + first_reach) * 0.05f;
    }
    if (two_targets)
        g_tether_l30_effect_color = 0x207F20;
    else
        g_tether_l30_effect_color = 0x7F2020;
    vec_clear_128(scratch);
    make_hit_descriptor(&impact, moby, 0x210000, scratch, (&g_item_l30_material_table[g_item_slot_to_record.cur])->f70);
    impact.kind = 5;
    impact.flag = 1;
    impact.tag = moby->tag;
    /* The chain has 20 points until a collision cuts it short below. */
    tether->point_count = 0x14;
    coll_process_hit(tether, 0x10, g_hero_state.ent, &impact, 0.3f);
    FastVecSub(hand_dir, tether->end, tether);
    vec_scale_to_length(hand_dir, hand_dir, 1.0f);
    if (tether->lockA != 0 || tether->lockB != 0) {
        FastVecCross(point_motion, hand_dir, (char *)&g_hero_state + 0x2C0);
        math_apply_axis_rotation_to_quat(hand_dir, hand_dir, point_motion, 0.17453295f);
    }
    blocked = 0;
    FastVecScale(segment_step, hand_dir, segment_length);
    ignored_count = 0;
    /* These named pointers, and the short locals below, are live but also steer: each adds
       insns that exist at gcse and die later (asm operands keep the copy; the sign extension
       dies at combine). gcse's hash needs 677 buckets, max_cuid >= 1352, for retail's spill
       slots. See F4 in docs/contributing/matching-blockers.md. */
    {
        float *hand_pos = tether->start;
        qcopy(&g_tether_l30_points[0][0], hand_pos);
    }
    {
        float *hand_pos = tether->start;
        qcopy(&g_tether_l30_points[1][0], hand_pos);
    }
    {
    int i;
    for (i = 1; i < 20; i++) {
        wave_amplitude = g_tether_l30_amp_start + (g_tether_l30_amp_end - g_tether_l30_amp_start) * (IntToFloat(i) * 0.05f);
        wave_height = wave_amplitude * math_fast_sin_or_cos_b(math_wrap_angle_to_pi(g_tether_l30_height_phase + (float)i * g_tether_height_wave_spacing));
        wave_height += math_random_signed_float_range(g_tether_l30_noise_min, g_tether_l30_noise_max);
        old_height = g_tether_l30_point_heights[i];
        g_tether_l30_point_heights[i] = wave_height;
        g_tether_l30_points[0][i].f[2] = g_tether_l30_points[0][i].f[2] - old_height;
        vec_transform_or_copy(&g_tether_l30_points[0][i], &g_tether_l30_points[0][i]);
        FastVecSub(point_motion, &g_tether_l30_points[0][i], g_tether_segment_prev_points[i]);
        lerp_vector(blended_step, point_motion, segment_step, 0.85f);
        {
            float step_length = FastVecLength(blended_step);
            if (step_length == 0.0f) {
                prev_point = &g_tether_l30_points[0][i - 1];
                qcopy(&g_tether_l30_points[0][i], prev_point);
            } else {
                FastVecScale(blended_step, blended_step, segment_length / step_length);
                FastVecAdd(&g_tether_l30_points[0][i], g_tether_segment_prev_points[i], blended_step);
                qcopy(segment_step, blended_step);
            }
        }
        g_tether_l30_points[0][i].f[2] = g_tether_l30_points[0][i].f[2] + wave_height;
        FastVecSub(point_motion, &g_tether_l30_points[0][i], g_tether_segment_prev_points[i]);
        if (tether->lockA != 0) {
            if (!two_targets || tether->lockB == 0) {
                FastVecSub(temp, aim_a, &g_tether_l30_points[0][i]);
                length = FastVecLength(temp);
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
                    FastVecScale(temp, temp, segment_length / length);
                    lerp_vector(segment_step, segment_step, temp, blend);
                }
            } else {
                if (i >= 10)
                    FastVecSub(temp, aim_b, &g_tether_l30_points[0][i]);
                else
                    FastVecSub(temp, aim_a, &g_tether_l30_points[0][i]);
                length = FastVecLength(temp);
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
                    FastVecScale(temp, temp, segment_length / length);
                    lerp_vector(segment_step, segment_step, temp, blend);
                }
            }
        }
        if (i < 10) {
            angle = math_wrap_angle_to_pi(g_tether_l30_swirl_phase + (float)i * g_tether_l30_swirl_spacing);
            wave_amplitude = g_tether_l30_amp_scale * math_fast_sin_or_cos_b(math_wrap_angle_to_pi(g_tether_l30_amp_phase + (float)i * g_tether_l30_amp_phase_spacing));
            qcopy(&g_tether_l30_points[1][i], &g_tether_l30_points[0][i]);
            wave_height = wave_amplitude * math_fast_sin_or_cos_b(angle) + math_random_signed_float_range(0.0f, 0.1f);
            g_tether_target_heights[i] = wave_height;
            g_tether_l30_points[1][i].f[2] = g_tether_l30_points[1][i].f[2] + wave_height;
            {
                float bearing = FastAddRotations(mat_fast_helper_a(point_motion[0], point_motion[1]), 1.5707965f);
                {
                    float radial = g_tether_l30_radial_scale * math_fast_sin_or_cos_a(angle);
                    swirl_offset[0] = math_fast_sin_or_cos_a(bearing) * radial;
                    swirl_offset[1] = math_fast_sin_or_cos_b(bearing) * radial;
                    swirl_offset[2] = 0.0f;
                    qcopy_nc(&g_tether_l30_point_offsets[i], swirl_offset);
                }
            }
            FastVecAdd(&g_tether_l30_points[1][i], &g_tether_l30_points[1][i], swirl_offset);
        } else {
            mirror_index = 0x15 - i;
            qcopy(&g_tether_l30_points[1][i], &g_tether_l30_points[0][i]);
            g_tether_l30_points[1][i].f[2] = g_tether_l30_points[1][i].f[2] + g_tether_target_heights[mirror_index];
            FastVecAdd(&g_tether_l30_points[1][i], &g_tether_l30_points[1][i], &g_tether_l30_point_offsets[mirror_index]);
            qcopy(swirl_offset, &g_tether_l30_point_offsets[i]);
        }
        if (i >= 2 && (i == 0x13 || !(i & 1))) {
            FastVecSub(scratch, &g_tether_l30_points[0][i], g_camera_l30_position);
            if (g_tether_l30_active_flag != 0) {
                float up_dot_c = FastVecDot(scratch, g_hero_state.ent + 0xE0);
                {
                    char *up_axis = g_hero_state.ent + 0xE0;
                    FastVecScale(temp, up_axis, up_dot_c);
                    FastVecSub(scratch, scratch, temp);
                }
            } else {
                *(int *)&scratch[2] = 0;
            }
            flat_length = FastVecLength(scratch);
            if (flat_length == 0.0f)
                scratch[2] = 1.0f;
            else
                FastVecScale(scratch, scratch, 1.0f / flat_length);
            scratch[3] = 5627.925f;
            qcopy(&impact, scratch);
            blocked = CollLine(g_tether_segment_start_points[i], &g_tether_l30_points[0][i], 0x10, moby, 0);
            if (blocked != 0) {
                hit_moby = g_hit_l30_result.hit;
                if (hit_moby != 0) {
                    hit_pvars = moby_get_private_value_0(hit_moby);
                    if (hit_pvars == 0) {
                        QueueMobyImpact(hit_moby, &impact);
                    } else if (hit_moby->cls == 0 || hit_moby->cls->id != 5) {
                        QueueMobyImpact(hit_moby, &impact);
                    } else {
                        blocked = 0;
                        ignored_targets[ignored_count++] = hit_moby;
                        hit_moby->f98 = 0;
                    }
                }
                if (blocked != 0) {
                    qcopy(&g_tether_l30_points[0][i], g_hit_l30_result.pos);
                    {
                        short hit_index = i;
                        tether->point_count = hit_index;
                    }
                    qcopy(tether->end, g_hit_l30_result.pos);
                    if (g_hit_l30_result.hit == 0) {
                        tether->lockA = 0;
                        tether->u.s.h40 = 0;
                    }
                    break;
                }
            }
        }
    }
    }
    /* Restore the targets that were switched off so the chain could pass through them. */
    for (n = 0; n < ignored_count; n++)
        ignored_targets[n]->f98 = ignored_targets[n]->cls->f10;
    if (blocked == 0)
        qcopy(tether->end, &g_tether_l30_end_point);
    if (tether->lockA != 0 && (tether->u.q & 0x0000FFFF0000FFFFUL) == 0) {
        work_vec = work.q;
        FastVecSub(temp, tether->lockA->pos, g_camera_l30_position);
        if (g_tether_l30_active_flag != 0) {
            up_dot_a = FastVecDot(temp, g_hero_state.ent + 0xE0);
            FastVecScale(work_vec, g_hero_state.ent + 0xE0, up_dot_a);
            FastVecSub(temp, temp, work_vec);
        } else {
            *(int *)&temp[2] = 0;
        }
        vec_scale_to_length(temp, temp, 1.0f);
        temp[3] = 5627.925f;
        make_hit_descriptor(&work.a.r, moby, 0x210000, temp, (&g_item_l30_material_table[g_item_slot_to_record.cur])->f70);
        work.a.r.kind = 5;
        work.a.r.flag = 3;
        work.a.r.tag = moby->tag;
        hit_delay_a = 5;
        QueueMobyImpact(tether->lockA, &work.a.r);
        target_pvars_a = moby_get_private_value_0(tether->lockA);
        if (target_pvars_a != 0) {
            if (((short *)target_pvars_a)[2] == 1)
                hit_delay_a = 1;
        }
        {
            short result = hit_delay_a;
            tether->u.s.h44 = result;
        }
    }
    if (tether->lockB != 0 && (tether->u.q & 0xFFFF0000FFFF0000UL) == 0) {
        FastVecSub(temp, tether->lockB->pos, g_camera_l30_position);
        if (g_tether_l30_active_flag != 0) {
            up_dot_b = FastVecDot(temp, g_hero_state.ent + 0xE0);
            FastVecScale(work.q, g_hero_state.ent + 0xE0, up_dot_b);
            FastVecSub(temp, temp, work.q);
        } else {
            *(int *)&temp[2] = 0;
        }
        vec_scale_to_length(temp, temp, 1.0f);
        temp[3] = 5627.925f;
        make_hit_descriptor(&work.b.r, moby, 0x210000, temp, (&g_item_l30_material_table[g_item_slot_to_record.cur])->f70);
        work.b.r.kind = 5;
        work.b.r.flag = 3;
        work.b.r.tag = moby->tag;
        hit_delay_b = 5;
        QueueMobyImpact(tether->lockB, &work.b.r);
        target_pvars_b = moby_get_private_value_0(tether->lockB);
        if (target_pvars_b != 0) {
            if (((short *)target_pvars_b)[2] == 1)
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
                float *start_point = tether->start;
                qcopy(work.q, start_point);
            }
            arc_length = 0.4f;
        } else {
            qcopy(work.q, tether->end);
            arc_length = 0.5f;
        }
        if (FastDecTimer(&g_tether_l30_timer_table[k]) != 0) {
            g_tether_l30_timer_table[k] = g_tether_l30_timer_reset_table[k];
            g_tether_l30_fade_table[k] = 0;
            angle0 = math_random_signed_float_range(0.52359885f, 1.0471977f);
            angle1 = math_random_float_range(-1.0471977f, 0.17453295f);
            FastVecScale(temp, hand_dir, arc_length);
            math_apply_axis_rotation_to_quat(temp, temp, g_tether_axis_vectors, angle1);
            math_apply_axis_rotation_to_quat(temp, temp, g_tether_axis_vectors + 0x10, angle0);
            qcopy(&g_tether_l30_node_table[k].v[0], work.q);
            side_sign = 1.0f;
            FastVecAdd(&g_tether_l30_node_table[k].v[1], work.q, temp);
            for (j1 = 2; j1 < 5; j1++) {
                FastVecSub(work.q + 4, &g_tether_hit_table[k].p[j1 - 1], g_camera_l30_position);
                kf = math_random_float_range(0.17453295f, 0.9599312f) * side_sign;
                side_sign = -side_sign;
                math_apply_axis_rotation_to_quat(temp, temp, work.q + 4, kf);
                FastVecAdd(g_tether_l30_node_table[k].v + j1, &g_tether_hit_table[k].p[j1 - 1], temp);
            }
        } else {
            for (j2 = 1; j2 < 5; j2++) {
                offset = jitter[j2];
                FastVecSub(offset, g_tether_l30_node_table[k].v + j2, &g_tether_hit_table[k].p[j2 - 1]);
                offset[0] = offset[0] + math_random_signed_float_range(0.0f, 0.1f);
                offset[1] = offset[1] + math_random_signed_float_range(0.0f, 0.1f);
                offset[2] = offset[2] + math_random_signed_float_range(0.0f, 0.1f);
            }
            qcopy(&g_tether_l30_node_table[k].v[0], work.q);
            for (j2 = 1; j2 < 5; j2++)
                FastVecAdd(g_tether_l30_node_table[k].v + j2, &g_tether_hit_table[k].p[j2 - 1], jitter[j2]);
            {
                int x = g_tether_l30_x_table[k];
                int y = g_tether_l30_timer_table[k];
                if (x < y)
                    x = y - x;
                else
                    x = x - y;
                kf = IntToFloat(x);
                kf = kf / IntToFloat(0xF);
            }
            {
                fade = FloatToInt((1.0f - kf) * 32.0f);
                g_tether_l30_fade_table[k] = fade;
            }
        }
    }
    {
        angle0 = math_random_signed_float_range(0.52359885f, 1.0471977f);
        angle1 = math_random_float_range(-0.52359885f, 1.0471977f);
        FastVecScale(temp, hand_dir, g_tether_l30_vec_scale);
        math_apply_axis_rotation_to_quat(temp, temp, g_tether_axis_vectors, angle1);
        math_apply_axis_rotation_to_quat(temp, temp, g_tether_axis_vectors + 0x10, angle0);
        spin_speed = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin_speed = -spin_speed;
        spark_size = math_random_float_range(0.2f, 0.6f);
        part_spawn_ground_effect(tether, 0xF, spark_size * 0.3f, spark_size, g_tether_l30_effect_color | 0x7F000000, 0, spin_speed, temp, 1, 0.0f);
        spin_speed = -spin_speed;
        part_spawn_ground_effect(tether, 0xF, spark_size * 0.15f, spark_size * 0.5f, 0x307F7F7F, 0, spin_speed, temp, 1, 0.0f);
        spin_speed = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin_speed = -spin_speed;
        spark_size = math_random_float_range(0.15f, 3.0f);
        part_spawn_ground_effect(tether->end, 0xC, spark_size * 0.1f, spark_size, g_tether_l30_effect_color | 0x7F000000, 0, spin_speed, g_particle_spawn_template, 1, 0.0f);
    }
}

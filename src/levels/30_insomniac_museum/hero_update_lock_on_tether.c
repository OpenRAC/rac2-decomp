#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/camera.h"
#include "units.h"
#include "structs/tether.h"
#include "pvars/lock_on_tether.h"
#include "structs/collision.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/collision.h"

/* The lock-on tether: a chain of twenty points that hangs from the player's hand to up to two
   locked targets, its glow spots and sparks. Only the fields this function touches are named. */

extern WeaponRow g_weapon_table_l30[];
extern int g_spherical_world_l30;
extern Vec4 g_zero_vector_l30 MACRO_ADDR;
extern int g_tether_beam_cooldown_l30;
extern short g_tether_slot_timers_l30[] MACRO_ADDR;
extern short g_tether_fade_table_l30[] MACRO_ADDR;
extern short g_tether_reset_times_l30[] MACRO_ADDR;
extern short g_tether_x_offsets_l30[] MACRO_ADDR;
extern CameraSystem g_camera_l30;
extern CollisionHit g_collision_hit_l30;
extern Moby *g_target_list_l30[];
extern float g_tether_segment_start_points[][4], g_tether_chain_steps_l30[][4];
extern Vec4 g_tether_chain_positions_l30[2][20];
extern VecQuad g_tether_end_point_l30;
extern float g_tether_chain_heights_l30[];
extern Vec4 g_tether_chain_offsets_l30[];
extern float g_tether_chain_mirror_heights_l30[];
extern TetherBoltBefore g_tether_hit_table[];
extern TetherBolt g_tether_node_table_l30[];

extern float g_tether_reach_l30 __attribute__((sda));
extern float g_tether_score_limit_l30 __attribute__((sda));
extern float g_tether_max_angle_l30 __attribute__((sda));
extern float g_tether_height_wave_spacing __attribute__((sda));
extern float g_tether_amp_start_l30 __attribute__((sda));
extern float g_tether_amp_end_l30 __attribute__((sda));
extern float g_tether_height_phase_l30 __attribute__((sda));
extern float g_tether_height_phase_speed_l30 __attribute__((sda));
extern float g_tether_angle_phase_l30 __attribute__((sda));
extern float g_tether_swirl_phase_speed_l30 __attribute__((sda));
extern float g_tether_swirl_spacing_l30 __attribute__((sda));
extern float g_tether_amp_scale_l30 __attribute__((sda));
extern float g_tether_radial_scale_l30 __attribute__((sda));
extern float g_tether_wave_phase_l30 __attribute__((sda));
extern float g_tether_amp_phase_speed_l30 __attribute__((sda));
extern float g_tether_amp_phase_spacing_l30 __attribute__((sda));
extern float g_tether_noise_min_l30 __attribute__((sda));
extern float g_tether_noise_max_l30 __attribute__((sda));
extern float g_tether_vec_scale_l30 __attribute__((sda));
extern float g_tether_score_weight_l30 __attribute__((sda));
extern int g_beam_halo_color_l30 __attribute__((sda));

extern int coll_process_hit(void *, float, int, char *, void *);
extern char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, float, int);

/* Updates the lock-on tether each frame: picks up to two targets, rebuilds the two 20-point
   chains from the player's hand toward them, stops the chain where it collides, sends hit
   impacts to the locked targets and drives the spark arcs and glow effects. */
void hero_update_lock_on_tether_l30(Moby *moby)
{
    int two_targets = (&g_weapon_table_l30[g_item_slot_to_record[ITEM_TESLA_CLAW]])->level != 0;
    float segment_length = g_tether_reach_l30 * 0.05f;
    LockOnTetherVars *tether = moby->pvars;
    float aim_a[4] __attribute__((aligned(16)));
    float aim_b[4] __attribute__((aligned(16)));
    float scratch[4] __attribute__((aligned(16)));
    HitInfo impact __attribute__((aligned(16)));
    float hand_dir[4] __attribute__((aligned(16)));
    float point_motion[4] __attribute__((aligned(16)));
    float blended_step[4] __attribute__((aligned(16)));
    float segment_step[4] __attribute__((aligned(16)));
    float swirl_offset[4] __attribute__((aligned(16)));
    Moby *ignored_targets[128];
    float temp[4] __attribute__((aligned(16)));
    union {
        float q[16];
        struct { HitInfo r; } b;
        struct { float pad[4]; HitInfo r; } a;
    } work __attribute__((aligned(16)));
    float jitter[5][4] __attribute__((aligned(16)));
    Moby *best = 0, *second = 0;
    int blocked, ignored_count;
    float best_score = 0.0f, second_score = 0.0f;
    float first_reach;
    float angle0, angle1;
    int n;
    Moby *target;
    int target_index;
    float side_distance, camera_angle, facing_angle, up_component, side_length, score, up_dot, angle_score, distance_score;
    float first_distance;
    TargetInfo *pvars_a;
    TargetInfo *pvars_b;
    Moby *target_a, *target_b;
    float length, blend;
    float wave_amplitude, wave_height, angle, old_height, points_left;
    int mirror_index;
    Moby *hit_moby;
    TargetInfo *hit_pvars;
    float *work_vec, up_dot_a;
    TargetInfo *target_pvars_a;
    int hit_delay_a;
    float up_dot_b;
    TargetInfo *target_pvars_b;
    int hit_delay_b;
    float arc_length, kf, side_sign;
    int j1, j2;
    float *offset;
    int spin_speed;
    float spark_size, end_points_left;
    Vec4 *prev_point;
    float proj2, flat_length;
    /* Declared here, not in its block: k's pseudo number sets the bucket of k + 1 in the
       gcse hash, which orders the spill slots at 0x394 and 0x398. */
    short fade;
    int k;

    g_tether_height_phase_l30 = FastAddRotations(g_tether_height_phase_l30, g_tether_height_phase_speed_l30);
    g_tether_angle_phase_l30 = fast_subtract_rotations(g_tether_angle_phase_l30, g_tether_swirl_phase_speed_l30);
    g_tether_wave_phase_l30 = FastAddRotations(g_tether_wave_phase_l30, g_tether_amp_phase_speed_l30);

    if (tether->first_target == 0 || (two_targets && tether->second_target == 0)) {
        if (tether->second_target != 0) {
            tether->first_target = tether->second_target;
            tether->u.s.first_frames = tether->u.s.second_frames;
            tether->second_target = 0;
            tether->u.s.second_frames = 0;
        } else {
            target_index = 0;
            for (target = g_target_list_l30[0]; target != 0; target = g_target_list_l30[++target_index]) {
                if (target != tether->first_target && target != tether->second_target) {
                    if (target != 0 && target->pclass != 0 && target->pclass->type == 5) {
                        if (target->state != MOBY_FREE) {
                        if (target->state != MOBY_DELETED) {
                            if (moby_get_target_info(target) != 0) {
                                FastVecSub(aim_a, target->position, tether);
                                if (g_spherical_world_l30 != 0) {
                                    up_dot = FastVecDot(aim_a, g_hero.moby->rot_rows[2]);
                                    FastVecScale(aim_b, g_hero.moby->rot_rows[2], up_dot);
                                    FastVecSub(scratch, aim_a, aim_b);
                                    side_distance = FastVecLength(scratch);
                                } else {
                                    side_distance = vec_length_xy(aim_a);
                                }
                                if (!(g_tether_reach_l30 < side_distance)) {
                                    camera_angle = FastDiffRots(g_camera_l30.rot[2], fast_arc_tan(target->position[0] - g_camera_l30.pos[0], target->position[1] - g_camera_l30.pos[1]));
                                    if (!(g_tether_max_angle_l30 < camera_angle)) {
                                        /* Dead on every path, but retail keeps it: the zero is reused by the
                                           `side_length` test below ($f21, c.eq.s). */
                                        facing_angle = 0.0f;
                                        if (g_spherical_world_l30 != 0) {
                                            FastVecSub(aim_b, target->position, g_hero.motion.pos);
                                            proj2 = FastVecDot(aim_b, g_hero.moby->rot_rows[2]);
                                            FastVecScale(scratch, g_hero.moby->rot_rows[2], proj2);
                                            FastVecSub(aim_b, aim_b, scratch);
                                            up_component = FastVecDot(aim_b, g_hero.moby->rot_rows);
                                            side_length = FastVecLength(aim_b);
                                            if (side_length == 0.0f)
                                                continue;
                                            facing_angle = (PI / 2) - FastArcSin(up_component / side_length);
                                        } else {
                                            facing_angle = FastDiffRots(fast_arc_tan(target->position[0] - g_hero.motion.pos[0], target->position[1] - g_hero.motion.pos[1]), g_hero.motion.rot[2]);
                                        }
                                            if (!(g_tether_score_limit_l30 < facing_angle)) {
                                                angle_score = (g_tether_max_angle_l30 - camera_angle) / g_tether_max_angle_l30;
                                                distance_score = (g_tether_reach_l30 - side_distance) / g_tether_reach_l30;
                                                score = angle_score * g_tether_score_weight_l30 + distance_score;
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
        if (tether->first_target != 0) {
            second = best;
        } else {
            tether->first_target = best;
            tether->u.s.first_frames = 0;
            if (fast_dec_word_timer(&g_tether_beam_cooldown_l30) != 0)
                g_tether_beam_cooldown_l30 = 0xA;
        }
    }
    if (second != 0 && two_targets) {
        first_distance = fast_vec_dist(tether, best->position);
        if (first_distance < g_tether_reach_l30 && first_distance + fast_vec_dist(best->position, second->position) < g_tether_reach_l30) {
            tether->u.s.second_frames = 0;
            tether->second_target = second;
        }
    }
    first_reach = 0.0f;
    if (tether->first_target != 0) {
        pvars_a = moby_get_target_info(tether->first_target);
        target_a = tether->first_target;
        qcopy(aim_a, target_a->position);
        FastVecScale(aim_b, target_a->rot_rows[2], pvars_a->aim_height);
        FastVecAdd(aim_a, aim_a, aim_b);
        first_reach = fast_vec_dist(tether, aim_a);
        segment_length = first_reach * 0.05f;
    }
    if (tether->second_target != 0) {
        pvars_b = moby_get_target_info(tether->second_target);
        target_b = tether->second_target;
        qcopy(aim_b, target_b->position);
        FastVecScale(scratch, target_b->rot_rows[2], pvars_b->aim_height);
        FastVecAdd(aim_b, aim_b, scratch);
        segment_length = (fast_vec_dist(aim_a, aim_b) + first_reach) * 0.05f;
    }
    if (two_targets)
        g_beam_halo_color_l30 = 0x207F20;
    else
        g_beam_halo_color_l30 = 0x7F2020;
    vec_clear_128(scratch);
    make_hit_descriptor(&impact, moby, 0x210000, scratch, (&g_weapon_table_l30[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
    impact.kind = 5;
    impact.strength = 1;
    impact.source_class = (unsigned short)moby->oclass;
    /* The chain has 20 points until a collision cuts it short below. */
    tether->point_count = 0x14;
    coll_process_hit(tether, 0.3f, 0x10, g_hero.moby, &impact);
    FastVecSub(hand_dir, tether->end, tether);
    vec_scale_to_length(hand_dir, hand_dir, 1.0f);
    if (tether->first_target != 0 || tether->second_target != 0) {
        FastVecCross(point_motion, hand_dir, g_hero.gravity_dir);
        math_apply_axis_rotation_to_quat(hand_dir, hand_dir, point_motion, DEG(10));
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
        qcopy(g_tether_chain_positions_l30[0], hand_pos);
    }
    {
        float *hand_pos = tether->start;
        qcopy(g_tether_chain_positions_l30[1], hand_pos);
    }
    {
    int i;
    for (i = 1; i < 20; i++) {
        wave_amplitude = g_tether_amp_start_l30 + (g_tether_amp_end_l30 - g_tether_amp_start_l30) * (IntToFloat(i) * 0.05f);
        wave_height = wave_amplitude * FastSin(math_wrap_angle_to_pi(g_tether_height_phase_l30 + (float)i * g_tether_height_wave_spacing));
        wave_height += math_random_signed_float_range(g_tether_noise_min_l30, g_tether_noise_max_l30);
        old_height = g_tether_chain_heights_l30[i];
        g_tether_chain_heights_l30[i] = wave_height;
        g_tether_chain_positions_l30[0][i].f[2] = g_tether_chain_positions_l30[0][i].f[2] - old_height;
        vec_transform_or_copy(&g_tether_chain_positions_l30[0][i], &g_tether_chain_positions_l30[0][i]);
        FastVecSub(point_motion, &g_tether_chain_positions_l30[0][i], g_tether_chain_steps_l30[i]);
        lerp_vector(blended_step, point_motion, segment_step, 0.85f);
        {
            float step_length = FastVecLength(blended_step);
            if (step_length == 0.0f) {
                prev_point = &g_tether_chain_positions_l30[0][i - 1];
                qcopy(&g_tether_chain_positions_l30[0][i], prev_point);
            } else {
                FastVecScale(blended_step, blended_step, segment_length / step_length);
                FastVecAdd(&g_tether_chain_positions_l30[0][i], g_tether_chain_steps_l30[i], blended_step);
                qcopy(segment_step, blended_step);
            }
        }
        g_tether_chain_positions_l30[0][i].f[2] = g_tether_chain_positions_l30[0][i].f[2] + wave_height;
        FastVecSub(point_motion, &g_tether_chain_positions_l30[0][i], g_tether_chain_steps_l30[i]);
        if (tether->first_target != 0) {
            if (!two_targets || tether->second_target == 0) {
                FastVecSub(temp, aim_a, &g_tether_chain_positions_l30[0][i]);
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
                    FastVecSub(temp, aim_b, &g_tether_chain_positions_l30[0][i]);
                else
                    FastVecSub(temp, aim_a, &g_tether_chain_positions_l30[0][i]);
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
            angle = math_wrap_angle_to_pi(g_tether_angle_phase_l30 + (float)i * g_tether_swirl_spacing_l30);
            wave_amplitude = g_tether_amp_scale_l30 * FastSin(math_wrap_angle_to_pi(g_tether_wave_phase_l30 + (float)i * g_tether_amp_phase_spacing_l30));
            qcopy(&g_tether_chain_positions_l30[1][i], &g_tether_chain_positions_l30[0][i]);
            wave_height = wave_amplitude * FastSin(angle) + math_random_signed_float_range(0.0f, 0.1f);
            g_tether_chain_mirror_heights_l30[i] = wave_height;
            g_tether_chain_positions_l30[1][i].f[2] = g_tether_chain_positions_l30[1][i].f[2] + wave_height;
            {
                float bearing = FastAddRotations(fast_arc_tan(point_motion[0], point_motion[1]), DEG(90));
                {
                    float radial = g_tether_radial_scale_l30 * FastCos(angle);
                    swirl_offset[0] = FastCos(bearing) * radial;
                    swirl_offset[1] = FastSin(bearing) * radial;
                    swirl_offset[2] = 0.0f;
                    qcopy_nc(&g_tether_chain_offsets_l30[i], swirl_offset);
                }
            }
            FastVecAdd(&g_tether_chain_positions_l30[1][i], &g_tether_chain_positions_l30[1][i], swirl_offset);
        } else {
            mirror_index = 0x15 - i;
            qcopy(&g_tether_chain_positions_l30[1][i], &g_tether_chain_positions_l30[0][i]);
            g_tether_chain_positions_l30[1][i].f[2] = g_tether_chain_positions_l30[1][i].f[2] + g_tether_chain_mirror_heights_l30[mirror_index];
            FastVecAdd(&g_tether_chain_positions_l30[1][i], &g_tether_chain_positions_l30[1][i], &g_tether_chain_offsets_l30[mirror_index]);
            qcopy(swirl_offset, &g_tether_chain_offsets_l30[i]);
        }
        if (i >= 2 && (i == 0x13 || !(i & 1))) {
            FastVecSub(scratch, &g_tether_chain_positions_l30[0][i], g_camera_l30.pos);
            if (g_spherical_world_l30 != 0) {
                float up_dot_c = FastVecDot(scratch, g_hero.moby->rot_rows[2]);
                {
                    char *up_axis = g_hero.moby->rot_rows[2];
                    FastVecScale(temp, up_axis, up_dot_c);
                    FastVecSub(scratch, scratch, temp);
                }
            } else {
                scratch[2] = 0;
            }
            flat_length = FastVecLength(scratch);
            if (flat_length == 0.0f)
                scratch[2] = 1.0f;
            else
                FastVecScale(scratch, scratch, 1.0f / flat_length);
            scratch[3] = HIT_PUSH_MARK;
            qcopy(&impact, scratch);
            blocked = CollLine(g_tether_segment_start_points[i], &g_tether_chain_positions_l30[0][i], 0x10, moby, 0);
            if (blocked != 0) {
                hit_moby = (Moby *)g_collision_hit_l30.moby;
                if (hit_moby != 0) {
                    hit_pvars = moby_get_target_info(hit_moby);
                    if ((float *)hit_pvars == 0) {
                        QueueMobyImpact(hit_moby, &impact);
                    } else if (hit_moby->pclass == 0 || hit_moby->pclass->type != 5) {
                        QueueMobyImpact(hit_moby, &impact);
                    } else {
                        blocked = 0;
                        ignored_targets[ignored_count++] = hit_moby;
                        hit_moby->collision = 0;
                    }
                }
                if (blocked != 0) {
                    qcopy(&g_tether_chain_positions_l30[0][i], g_collision_hit_l30.point.f);
                    {
                        short hit_index = i;
                        tether->point_count = hit_index;
                    }
                    qcopy(tether->end, g_collision_hit_l30.point.f);
                    if ((Moby *)g_collision_hit_l30.moby == 0) {
                        tether->first_target = 0;
                        tether->u.s.first_frames = 0;
                    }
                    break;
                }
            }
        }
    }
    }
    /* Restore the targets that were switched off so the chain could pass through them. */
    for (n = 0; n < ignored_count; n++)
        ignored_targets[n]->collision = ignored_targets[n]->pclass->collision;
    if (blocked == 0)
        qcopy(tether->end, &g_tether_end_point_l30);
    if (tether->first_target != 0 && (tether->u.q & 0x0000FFFF0000FFFFUL) == 0) {
        work_vec = work.q;
        FastVecSub(temp, tether->first_target->position, g_camera_l30.pos);
        if (g_spherical_world_l30 != 0) {
            up_dot_a = FastVecDot(temp, g_hero.moby->rot_rows[2]);
            FastVecScale(work_vec, g_hero.moby->rot_rows[2], up_dot_a);
            FastVecSub(temp, temp, work_vec);
        } else {
            temp[2] = 0;
        }
        vec_scale_to_length(temp, temp, 1.0f);
        temp[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&work.a.r, moby, 0x210000, temp, (&g_weapon_table_l30[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        work.a.r.kind = 5;
        work.a.r.strength = 3;
        work.a.r.source_class = (unsigned short)moby->oclass;
        hit_delay_a = 5;
        QueueMobyImpact(tether->first_target, &work.a.r);
        target_pvars_a = moby_get_target_info(tether->first_target);
        if ((float *)target_pvars_a != 0) {
            if (target_pvars_a->max_health == 1)
                hit_delay_a = 1;
        }
        {
            short result = hit_delay_a;
            tether->u.s.unk_44 = result;
        }
    }
    if (tether->second_target != 0 && (tether->u.q & 0xFFFF0000FFFF0000UL) == 0) {
        FastVecSub(temp, tether->second_target->position, g_camera_l30.pos);
        if (g_spherical_world_l30 != 0) {
            up_dot_b = FastVecDot(temp, g_hero.moby->rot_rows[2]);
            FastVecScale(work.q, g_hero.moby->rot_rows[2], up_dot_b);
            FastVecSub(temp, temp, work.q);
        } else {
            temp[2] = 0;
        }
        vec_scale_to_length(temp, temp, 1.0f);
        temp[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&work.b.r, moby, 0x210000, temp, (&g_weapon_table_l30[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        work.b.r.kind = 5;
        work.b.r.strength = 3;
        work.b.r.source_class = (unsigned short)moby->oclass;
        hit_delay_b = 5;
        QueueMobyImpact(tether->second_target, &work.b.r);
        target_pvars_b = moby_get_target_info(tether->second_target);
        if ((float *)target_pvars_b != 0) {
            if (target_pvars_b->max_health == 1)
                hit_delay_b = 1;
        }
        {
            short result = hit_delay_b;
            tether->u.s.unk_46 = result;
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
        if (FastDecTimer(&g_tether_slot_timers_l30[k]) != 0) {
            g_tether_slot_timers_l30[k] = g_tether_reset_times_l30[k];
            g_tether_fade_table_l30[k] = 0;
            angle0 = math_random_signed_float_range(DEG(30), DEG(60));
            angle1 = math_random_float_range(-DEG(60), DEG(10));
            FastVecScale(temp, hand_dir, arc_length);
            math_apply_axis_rotation_to_quat(temp, temp, g_hero.basis[1], angle1);
            math_apply_axis_rotation_to_quat(temp, temp, g_hero.basis[2], angle0);
            qcopy(g_tether_node_table_l30[k].points, work.q);
            side_sign = 1.0f;
            FastVecAdd(&g_tether_node_table_l30[k].points[1], work.q, temp);
            for (j1 = 2; j1 < 5; j1++) {
                FastVecSub(work.q + 4, &g_tether_hit_table[k].points[j1 - 1], g_camera_l30.pos);
                kf = math_random_float_range(DEG(10), DEG(55)) * side_sign;
                side_sign = -side_sign;
                math_apply_axis_rotation_to_quat(temp, temp, work.q + 4, kf);
                FastVecAdd(g_tether_node_table_l30[k].points + j1, &g_tether_hit_table[k].points[j1 - 1], temp);
            }
        } else {
            for (j2 = 1; j2 < 5; j2++) {
                offset = jitter[j2];
                FastVecSub(offset, g_tether_node_table_l30[k].points + j2, &g_tether_hit_table[k].points[j2 - 1]);
                offset[0] = offset[0] + math_random_signed_float_range(0.0f, 0.1f);
                offset[1] = offset[1] + math_random_signed_float_range(0.0f, 0.1f);
                offset[2] = offset[2] + math_random_signed_float_range(0.0f, 0.1f);
            }
            qcopy(g_tether_node_table_l30[k].points, work.q);
            for (j2 = 1; j2 < 5; j2++)
                FastVecAdd(g_tether_node_table_l30[k].points + j2, &g_tether_hit_table[k].points[j2 - 1], jitter[j2]);
            {
                int x = g_tether_x_offsets_l30[k];
                int y = g_tether_slot_timers_l30[k];
                if (x < y)
                    x = y - x;
                else
                    x = x - y;
                kf = IntToFloat(x);
                kf = kf / IntToFloat(0xF);
            }
            {
                fade = FloatToInt((1.0f - kf) * 32.0f);
                g_tether_fade_table_l30[k] = fade;
            }
        }
    }
    {
        angle0 = math_random_signed_float_range(DEG(30), DEG(60));
        angle1 = math_random_float_range(-DEG(30), DEG(60));
        FastVecScale(temp, hand_dir, g_tether_vec_scale_l30);
        math_apply_axis_rotation_to_quat(temp, temp, g_hero.basis[1], angle1);
        math_apply_axis_rotation_to_quat(temp, temp, g_hero.basis[2], angle0);
        spin_speed = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin_speed = -spin_speed;
        spark_size = math_random_float_range(0.2f, 0.6f);
        part_spawn_ground_effect(tether, 0xF, spark_size * 0.3f, spark_size, g_beam_halo_color_l30 | 0x7F000000, 0, spin_speed, temp, 0.0f, 1);
        spin_speed = -spin_speed;
        part_spawn_ground_effect(tether, 0xF, spark_size * 0.15f, spark_size * 0.5f, 0x307F7F7F, 0, spin_speed, temp, 0.0f, 1);
        spin_speed = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin_speed = -spin_speed;
        spark_size = math_random_float_range(0.15f, 3.0f);
        part_spawn_ground_effect(tether->end, 0xC, spark_size * 0.1f, spark_size, g_beam_halo_color_l30 | 0x7F000000, 0, spin_speed, &g_zero_vector_l30, 0.0f, 1);
    }
}

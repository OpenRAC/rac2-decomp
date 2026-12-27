#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/camera.h"
#include "units.h"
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
#include "structs/tether.h"

/* The lock-on tether: a chain of twenty points that hangs from the player's hand to up to two
   locked targets, its glow spots and sparks. Only the fields this function touches are named. */

extern WeaponRow g_weapon_table_l18[];
extern int g_spherical_world_l18;
extern Vec4 g_zero_vector_l18 MACRO_ADDR;
extern int g_tether_beam_cooldown_l18;
extern short g_tether_slot_timers_l18[] MACRO_ADDR;
extern short g_tether_l18_segment_fades[] MACRO_ADDR;
extern short g_tether_reset_times_l18[] MACRO_ADDR;
extern short g_tether_x_offsets_l18[] MACRO_ADDR;
extern CameraSystem g_camera_l18;
extern CollisionHit g_collision_hit_l18;
extern Moby *g_target_list_l18[];
extern float g_tether_l18_ray_starts[][4], g_tether_chain_steps_l18[][4];
extern Vec4 g_tether_chain_positions_l18[2][20];
extern VecQuad g_tether_l18_anchor_vec;
extern float g_tether_chain_heights_l18[];
extern Vec4 g_tether_chain_offsets_l18[];
extern float g_tether_chain_mirror_heights_l18[];
extern TetherBoltBefore g_tether_lightning_points[];
extern TetherBolt g_tether_lightning_nodes[];

extern float g_tether_reach_l18 __attribute__((sda));
extern float g_tether_l18_side_angle_limit __attribute__((sda));
extern float g_tether_l18_angle_limit __attribute__((sda));
extern float g_tether_l18_wave_spacing_a __attribute__((sda));
extern float g_tether_l18_amp_start __attribute__((sda));
extern float g_tether_l18_amp_end __attribute__((sda));
extern float g_tether_height_phase_l18 __attribute__((sda));
extern float g_tether_l18_wave_speed_a __attribute__((sda));
extern float g_tether_angle_phase_l18 __attribute__((sda));
extern float g_tether_l18_wave_speed_b __attribute__((sda));
extern float g_tether_l18_wave_spacing_b __attribute__((sda));
extern float g_tether_l18_amp_scale __attribute__((sda));
extern float g_tether_l18_radial_scale __attribute__((sda));
extern float g_tether_wave_phase_l18 __attribute__((sda));
extern float g_tether_l18_wave_speed_c __attribute__((sda));
extern float g_tether_l18_wave_spacing_c __attribute__((sda));
extern float g_tether_l18_jitter_min __attribute__((sda));
extern float g_tether_l18_jitter_max __attribute__((sda));
extern float g_tether_l18_dir_scale __attribute__((sda));
extern float g_tether_l18_angle_score_weight __attribute__((sda));
extern int g_beam_halo_color_l18 __attribute__((sda));

extern int coll_process_hit(void *, float, int, char *, void *);
extern char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, float, int);

/* Updates the lock-on tether each frame: picks up to two targets in front of the player, swings a chain of points between the player and them, and spawns the glow and spark effects. */
void gadget_l18_update_lock_on_tether(Moby *self)
{
    int dual_lock = (&g_weapon_table_l18[g_item_slot_to_record[ITEM_TESLA_CLAW]])->level != 0;
    float segment_length = g_tether_reach_l18 * 0.05f;
    LockOnTetherVars *tether = self->pvars;
    float aim_point_a[4] __attribute__((aligned(16)));
    float temp_vec_a[4] __attribute__((aligned(16)));
    float temp_vec_b[4] __attribute__((aligned(16)));
    HitInfo hit1 __attribute__((aligned(16)));
    float rope_dir[4] __attribute__((aligned(16)));
    float seg_delta[4] __attribute__((aligned(16)));
    float seg_step[4] __attribute__((aligned(16)));
    float seg_carry[4] __attribute__((aligned(16)));
    float spark_offset[4] __attribute__((aligned(16)));
    Moby *held_targets[128];
    float scratch_vec[4] __attribute__((aligned(16)));
    union {
        float q[16];
        struct { HitInfo r; } b;
        struct { float pad[4]; HitInfo r; } a;
    } hit_buf __attribute__((aligned(16)));
    float jitter[5][4] __attribute__((aligned(16)));
    Moby *best_target = 0, *second_target = 0;
    int ray_hit, held_count;
    float best_score = 0.0f, second_score = 0.0f;
    float first_length;
    float second_axis_angle, first_axis_angle;
    int held_index;
    Moby *candidate;
    int candidate_index;
    float distance, heading_diff, side_angle, side_dot, planar_length, score, axis_projection, angle_score, distance_score;
    float dist_to_lock_a;
    TargetInfo *target_a_data;
    TargetInfo *target_b_data;
    Moby *target_a, *target_b;
    float distance_to_aim, blend;
    float amplitude, height, wave_angle, previous_height, points_left;
    int mirror_index;
    Moby *hit_moby;
    TargetInfo *hit_data;
    float *projected, first_projection;
    TargetInfo *first_data;
    int first_timer_value;
    float second_projection;
    TargetInfo *second_data;
    int second_timer_value;
    float bolt_step_length, bolt_factor, bend_sign;
    int j1, j2;
    float *jitter_offset;
    int spin;
    float glow_size, points_left_far;
    Vec4 *previous_point;
    float hero_axis_projection, camera_planar_length;
    /* Declared here, not in its block: k's pseudo number sets the bucket of k + 1 in the
       gcse hash, which orders the spill slots at 0x394 and 0x398. */
    short fade;
    int k;

    g_tether_height_phase_l18 = FastAddRotations(g_tether_height_phase_l18, g_tether_l18_wave_speed_a);
    g_tether_angle_phase_l18 = fast_subtract_rotations(g_tether_angle_phase_l18, g_tether_l18_wave_speed_b);
    g_tether_wave_phase_l18 = FastAddRotations(g_tether_wave_phase_l18, g_tether_l18_wave_speed_c);

    if (tether->first_target == 0 || (dual_lock && tether->second_target == 0)) {
        if (tether->second_target != 0) {
            tether->first_target = tether->second_target;
            tether->u.s.first_frames = tether->u.s.second_frames;
            tether->second_target = 0;
            tether->u.s.second_frames = 0;
        } else {
            candidate_index = 0;
            for (candidate = g_target_list_l18[0]; candidate != 0; candidate = g_target_list_l18[++candidate_index]) {
                if (candidate != tether->first_target && candidate != tether->second_target) {
                    if (candidate != 0 && candidate->pclass != 0 && candidate->pclass->type == 5) {
                        if (candidate->state != MOBY_FREE) {
                        if (candidate->state != MOBY_DELETED) {
                            if (moby_get_target_info(candidate) != 0) {
                                FastVecSub(aim_point_a, candidate->position, tether);
                                if (g_spherical_world_l18 != 0) {
                                    axis_projection = FastVecDot(aim_point_a, g_hero.moby->rot_rows[2]);
                                    FastVecScale(temp_vec_a, g_hero.moby->rot_rows[2], axis_projection);
                                    FastVecSub(temp_vec_b, aim_point_a, temp_vec_a);
                                    distance = FastVecLength(temp_vec_b);
                                } else {
                                    distance = vec_length_xy(aim_point_a);
                                }
                                if (!(g_tether_reach_l18 < distance)) {
                                    heading_diff = FastDiffRots(g_camera_l18.rot[2], fast_arc_tan(candidate->position[0] - g_camera_l18.pos[0], candidate->position[1] - g_camera_l18.pos[1]));
                                    if (!(g_tether_l18_angle_limit < heading_diff)) {
                                        /* Dead on every path, but retail keeps it: the zero is reused by the
                                           `planar_length` test below ($f21, c.eq.s). */
                                        side_angle = 0.0f;
                                        if (g_spherical_world_l18 != 0) {
                                            FastVecSub(temp_vec_a, candidate->position, g_hero.motion.pos);
                                            hero_axis_projection = FastVecDot(temp_vec_a, g_hero.moby->rot_rows[2]);
                                            FastVecScale(temp_vec_b, g_hero.moby->rot_rows[2], hero_axis_projection);
                                            FastVecSub(temp_vec_a, temp_vec_a, temp_vec_b);
                                            side_dot = FastVecDot(temp_vec_a, g_hero.moby->rot_rows);
                                            planar_length = FastVecLength(temp_vec_a);
                                            if (planar_length == 0.0f)
                                                continue;
                                            side_angle = (PI / 2) - FastArcSin(side_dot / planar_length);
                                        } else {
                                            side_angle = FastDiffRots(fast_arc_tan(candidate->position[0] - g_hero.motion.pos[0], candidate->position[1] - g_hero.motion.pos[1]), g_hero.motion.rot[2]);
                                        }
                                            if (!(g_tether_l18_side_angle_limit < side_angle)) {
                                                angle_score = (g_tether_l18_angle_limit - heading_diff) / g_tether_l18_angle_limit;
                                                distance_score = (g_tether_reach_l18 - distance) / g_tether_reach_l18;
                                                score = angle_score * g_tether_l18_angle_score_weight + distance_score;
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
        if (tether->first_target != 0) {
            second_target = best_target;
        } else {
            tether->first_target = best_target;
            tether->u.s.first_frames = 0;
            if (fast_dec_word_timer(&g_tether_beam_cooldown_l18) != 0)
                g_tether_beam_cooldown_l18 = 0xA;
        }
    }
    if (second_target != 0 && dual_lock) {
        dist_to_lock_a = fast_vec_dist(tether, best_target->position);
        if (dist_to_lock_a < g_tether_reach_l18 && dist_to_lock_a + fast_vec_dist(best_target->position, second_target->position) < g_tether_reach_l18) {
            tether->u.s.second_frames = 0;
            tether->second_target = second_target;
        }
    }
    first_length = 0.0f;
    if (tether->first_target != 0) {
        target_a_data = moby_get_target_info(tether->first_target);
        target_a = tether->first_target;
        qcopy(aim_point_a, target_a->position);
        FastVecScale(temp_vec_a, target_a->rot_rows[2], target_a_data->aim_height);
        FastVecAdd(aim_point_a, aim_point_a, temp_vec_a);
        first_length = fast_vec_dist(tether, aim_point_a);
        segment_length = first_length * 0.05f;
    }
    if (tether->second_target != 0) {
        target_b_data = moby_get_target_info(tether->second_target);
        target_b = tether->second_target;
        qcopy(temp_vec_a, target_b->position);
        FastVecScale(temp_vec_b, target_b->rot_rows[2], target_b_data->aim_height);
        FastVecAdd(temp_vec_a, temp_vec_a, temp_vec_b);
        segment_length = (fast_vec_dist(aim_point_a, temp_vec_a) + first_length) * 0.05f;
    }
    if (dual_lock)
        g_beam_halo_color_l18 = 0x207F20;
    else
        g_beam_halo_color_l18 = 0x7F2020;
    vec_clear_128(temp_vec_b);
    make_hit_descriptor(&hit1, self, 0x210000, temp_vec_b, (&g_weapon_table_l18[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
    hit1.kind = 5;
    hit1.strength = 1;
    hit1.source_class = (unsigned short)self->oclass;
    tether->point_count = 0x14;
    coll_process_hit(tether, 0.3f, 0x10, g_hero.moby, &hit1);
    FastVecSub(rope_dir, tether->end, tether);
    vec_scale_to_length(rope_dir, rope_dir, 1.0f);
    if (tether->first_target != 0 || tether->second_target != 0) {
        FastVecCross(seg_delta, rope_dir, g_hero.gravity_dir);
        math_apply_axis_rotation_to_quat(rope_dir, rope_dir, seg_delta, DEG(10));
    }
    ray_hit = 0;
    FastVecScale(seg_carry, rope_dir, segment_length);
    held_count = 0;
    /* These named pointers, and the short locals below, are live but also steer: each adds
       insns that exist at gcse and die later (asm operands keep the copy; the sign extension
       dies at combine). gcse's hash needs 677 buckets, max_cuid >= 1352, for retail's spill
       slots. See F4 in docs/contributing/matching-blockers.md. */
    {
        float *anchor = tether->start;
        qcopy(g_tether_chain_positions_l18[0], anchor);
    }
    {
        float *anchor = tether->start;
        qcopy(g_tether_chain_positions_l18[1], anchor);
    }
    {
    int i;
    /* Build both strands point by point: a waving chain that bends toward the locked target or
       targets and stops at the first solid ray hit. */
    for (i = 1; i < 20; i++) {
        amplitude = g_tether_l18_amp_start + (g_tether_l18_amp_end - g_tether_l18_amp_start) * (IntToFloat(i) * 0.05f);
        height = amplitude * FastSin(math_wrap_angle_to_pi(g_tether_height_phase_l18 + (float)i * g_tether_l18_wave_spacing_a));
        height += math_random_signed_float_range(g_tether_l18_jitter_min, g_tether_l18_jitter_max);
        previous_height = g_tether_chain_heights_l18[i];
        g_tether_chain_heights_l18[i] = height;
        g_tether_chain_positions_l18[0][i].f[2] = g_tether_chain_positions_l18[0][i].f[2] - previous_height;
        vec_transform_or_copy(&g_tether_chain_positions_l18[0][i], &g_tether_chain_positions_l18[0][i]);
        FastVecSub(seg_delta, &g_tether_chain_positions_l18[0][i], g_tether_chain_steps_l18[i]);
        lerp_vector(seg_step, seg_delta, seg_carry, 0.85f);
        {
            float step_length = FastVecLength(seg_step);
            if (step_length == 0.0f) {
                previous_point = &g_tether_chain_positions_l18[0][i - 1];
                qcopy(&g_tether_chain_positions_l18[0][i], previous_point);
            } else {
                FastVecScale(seg_step, seg_step, segment_length / step_length);
                FastVecAdd(&g_tether_chain_positions_l18[0][i], g_tether_chain_steps_l18[i], seg_step);
                qcopy(seg_carry, seg_step);
            }
        }
        g_tether_chain_positions_l18[0][i].f[2] = g_tether_chain_positions_l18[0][i].f[2] + height;
        FastVecSub(seg_delta, &g_tether_chain_positions_l18[0][i], g_tether_chain_steps_l18[i]);
        if (tether->first_target != 0) {
            if (!dual_lock || tether->second_target == 0) {
                FastVecSub(scratch_vec, aim_point_a, &g_tether_chain_positions_l18[0][i]);
                distance_to_aim = FastVecLength(scratch_vec);
                if (distance_to_aim != 0.0f) {
                    if (i == 0x13) {
                        blend = 0.5f;
                        segment_length = distance_to_aim;
                    } else if (i >= 0x10) {
                        blend = 0.5f;
                        points_left = IntToFloat(0x13 - i);
                        segment_length = distance_to_aim / points_left;
                    } else {
                        blend = 0.1f;
                    }
                    FastVecScale(scratch_vec, scratch_vec, segment_length / distance_to_aim);
                    lerp_vector(seg_carry, seg_carry, scratch_vec, blend);
                }
            } else {
                if (i >= 10)
                    FastVecSub(scratch_vec, temp_vec_a, &g_tether_chain_positions_l18[0][i]);
                else
                    FastVecSub(scratch_vec, aim_point_a, &g_tether_chain_positions_l18[0][i]);
                distance_to_aim = FastVecLength(scratch_vec);
                if (distance_to_aim != 0.0f) {
                    if (i == 9 || i == 0x13) {
                        blend = 0.7f;
                        segment_length = distance_to_aim;
                    } else if (i >= 5 && i < 10) {
                        blend = 0.7f;
                        points_left = IntToFloat(9 - i);
                        segment_length = distance_to_aim / points_left;
                    } else if (i >= 0xF) {
                        blend = 0.7f;
                        points_left_far = IntToFloat(0x13 - i);
                        segment_length = distance_to_aim / points_left_far;
                    } else {
                        blend = 0.2f;
                    }
                    FastVecScale(scratch_vec, scratch_vec, segment_length / distance_to_aim);
                    lerp_vector(seg_carry, seg_carry, scratch_vec, blend);
                }
            }
        }
        if (i < 10) {
            wave_angle = math_wrap_angle_to_pi(g_tether_angle_phase_l18 + (float)i * g_tether_l18_wave_spacing_b);
            amplitude = g_tether_l18_amp_scale * FastSin(math_wrap_angle_to_pi(g_tether_wave_phase_l18 + (float)i * g_tether_l18_wave_spacing_c));
            qcopy(&g_tether_chain_positions_l18[1][i], &g_tether_chain_positions_l18[0][i]);
            height = amplitude * FastSin(wave_angle) + math_random_signed_float_range(0.0f, 0.1f);
            g_tether_chain_mirror_heights_l18[i] = height;
            g_tether_chain_positions_l18[1][i].f[2] = g_tether_chain_positions_l18[1][i].f[2] + height;
            {
                float bearing = FastAddRotations(fast_arc_tan(seg_delta[0], seg_delta[1]), DEG(90));
                {
                    float radial = g_tether_l18_radial_scale * FastCos(wave_angle);
                    spark_offset[0] = FastCos(bearing) * radial;
                    spark_offset[1] = FastSin(bearing) * radial;
                    spark_offset[2] = 0.0f;
                    qcopy_nc(&g_tether_chain_offsets_l18[i], spark_offset);
                }
            }
            FastVecAdd(&g_tether_chain_positions_l18[1][i], &g_tether_chain_positions_l18[1][i], spark_offset);
        } else {
            mirror_index = 0x15 - i;
            qcopy(&g_tether_chain_positions_l18[1][i], &g_tether_chain_positions_l18[0][i]);
            g_tether_chain_positions_l18[1][i].f[2] = g_tether_chain_positions_l18[1][i].f[2] + g_tether_chain_mirror_heights_l18[mirror_index];
            FastVecAdd(&g_tether_chain_positions_l18[1][i], &g_tether_chain_positions_l18[1][i], &g_tether_chain_offsets_l18[mirror_index]);
            qcopy(spark_offset, &g_tether_chain_offsets_l18[i]);
        }
        if (i >= 2 && (i == 0x13 || !(i & 1))) {
            FastVecSub(temp_vec_b, &g_tether_chain_positions_l18[0][i], g_camera_l18.pos);
            if (g_spherical_world_l18 != 0) {
                float camera_axis_projection = FastVecDot(temp_vec_b, g_hero.moby->rot_rows[2]);
                {
                    char *up_axis = g_hero.moby->rot_rows[2];
                    FastVecScale(scratch_vec, up_axis, camera_axis_projection);
                    FastVecSub(temp_vec_b, temp_vec_b, scratch_vec);
                }
            } else {
                temp_vec_b[2] = 0;
            }
            camera_planar_length = FastVecLength(temp_vec_b);
            if (camera_planar_length == 0.0f)
                temp_vec_b[2] = 1.0f;
            else
                FastVecScale(temp_vec_b, temp_vec_b, 1.0f / camera_planar_length);
            temp_vec_b[3] = HIT_PUSH_MARK;
            qcopy(&hit1, temp_vec_b);
            ray_hit = CollLine(g_tether_l18_ray_starts[i], &g_tether_chain_positions_l18[0][i], 0x10, self, 0);
            if (ray_hit != 0) {
                hit_moby = (Moby *)g_collision_hit_l18.moby;
                if (hit_moby != 0) {
                    hit_data = moby_get_target_info(hit_moby);
                    if ((float *)hit_data == 0) {
                        QueueMobyImpact(hit_moby, &hit1);
                    } else if (hit_moby->pclass == 0 || hit_moby->pclass->type != 5) {
                        QueueMobyImpact(hit_moby, &hit1);
                    } else {
                        ray_hit = 0;
                        held_targets[held_count++] = hit_moby;
                        hit_moby->collision = 0;
                    }
                }
                if (ray_hit != 0) {
                    qcopy(&g_tether_chain_positions_l18[0][i], g_collision_hit_l18.point.f);
                    {
                        short last = i;
                        tether->point_count = last;
                    }
                    qcopy(tether->end, g_collision_hit_l18.point.f);
                    if ((Moby *)g_collision_hit_l18.moby == 0) {
                        tether->first_target = 0;
                        tether->u.s.first_frames = 0;
                    }
                    break;
                }
            }
        }
    }
    }
    for (held_index = 0; held_index < held_count; held_index++)
        held_targets[held_index]->collision = held_targets[held_index]->pclass->collision;
    if (ray_hit == 0)
        qcopy(tether->end, &g_tether_l18_anchor_vec);
    if (tether->first_target != 0 && (tether->u.q & 0x0000FFFF0000FFFFUL) == 0) {
        projected = hit_buf.q;
        FastVecSub(scratch_vec, tether->first_target->position, g_camera_l18.pos);
        if (g_spherical_world_l18 != 0) {
            first_projection = FastVecDot(scratch_vec, g_hero.moby->rot_rows[2]);
            FastVecScale(projected, g_hero.moby->rot_rows[2], first_projection);
            FastVecSub(scratch_vec, scratch_vec, projected);
        } else {
            scratch_vec[2] = 0;
        }
        vec_scale_to_length(scratch_vec, scratch_vec, 1.0f);
        scratch_vec[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&hit_buf.a.r, self, 0x210000, scratch_vec, (&g_weapon_table_l18[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        hit_buf.a.r.kind = 5;
        hit_buf.a.r.strength = 3;
        hit_buf.a.r.source_class = (unsigned short)self->oclass;
        first_timer_value = 5;
        QueueMobyImpact(tether->first_target, &hit_buf.a.r);
        first_data = moby_get_target_info(tether->first_target);
        if ((float *)first_data != 0) {
            if (first_data->max_health == 1)
                first_timer_value = 1;
        }
        {
            short result = first_timer_value;
            tether->u.s.unk_44 = result;
        }
    }
    if (tether->second_target != 0 && (tether->u.q & 0xFFFF0000FFFF0000UL) == 0) {
        FastVecSub(scratch_vec, tether->second_target->position, g_camera_l18.pos);
        if (g_spherical_world_l18 != 0) {
            second_projection = FastVecDot(scratch_vec, g_hero.moby->rot_rows[2]);
            FastVecScale(hit_buf.q, g_hero.moby->rot_rows[2], second_projection);
            FastVecSub(scratch_vec, scratch_vec, hit_buf.q);
        } else {
            scratch_vec[2] = 0;
        }
        vec_scale_to_length(scratch_vec, scratch_vec, 1.0f);
        scratch_vec[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&hit_buf.b.r, self, 0x210000, scratch_vec, (&g_weapon_table_l18[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        hit_buf.b.r.kind = 5;
        hit_buf.b.r.strength = 3;
        hit_buf.b.r.source_class = (unsigned short)self->oclass;
        second_timer_value = 5;
        QueueMobyImpact(tether->second_target, &hit_buf.b.r);
        second_data = moby_get_target_info(tether->second_target);
        if ((float *)second_data != 0) {
            if (second_data->max_health == 1)
                second_timer_value = 1;
        }
        {
            short result = second_timer_value;
            tether->u.s.unk_46 = result;
        }
    }
    /* Four short lightning bolts, two at the start of the tether and two at its end: each is
       rebuilt when its timer runs out and jittered in between. */
    for (k = 0; k < 4; k++) {
        if (k < 2) {
            {
                float *from = tether->start;
                qcopy(hit_buf.q, from);
            }
            bolt_step_length = 0.4f;
        } else {
            qcopy(hit_buf.q, tether->end);
            bolt_step_length = 0.5f;
        }
        if (FastDecTimer(&g_tether_slot_timers_l18[k]) != 0) {
            g_tether_slot_timers_l18[k] = g_tether_reset_times_l18[k];
            g_tether_l18_segment_fades[k] = 0;
            second_axis_angle = math_random_signed_float_range(DEG(30), DEG(60));
            first_axis_angle = math_random_float_range(-DEG(60), DEG(10));
            FastVecScale(scratch_vec, rope_dir, bolt_step_length);
            math_apply_axis_rotation_to_quat(scratch_vec, scratch_vec, g_hero.basis[1], first_axis_angle);
            math_apply_axis_rotation_to_quat(scratch_vec, scratch_vec, g_hero.basis[2], second_axis_angle);
            qcopy(g_tether_lightning_nodes[k].points, hit_buf.q);
            bend_sign = 1.0f;
            FastVecAdd(&g_tether_lightning_nodes[k].points[1], hit_buf.q, scratch_vec);
            for (j1 = 2; j1 < 5; j1++) {
                FastVecSub(hit_buf.q + 4, &g_tether_lightning_points[k].points[j1 - 1], g_camera_l18.pos);
                bolt_factor = math_random_float_range(DEG(10), DEG(55)) * bend_sign;
                bend_sign = -bend_sign;
                math_apply_axis_rotation_to_quat(scratch_vec, scratch_vec, hit_buf.q + 4, bolt_factor);
                FastVecAdd(g_tether_lightning_nodes[k].points + j1, &g_tether_lightning_points[k].points[j1 - 1], scratch_vec);
            }
        } else {
            for (j2 = 1; j2 < 5; j2++) {
                jitter_offset = jitter[j2];
                FastVecSub(jitter_offset, g_tether_lightning_nodes[k].points + j2, &g_tether_lightning_points[k].points[j2 - 1]);
                jitter_offset[0] = jitter_offset[0] + math_random_signed_float_range(0.0f, 0.1f);
                jitter_offset[1] = jitter_offset[1] + math_random_signed_float_range(0.0f, 0.1f);
                jitter_offset[2] = jitter_offset[2] + math_random_signed_float_range(0.0f, 0.1f);
            }
            qcopy(g_tether_lightning_nodes[k].points, hit_buf.q);
            for (j2 = 1; j2 < 5; j2++)
                FastVecAdd(g_tether_lightning_nodes[k].points + j2, &g_tether_lightning_points[k].points[j2 - 1], jitter[j2]);
            {
                int frames_from_peak = g_tether_x_offsets_l18[k];
                int frames_left = g_tether_slot_timers_l18[k];
                if (frames_from_peak < frames_left)
                    frames_from_peak = frames_left - frames_from_peak;
                else
                    frames_from_peak = frames_from_peak - frames_left;
                bolt_factor = IntToFloat(frames_from_peak);
                bolt_factor = bolt_factor / IntToFloat(0xF);
            }
            {
                fade = FloatToInt((1.0f - bolt_factor) * 32.0f);
                g_tether_l18_segment_fades[k] = fade;
            }
        }
    }
    {
        second_axis_angle = math_random_signed_float_range(DEG(30), DEG(60));
        first_axis_angle = math_random_float_range(-DEG(30), DEG(60));
        FastVecScale(scratch_vec, rope_dir, g_tether_l18_dir_scale);
        math_apply_axis_rotation_to_quat(scratch_vec, scratch_vec, g_hero.basis[1], first_axis_angle);
        math_apply_axis_rotation_to_quat(scratch_vec, scratch_vec, g_hero.basis[2], second_axis_angle);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        glow_size = math_random_float_range(0.2f, 0.6f);
        part_spawn_ground_effect(tether, 0xF, glow_size * 0.3f, glow_size, g_beam_halo_color_l18 | 0x7F000000, 0, spin, scratch_vec, 0.0f, 1);
        spin = -spin;
        part_spawn_ground_effect(tether, 0xF, glow_size * 0.15f, glow_size * 0.5f, 0x307F7F7F, 0, spin, scratch_vec, 0.0f, 1);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        glow_size = math_random_float_range(0.15f, 3.0f);
        part_spawn_ground_effect(tether->end, 0xC, glow_size * 0.1f, glow_size, g_beam_halo_color_l18 | 0x7F000000, 0, spin, &g_zero_vector_l18, 0.0f, 1);
    }
}

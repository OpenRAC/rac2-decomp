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

extern WeaponRow g_weapon_table_l20[];
extern int g_spherical_world_l20;
extern Vec4 g_zero_vector_l20 MACRO_ADDR;
extern int g_tether_beam_cooldown_l20;
extern short g_tether_slot_timers_l20[] MACRO_ADDR;
extern short g_tether_fade_values[] MACRO_ADDR;
extern short g_tether_reset_times_l20[] MACRO_ADDR;
extern short g_tether_x_offsets_l20[] MACRO_ADDR;
extern CameraSystem g_camera_l20;
extern CollisionHit g_collision_hit_l20;
extern Moby *g_target_list_l20[];
extern float g_tether_coll_line_starts[][4], g_tether_chain_steps_l20[][4];
extern Vec4 g_tether_chain_positions_l20[2][20];
extern VecQuad g_tether_end_point_l20;
extern float g_tether_chain_heights_l20[];
extern Vec4 g_tether_chain_offsets_l20[];
extern float g_tether_chain_mirror_heights_l20[];
extern TetherBoltBefore g_tether_hit_headers_l20[];
extern TetherBolt g_tether_hit_nodes_l20[];

extern float g_tether_reach_l20 __attribute__((sda));
extern float g_tether_side_limit_l20 __attribute__((sda));
extern float g_tether_angle_limit_l20 __attribute__((sda));
extern float g_tether_wave_spacing_a_l20 __attribute__((sda));
extern float g_tether_amp_start_l20 __attribute__((sda));
extern float g_tether_amp_end_l20 __attribute__((sda));
extern float g_tether_height_phase_l20 __attribute__((sda));
extern float g_tether_wave_speed_a_l20 __attribute__((sda));
extern float g_tether_angle_phase_l20 __attribute__((sda));
extern float g_tether_wave_speed_b_l20 __attribute__((sda));
extern float g_tether_wave_spacing_b_l20 __attribute__((sda));
extern float g_tether_wave_amp_c __attribute__((sda));
extern float g_tether_radial_scale_l20 __attribute__((sda));
extern float g_tether_wave_phase_l20 __attribute__((sda));
extern float g_tether_wave_speed_c_l20 __attribute__((sda));
extern float g_tether_wave_spacing_c_l20 __attribute__((sda));
extern float g_tether_jitter_min_l20 __attribute__((sda));
extern float g_tether_jitter_max_l20 __attribute__((sda));
extern float g_tether_vec_scale_l20 __attribute__((sda));
extern float g_tether_score_weight_l20 __attribute__((sda));
extern int g_beam_halo_color_l20 __attribute__((sda));

extern int coll_process_hit(void *, float, int, char *, void *);
extern char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, float, int);

/* Updates the lock-on tether. It picks the best one or two targets in front of the player and animates the chain of points between the player and them. */
void lock_on_tether_update_l20(Moby *self)
{
    int locked = (&g_weapon_table_l20[g_item_slot_to_record[ITEM_TESLA_CLAW]])->level != 0;
    float reach = g_tether_reach_l20 * 0.05f;
    LockOnTetherVars *tether = self->pvars;
    float point_a[4] __attribute__((aligned(16)));
    float point_b[4] __attribute__((aligned(16)));
    float scratch[4] __attribute__((aligned(16)));
    HitInfo probe_hit __attribute__((aligned(16)));
    float aim_dir[4] __attribute__((aligned(16)));
    float node_offset[4] __attribute__((aligned(16)));
    float next_step[4] __attribute__((aligned(16)));
    float step[4] __attribute__((aligned(16)));
    float wave_offset[4] __attribute__((aligned(16)));
    Moby *passed_targets[128];
    float pull[4] __attribute__((aligned(16)));
    union {
        float q[16];
        struct { HitInfo r; } b;
        struct { float pad[4]; HitInfo r; } a;
    } hit_scratch __attribute__((aligned(16)));
    float jitter_points[5][4] __attribute__((aligned(16)));
    Moby *best = 0, *second = 0;
    int blocked, passed_count;
    float bestScore = 0.0f, secondScore = 0.0f;
    float chain_length;
    float spark_angle_a, spark_angle_b;
    int n;
    Moby *candidate;
    int list_index;
    float dist, ang, side_angle, side_dot, planar_length, score, up_amount, angle_score, distance_score;
    float first_distance;
    TargetInfo *pvars_a;
    TargetInfo *pvars_b;
    Moby *target_a, *target_b;
    float length, blend;
    float amp, height, angle, old_height, nodes_left;
    int mirror_index;
    Moby *hit_moby;
    TargetInfo *hit_pvars;
    float *up_part, up_amount_a;
    TargetInfo *lock_pvars_a;
    int hit_interval_a;
    float up_amount_b;
    TargetInfo *lock_pvars_b;
    int hit_interval_b;
    float spark_length, kf, kink_sign;
    int j1, j2;
    float *jitter;
    int spin;
    float glow_size, end_nodes_left;
    Vec4 *previous_node;
    float hero_up_amount, view_length;
    /* Declared here, not in its block: k's pseudo number sets the bucket of k + 1 in the
       gcse hash, which orders the spill slots at 0x394 and 0x398. */
    short fade;
    int k;

    g_tether_height_phase_l20 = FastAddRotations(g_tether_height_phase_l20, g_tether_wave_speed_a_l20);
    g_tether_angle_phase_l20 = fast_subtract_rotations(g_tether_angle_phase_l20, g_tether_wave_speed_b_l20);
    g_tether_wave_phase_l20 = FastAddRotations(g_tether_wave_phase_l20, g_tether_wave_speed_c_l20);

    if (tether->first_target == 0 || (locked && tether->second_target == 0)) {
        if (tether->second_target != 0) {
            tether->first_target = tether->second_target;
            tether->u.s.first_frames = tether->u.s.second_frames;
            tether->second_target = 0;
            tether->u.s.second_frames = 0;
        } else {
            list_index = 0;
            for (candidate = g_target_list_l20[0]; candidate != 0; candidate = g_target_list_l20[++list_index]) {
                if (candidate != tether->first_target && candidate != tether->second_target) {
                    if (candidate != 0 && candidate->pclass != 0 && candidate->pclass->type == 5) {
                        if (candidate->state != MOBY_FREE) {
                        if (candidate->state != MOBY_DELETED) {
                            if (moby_get_target_info(candidate) != 0) {
                                FastVecSub(point_a, candidate->position, tether);
                                if (g_spherical_world_l20 != 0) {
                                    up_amount = FastVecDot(point_a, g_hero.moby->rot_rows[2]);
                                    FastVecScale(point_b, g_hero.moby->rot_rows[2], up_amount);
                                    FastVecSub(scratch, point_a, point_b);
                                    dist = FastVecLength(scratch);
                                } else {
                                    dist = vec_length_xy(point_a);
                                }
                                if (!(g_tether_reach_l20 < dist)) {
                                    ang = FastDiffRots(g_camera_l20.rot[2], fast_arc_tan(candidate->position[0] - g_camera_l20.pos[0], candidate->position[1] - g_camera_l20.pos[1]));
                                    if (!(g_tether_angle_limit_l20 < ang)) {
                                        /* Dead on every path, but retail keeps it: the zero is reused by the
                                           `planar_length` test below ($f21, c.eq.s). */
                                        side_angle = 0.0f;
                                        if (g_spherical_world_l20 != 0) {
                                            FastVecSub(point_b, candidate->position, g_hero.motion.pos);
                                            hero_up_amount = FastVecDot(point_b, g_hero.moby->rot_rows[2]);
                                            FastVecScale(scratch, g_hero.moby->rot_rows[2], hero_up_amount);
                                            FastVecSub(point_b, point_b, scratch);
                                            side_dot = FastVecDot(point_b, g_hero.moby->rot_rows);
                                            planar_length = FastVecLength(point_b);
                                            if (planar_length == 0.0f)
                                                continue;
                                            side_angle = (PI / 2) - FastArcSin(side_dot / planar_length);
                                        } else {
                                            side_angle = FastDiffRots(fast_arc_tan(candidate->position[0] - g_hero.motion.pos[0], candidate->position[1] - g_hero.motion.pos[1]), g_hero.motion.rot[2]);
                                        }
                                            if (!(g_tether_side_limit_l20 < side_angle)) {
                                                angle_score = (g_tether_angle_limit_l20 - ang) / g_tether_angle_limit_l20;
                                                distance_score = (g_tether_reach_l20 - dist) / g_tether_reach_l20;
                                                score = angle_score * g_tether_score_weight_l20 + distance_score;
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
        if (tether->first_target != 0) {
            second = best;
        } else {
            tether->first_target = best;
            tether->u.s.first_frames = 0;
            if (fast_dec_word_timer(&g_tether_beam_cooldown_l20) != 0)
                g_tether_beam_cooldown_l20 = 0xA;
        }
    }
    if (second != 0 && locked) {
        first_distance = fast_vec_dist(tether, best->position);
        if (first_distance < g_tether_reach_l20 && first_distance + fast_vec_dist(best->position, second->position) < g_tether_reach_l20) {
            tether->u.s.second_frames = 0;
            tether->second_target = second;
        }
    }
    chain_length = 0.0f;
    if (tether->first_target != 0) {
        pvars_a = moby_get_target_info(tether->first_target);
        target_a = tether->first_target;
        qcopy(point_a, target_a->position);
        FastVecScale(point_b, target_a->rot_rows[2], pvars_a->aim_height);
        FastVecAdd(point_a, point_a, point_b);
        chain_length = fast_vec_dist(tether, point_a);
        reach = chain_length * 0.05f;
    }
    if (tether->second_target != 0) {
        pvars_b = moby_get_target_info(tether->second_target);
        target_b = tether->second_target;
        qcopy(point_b, target_b->position);
        FastVecScale(scratch, target_b->rot_rows[2], pvars_b->aim_height);
        FastVecAdd(point_b, point_b, scratch);
        reach = (fast_vec_dist(point_a, point_b) + chain_length) * 0.05f;
    }
    if (locked)
        g_beam_halo_color_l20 = 0x207F20;
    else
        g_beam_halo_color_l20 = 0x7F2020;
    vec_clear_128(scratch);
    make_hit_descriptor(&probe_hit, self, 0x210000, scratch, (&g_weapon_table_l20[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
    probe_hit.kind = 5;
    probe_hit.strength = 1;
    probe_hit.source_class = (unsigned short)self->oclass;
    tether->point_count = 0x14;
    coll_process_hit(tether, 0.3f, 0x10, g_hero.moby, &probe_hit);
    FastVecSub(aim_dir, tether->end, tether);
    vec_scale_to_length(aim_dir, aim_dir, 1.0f);
    if (tether->first_target != 0 || tether->second_target != 0) {
        FastVecCross(node_offset, aim_dir, g_hero.gravity_dir);
        math_apply_axis_rotation_to_quat(aim_dir, aim_dir, node_offset, DEG(10));
    }
    blocked = 0;
    FastVecScale(step, aim_dir, reach);
    passed_count = 0;
    /* These named pointers, and the short locals below, are live but also steer: each adds
       insns that exist at gcse and die later (asm operands keep the copy; the sign extension
       dies at combine). gcse's hash needs 677 buckets, max_cuid >= 1352, for retail's spill
       slots. See F4 in docs/contributing/matching-blockers.md. */
    {
        float *anchor = tether->start;
        qcopy(g_tether_chain_positions_l20[0], anchor);
    }
    {
        float *anchor = tether->start;
        qcopy(g_tether_chain_positions_l20[1], anchor);
    }
    {
    int i;
    for (i = 1; i < 20; i++) {
        amp = g_tether_amp_start_l20 + (g_tether_amp_end_l20 - g_tether_amp_start_l20) * (IntToFloat(i) * 0.05f);
        height = amp * FastSin(math_wrap_angle_to_pi(g_tether_height_phase_l20 + (float)i * g_tether_wave_spacing_a_l20));
        height += math_random_signed_float_range(g_tether_jitter_min_l20, g_tether_jitter_max_l20);
        old_height = g_tether_chain_heights_l20[i];
        g_tether_chain_heights_l20[i] = height;
        g_tether_chain_positions_l20[0][i].f[2] = g_tether_chain_positions_l20[0][i].f[2] - old_height;
        vec_transform_or_copy(&g_tether_chain_positions_l20[0][i], &g_tether_chain_positions_l20[0][i]);
        FastVecSub(node_offset, &g_tether_chain_positions_l20[0][i], g_tether_chain_steps_l20[i]);
        lerp_vector(next_step, node_offset, step, 0.85f);
        {
            float segment_length = FastVecLength(next_step);
            if (segment_length == 0.0f) {
                previous_node = &g_tether_chain_positions_l20[0][i - 1];
                qcopy(&g_tether_chain_positions_l20[0][i], previous_node);
            } else {
                FastVecScale(next_step, next_step, reach / segment_length);
                FastVecAdd(&g_tether_chain_positions_l20[0][i], g_tether_chain_steps_l20[i], next_step);
                qcopy(step, next_step);
            }
        }
        g_tether_chain_positions_l20[0][i].f[2] = g_tether_chain_positions_l20[0][i].f[2] + height;
        FastVecSub(node_offset, &g_tether_chain_positions_l20[0][i], g_tether_chain_steps_l20[i]);
        if (tether->first_target != 0) {
            if (!locked || tether->second_target == 0) {
                FastVecSub(pull, point_a, &g_tether_chain_positions_l20[0][i]);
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
                    FastVecSub(pull, point_b, &g_tether_chain_positions_l20[0][i]);
                else
                    FastVecSub(pull, point_a, &g_tether_chain_positions_l20[0][i]);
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
            angle = math_wrap_angle_to_pi(g_tether_angle_phase_l20 + (float)i * g_tether_wave_spacing_b_l20);
            amp = g_tether_wave_amp_c * FastSin(math_wrap_angle_to_pi(g_tether_wave_phase_l20 + (float)i * g_tether_wave_spacing_c_l20));
            qcopy(&g_tether_chain_positions_l20[1][i], &g_tether_chain_positions_l20[0][i]);
            height = amp * FastSin(angle) + math_random_signed_float_range(0.0f, 0.1f);
            g_tether_chain_mirror_heights_l20[i] = height;
            g_tether_chain_positions_l20[1][i].f[2] = g_tether_chain_positions_l20[1][i].f[2] + height;
            {
                float bearing = FastAddRotations(fast_arc_tan(node_offset[0], node_offset[1]), DEG(90));
                {
                    float radial = g_tether_radial_scale_l20 * FastCos(angle);
                    wave_offset[0] = FastCos(bearing) * radial;
                    wave_offset[1] = FastSin(bearing) * radial;
                    wave_offset[2] = 0.0f;
                    qcopy_nc(&g_tether_chain_offsets_l20[i], wave_offset);
                }
            }
            FastVecAdd(&g_tether_chain_positions_l20[1][i], &g_tether_chain_positions_l20[1][i], wave_offset);
        } else {
            mirror_index = 0x15 - i;
            qcopy(&g_tether_chain_positions_l20[1][i], &g_tether_chain_positions_l20[0][i]);
            g_tether_chain_positions_l20[1][i].f[2] = g_tether_chain_positions_l20[1][i].f[2] + g_tether_chain_mirror_heights_l20[mirror_index];
            FastVecAdd(&g_tether_chain_positions_l20[1][i], &g_tether_chain_positions_l20[1][i], &g_tether_chain_offsets_l20[mirror_index]);
            qcopy(wave_offset, &g_tether_chain_offsets_l20[i]);
        }
        if (i >= 2 && (i == 0x13 || !(i & 1))) {
            FastVecSub(scratch, &g_tether_chain_positions_l20[0][i], g_camera_l20.pos);
            if (g_spherical_world_l20 != 0) {
                float cpj = FastVecDot(scratch, g_hero.moby->rot_rows[2]);
                {
                    char *ax = g_hero.moby->rot_rows[2];
                    FastVecScale(pull, ax, cpj);
                    FastVecSub(scratch, scratch, pull);
                }
            } else {
                scratch[2] = 0;
            }
            view_length = FastVecLength(scratch);
            if (view_length == 0.0f)
                scratch[2] = 1.0f;
            else
                FastVecScale(scratch, scratch, 1.0f / view_length);
            scratch[3] = HIT_PUSH_MARK;
            qcopy(&probe_hit, scratch);
            blocked = CollLine(g_tether_coll_line_starts[i], &g_tether_chain_positions_l20[0][i], 0x10, self, 0);
            if (blocked != 0) {
                hit_moby = (Moby *)g_collision_hit_l20.moby;
                if (hit_moby != 0) {
                    hit_pvars = moby_get_target_info(hit_moby);
                    if ((float *)hit_pvars == 0) {
                        QueueMobyImpact(hit_moby, &probe_hit);
                    } else if (hit_moby->pclass == 0 || hit_moby->pclass->type != 5) {
                        QueueMobyImpact(hit_moby, &probe_hit);
                    } else {
                        blocked = 0;
                        passed_targets[passed_count++] = hit_moby;
                        hit_moby->collision = 0;
                    }
                }
                if (blocked != 0) {
                    qcopy(&g_tether_chain_positions_l20[0][i], g_collision_hit_l20.point.f);
                    {
                        short last = i;
                        tether->point_count = last;
                    }
                    qcopy(tether->end, g_collision_hit_l20.point.f);
                    if ((Moby *)g_collision_hit_l20.moby == 0) {
                        tether->first_target = 0;
                        tether->u.s.first_frames = 0;
                    }
                    break;
                }
            }
        }
    }
    }
    /* Restore the collision of the lockable targets that the chain passed through. */
    for (n = 0; n < passed_count; n++)
        passed_targets[n]->collision = passed_targets[n]->pclass->collision;
    if (blocked == 0)
        qcopy(tether->end, &g_tether_end_point_l20);
    if (tether->first_target != 0 && (tether->u.q & 0x0000FFFF0000FFFFUL) == 0) {
        up_part = hit_scratch.q;
        FastVecSub(pull, tether->first_target->position, g_camera_l20.pos);
        if (g_spherical_world_l20 != 0) {
            up_amount_a = FastVecDot(pull, g_hero.moby->rot_rows[2]);
            FastVecScale(up_part, g_hero.moby->rot_rows[2], up_amount_a);
            FastVecSub(pull, pull, up_part);
        } else {
            pull[2] = 0;
        }
        vec_scale_to_length(pull, pull, 1.0f);
        pull[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&hit_scratch.a.r, self, 0x210000, pull, (&g_weapon_table_l20[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        hit_scratch.a.r.kind = 5;
        hit_scratch.a.r.strength = 3;
        hit_scratch.a.r.source_class = (unsigned short)self->oclass;
        hit_interval_a = 5;
        QueueMobyImpact(tether->first_target, &hit_scratch.a.r);
        lock_pvars_a = moby_get_target_info(tether->first_target);
        if ((float *)lock_pvars_a != 0) {
            if (lock_pvars_a->max_health == 1)
                hit_interval_a = 1;
        }
        {
            short result = hit_interval_a;
            tether->u.s.unk_44 = result;
        }
    }
    if (tether->second_target != 0 && (tether->u.q & 0xFFFF0000FFFF0000UL) == 0) {
        FastVecSub(pull, tether->second_target->position, g_camera_l20.pos);
        if (g_spherical_world_l20 != 0) {
            up_amount_b = FastVecDot(pull, g_hero.moby->rot_rows[2]);
            FastVecScale(hit_scratch.q, g_hero.moby->rot_rows[2], up_amount_b);
            FastVecSub(pull, pull, hit_scratch.q);
        } else {
            pull[2] = 0;
        }
        vec_scale_to_length(pull, pull, 1.0f);
        pull[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&hit_scratch.b.r, self, 0x210000, pull, (&g_weapon_table_l20[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        hit_scratch.b.r.kind = 5;
        hit_scratch.b.r.strength = 3;
        hit_scratch.b.r.source_class = (unsigned short)self->oclass;
        hit_interval_b = 5;
        QueueMobyImpact(tether->second_target, &hit_scratch.b.r);
        lock_pvars_b = moby_get_target_info(tether->second_target);
        if ((float *)lock_pvars_b != 0) {
            if (lock_pvars_b->max_health == 1)
                hit_interval_b = 1;
        }
        {
            short result = hit_interval_b;
            tether->u.s.unk_46 = result;
        }
    }
    for (k = 0; k < 4; k++) {
        if (k < 2) {
            {
                float *from = tether->start;
                qcopy(hit_scratch.q, from);
            }
            spark_length = 0.4f;
        } else {
            qcopy(hit_scratch.q, tether->end);
            spark_length = 0.5f;
        }
        if (FastDecTimer(&g_tether_slot_timers_l20[k]) != 0) {
            g_tether_slot_timers_l20[k] = g_tether_reset_times_l20[k];
            g_tether_fade_values[k] = 0;
            spark_angle_a = math_random_signed_float_range(DEG(30), DEG(60));
            spark_angle_b = math_random_float_range(-DEG(60), DEG(10));
            FastVecScale(pull, aim_dir, spark_length);
            math_apply_axis_rotation_to_quat(pull, pull, g_hero.basis[1], spark_angle_b);
            math_apply_axis_rotation_to_quat(pull, pull, g_hero.basis[2], spark_angle_a);
            qcopy(g_tether_hit_nodes_l20[k].points, hit_scratch.q);
            kink_sign = 1.0f;
            FastVecAdd(&g_tether_hit_nodes_l20[k].points[1], hit_scratch.q, pull);
            for (j1 = 2; j1 < 5; j1++) {
                FastVecSub(hit_scratch.q + 4, &g_tether_hit_headers_l20[k].points[j1 - 1], g_camera_l20.pos);
                kf = math_random_float_range(DEG(10), DEG(55)) * kink_sign;
                kink_sign = -kink_sign;
                math_apply_axis_rotation_to_quat(pull, pull, hit_scratch.q + 4, kf);
                FastVecAdd(g_tether_hit_nodes_l20[k].points + j1, &g_tether_hit_headers_l20[k].points[j1 - 1], pull);
            }
        } else {
            for (j2 = 1; j2 < 5; j2++) {
                jitter = jitter_points[j2];
                FastVecSub(jitter, g_tether_hit_nodes_l20[k].points + j2, &g_tether_hit_headers_l20[k].points[j2 - 1]);
                jitter[0] = jitter[0] + math_random_signed_float_range(0.0f, 0.1f);
                jitter[1] = jitter[1] + math_random_signed_float_range(0.0f, 0.1f);
                jitter[2] = jitter[2] + math_random_signed_float_range(0.0f, 0.1f);
            }
            qcopy(g_tether_hit_nodes_l20[k].points, hit_scratch.q);
            for (j2 = 1; j2 < 5; j2++)
                FastVecAdd(g_tether_hit_nodes_l20[k].points + j2, &g_tether_hit_headers_l20[k].points[j2 - 1], jitter_points[j2]);
            {
                int x = g_tether_x_offsets_l20[k];
                int y = g_tether_slot_timers_l20[k];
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
        spark_angle_a = math_random_signed_float_range(DEG(30), DEG(60));
        spark_angle_b = math_random_float_range(-DEG(30), DEG(60));
        FastVecScale(pull, aim_dir, g_tether_vec_scale_l20);
        math_apply_axis_rotation_to_quat(pull, pull, g_hero.basis[1], spark_angle_b);
        math_apply_axis_rotation_to_quat(pull, pull, g_hero.basis[2], spark_angle_a);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        glow_size = math_random_float_range(0.2f, 0.6f);
        part_spawn_ground_effect(tether, 0xF, glow_size * 0.3f, glow_size, g_beam_halo_color_l20 | 0x7F000000, 0, spin, pull, 0.0f, 1);
        spin = -spin;
        part_spawn_ground_effect(tether, 0xF, glow_size * 0.15f, glow_size * 0.5f, 0x307F7F7F, 0, spin, pull, 0.0f, 1);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        glow_size = math_random_float_range(0.15f, 3.0f);
        part_spawn_ground_effect(tether->end, 0xC, glow_size * 0.1f, glow_size, g_beam_halo_color_l20 | 0x7F000000, 0, spin, &g_zero_vector_l20, 0.0f, 1);
    }
}

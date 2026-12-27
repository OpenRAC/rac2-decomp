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


extern WeaponRow g_weapon_table_l13[];
extern int g_spherical_world_l13;
extern Vec4 g_zero_vector_l13 MACRO_ADDR;
extern int g_tether_beam_cooldown_l13;
extern short g_tether_slot_timers_l13[] MACRO_ADDR;
extern short g_tether_segment_fades_l13[] MACRO_ADDR;
extern short g_tether_reset_times_l13[] MACRO_ADDR;
extern short g_tether_x_offsets_l13[] MACRO_ADDR;
extern CameraSystem g_camera_l13;
extern CollisionHit g_collision_hit_l13;
extern Moby *g_target_list_l13[];
extern float g_tether_line_starts_l13[][4], g_tether_chain_steps_l13[][4];
extern Vec4 g_tether_chain_positions_l13[2][20];
extern VecQuad g_tether_end_point_l13;
extern float g_tether_chain_heights_l13[];
extern Vec4 g_tether_chain_offsets_l13[];
extern float g_tether_chain_mirror_heights_l13[];
extern TetherBoltBefore g_tether_hit_headers_l13[];
extern TetherBolt g_tether_hit_nodes_l13[];

extern float g_tether_reach_l13 __attribute__((sda));
extern float g_tether_second_angle_limit_l13 __attribute__((sda));
extern float g_tether_angle_limit_l13 __attribute__((sda));
extern float g_tether_wave_phase_step_l13 __attribute__((sda));
extern float g_tether_wave_amp_start_l13 __attribute__((sda));
extern float g_tether_wave_amp_end_l13 __attribute__((sda));
extern float g_tether_height_phase_l13 __attribute__((sda));
extern float g_tether_wave_phase_speed_l13 __attribute__((sda));
extern float g_tether_angle_phase_l13 __attribute__((sda));
extern float g_tether_spiral_speed_l13 __attribute__((sda));
extern float g_tether_spiral_angle_step __attribute__((sda));
extern float g_tether_spiral_amp_l13 __attribute__((sda));
extern float g_tether_spiral_radius_l13 __attribute__((sda));
extern float g_tether_wave_phase_l13 __attribute__((sda));
extern float g_tether_spiral_phase_speed_l13 __attribute__((sda));
extern float g_tether_spiral_phase_step_l13 __attribute__((sda));
extern float g_tether_jitter_min_l13 __attribute__((sda));
extern float g_tether_jitter_max_l13 __attribute__((sda));
extern float g_tether_vec_scale_l13 __attribute__((sda));
extern float g_tether_score_weight_l13 __attribute__((sda));
extern int g_beam_halo_color_l13 __attribute__((sda));

extern int coll_process_hit(void *, float, int, char *, void *);
extern char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, float, int);

/* Draws and updates the lock-on chain that links the player to up to two targets, with glow spots and sparks. */
void lock_on_tether_update_boldan(Moby *moby)
{
    int dual_lock = (&g_weapon_table_l13[g_item_slot_to_record[ITEM_TESLA_CLAW]])->level != 0;
    float segment_length = g_tether_reach_l13 * 0.05f;
    LockOnTetherVars *rope = moby->pvars;
    float point_a[4] __attribute__((aligned(16)));
    float point_b[4] __attribute__((aligned(16)));
    float vb[4] __attribute__((aligned(16)));
    HitInfo hit __attribute__((aligned(16)));
    float beam_dir[4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    float segment[4] __attribute__((aligned(16)));
    float step[4] __attribute__((aligned(16)));
    float swirl_offset[4] __attribute__((aligned(16)));
    Moby *struck_mobys[128];
    float s2B0[4] __attribute__((aligned(16)));
    union {
        float q[16];
        struct { HitInfo r; } b;
        struct { float pad[4]; HitInfo r; } a;
    } hb __attribute__((aligned(16)));
    float tmp[5][4] __attribute__((aligned(16)));
    Moby *best_target = 0, *second_target = 0;
    int hit_found, struck_count;
    float best_score = 0.0f, second_score = 0.0f;
    float target_a_distance;
    float angle0, angle1;
    int n;
    Moby *candidate;
    int candidate_index;
    float flat_distance, heading_diff, facing_diff, side_dot, flat_length, score, up_component, heading_weight, distance_weight;
    float first_distance;
    TargetInfo *pvars_a;
    TargetInfo *pvars_b;
    Moby *target_a, *target_b;
    float distance_to_lock, blend;
    float amplitude, height_offset, angle, old_height, segments_left;
    int mirror_index;
    Moby *struck;
    TargetInfo *struck_pvars;
    float *axial_part, axial_a;
    TargetInfo *info_a;
    int rehit_delay_a;
    float axial_b;
    TargetInfo *info_b;
    int rehit_delay_b;
    float spark_length, spark_age, kink_sign;
    int j1, j2;
    float *relative;
    int spin;
    float glow_size, tail_segments_left;
    Vec4 *prev;
    float hero_up_component, flat_length_to_point;
    /* Declared here, not in its block: k's pseudo number sets the bucket of k + 1 in the
       gcse hash, which orders the spill slots at 0x394 and 0x398. */
    short fade;
    int k;

    g_tether_height_phase_l13 = FastAddRotations(g_tether_height_phase_l13, g_tether_wave_phase_speed_l13);
    g_tether_angle_phase_l13 = fast_subtract_rotations(g_tether_angle_phase_l13, g_tether_spiral_speed_l13);
    g_tether_wave_phase_l13 = FastAddRotations(g_tether_wave_phase_l13, g_tether_spiral_phase_speed_l13);

    /* A free target slot: score the candidates in range by how close they are and how little the
       player has to turn to them, keeping the best two. */
    if (rope->first_target == 0 || (dual_lock && rope->second_target == 0)) {
        if (rope->second_target != 0) {
            rope->first_target = rope->second_target;
            rope->u.s.first_frames = rope->u.s.second_frames;
            rope->second_target = 0;
            rope->u.s.second_frames = 0;
        } else {
            candidate_index = 0;
            for (candidate = g_target_list_l13[0]; candidate != 0; candidate = g_target_list_l13[++candidate_index]) {
                if (candidate != rope->first_target && candidate != rope->second_target) {
                    if (candidate != 0 && candidate->pclass != 0 && candidate->pclass->type == 5) {
                        if (candidate->state != MOBY_FREE) {
                        if (candidate->state != MOBY_DELETED) {
                            if (moby_get_target_info(candidate) != 0) {
                                FastVecSub(point_a, candidate->position, rope);
                                if (g_spherical_world_l13 != 0) {
                                    up_component = FastVecDot(point_a, g_hero.moby->rot_rows[2]);
                                    FastVecScale(point_b, g_hero.moby->rot_rows[2], up_component);
                                    FastVecSub(vb, point_a, point_b);
                                    flat_distance = FastVecLength(vb);
                                } else {
                                    flat_distance = vec_length_xy(point_a);
                                }
                                if (!(g_tether_reach_l13 < flat_distance)) {
                                    heading_diff = FastDiffRots(g_camera_l13.rot[2], fast_arc_tan(candidate->position[0] - g_camera_l13.pos[0], candidate->position[1] - g_camera_l13.pos[1]));
                                    if (!(g_tether_angle_limit_l13 < heading_diff)) {
                                        /* Dead on every path, but retail keeps it: the zero is reused by the
                                           `flat_length` test below ($f21, c.eq.s). */
                                        facing_diff = 0.0f;
                                        if (g_spherical_world_l13 != 0) {
                                            FastVecSub(point_b, candidate->position, g_hero.motion.pos);
                                            hero_up_component = FastVecDot(point_b, g_hero.moby->rot_rows[2]);
                                            FastVecScale(vb, g_hero.moby->rot_rows[2], hero_up_component);
                                            FastVecSub(point_b, point_b, vb);
                                            side_dot = FastVecDot(point_b, g_hero.moby->rot_rows);
                                            flat_length = FastVecLength(point_b);
                                            if (flat_length == 0.0f)
                                                continue;
                                            facing_diff = (PI / 2) - FastArcSin(side_dot / flat_length);
                                        } else {
                                            facing_diff = FastDiffRots(fast_arc_tan(candidate->position[0] - g_hero.motion.pos[0], candidate->position[1] - g_hero.motion.pos[1]), g_hero.motion.rot[2]);
                                        }
                                            if (!(g_tether_second_angle_limit_l13 < facing_diff)) {
                                                heading_weight = (g_tether_angle_limit_l13 - heading_diff) / g_tether_angle_limit_l13;
                                                distance_weight = (g_tether_reach_l13 - flat_distance) / g_tether_reach_l13;
                                                score = heading_weight * g_tether_score_weight_l13 + distance_weight;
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
        if (rope->first_target != 0) {
            second_target = best_target;
        } else {
            rope->first_target = best_target;
            rope->u.s.first_frames = 0;
            if (fast_dec_word_timer(&g_tether_beam_cooldown_l13) != 0)
                g_tether_beam_cooldown_l13 = 0xA;
        }
    }
    if (second_target != 0 && dual_lock) {
        first_distance = fast_vec_dist(rope, best_target->position);
        if (first_distance < g_tether_reach_l13 && first_distance + fast_vec_dist(best_target->position, second_target->position) < g_tether_reach_l13) {
            rope->u.s.second_frames = 0;
            rope->second_target = second_target;
        }
    }
    target_a_distance = 0.0f;
    if (rope->first_target != 0) {
        pvars_a = moby_get_target_info(rope->first_target);
        target_a = rope->first_target;
        qcopy(point_a, target_a->position);
        FastVecScale(point_b, target_a->rot_rows[2], pvars_a->aim_height);
        FastVecAdd(point_a, point_a, point_b);
        target_a_distance = fast_vec_dist(rope, point_a);
        segment_length = target_a_distance * 0.05f;
    }
    if (rope->second_target != 0) {
        pvars_b = moby_get_target_info(rope->second_target);
        target_b = rope->second_target;
        qcopy(point_b, target_b->position);
        FastVecScale(vb, target_b->rot_rows[2], pvars_b->aim_height);
        FastVecAdd(point_b, point_b, vb);
        segment_length = (fast_vec_dist(point_a, point_b) + target_a_distance) * 0.05f;
    }
    if (dual_lock)
        g_beam_halo_color_l13 = 0x207F20;
    else
        g_beam_halo_color_l13 = 0x7F2020;
    vec_clear_128(vb);
    make_hit_descriptor(&hit, moby, 0x210000, vb, (&g_weapon_table_l13[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
    hit.kind = 5;
    hit.strength = 1;
    hit.source_class = (unsigned short)moby->oclass;
    rope->point_count = 0x14;
    coll_process_hit(rope, 0.3f, 0x10, g_hero.moby, &hit);
    FastVecSub(beam_dir, rope->end, rope);
    vec_scale_to_length(beam_dir, beam_dir, 1.0f);
    if (rope->first_target != 0 || rope->second_target != 0) {
        FastVecCross(offset, beam_dir, g_hero.gravity_dir);
        math_apply_axis_rotation_to_quat(beam_dir, beam_dir, offset, DEG(10));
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
        qcopy(g_tether_chain_positions_l13[0], anchor);
    }
    {
        float *anchor = rope->start;
        qcopy(g_tether_chain_positions_l13[1], anchor);
    }
    {
    int i;
    /* Each point gets a traveling wave plus jitter, keeps its distance from the one before and
       bends towards the locked target. A second strand swirls around the first. */
    for (i = 1; i < 20; i++) {
        amplitude = g_tether_wave_amp_start_l13 + (g_tether_wave_amp_end_l13 - g_tether_wave_amp_start_l13) * (IntToFloat(i) * 0.05f);
        height_offset = amplitude * FastSin(math_wrap_angle_to_pi(g_tether_height_phase_l13 + (float)i * g_tether_wave_phase_step_l13));
        height_offset += math_random_signed_float_range(g_tether_jitter_min_l13, g_tether_jitter_max_l13);
        old_height = g_tether_chain_heights_l13[i];
        g_tether_chain_heights_l13[i] = height_offset;
        g_tether_chain_positions_l13[0][i].f[2] = g_tether_chain_positions_l13[0][i].f[2] - old_height;
        vec_transform_or_copy(&g_tether_chain_positions_l13[0][i], &g_tether_chain_positions_l13[0][i]);
        FastVecSub(offset, &g_tether_chain_positions_l13[0][i], g_tether_chain_steps_l13[i]);
        lerp_vector(segment, offset, step, 0.85f);
        {
            float step_length = FastVecLength(segment);
            if (step_length == 0.0f) {
                prev = &g_tether_chain_positions_l13[0][i - 1];
                qcopy(&g_tether_chain_positions_l13[0][i], prev);
            } else {
                FastVecScale(segment, segment, segment_length / step_length);
                FastVecAdd(&g_tether_chain_positions_l13[0][i], g_tether_chain_steps_l13[i], segment);
                qcopy(step, segment);
            }
        }
        g_tether_chain_positions_l13[0][i].f[2] = g_tether_chain_positions_l13[0][i].f[2] + height_offset;
        FastVecSub(offset, &g_tether_chain_positions_l13[0][i], g_tether_chain_steps_l13[i]);
        if (rope->first_target != 0) {
            if (!dual_lock || rope->second_target == 0) {
                FastVecSub(s2B0, point_a, &g_tether_chain_positions_l13[0][i]);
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
                    FastVecSub(s2B0, point_b, &g_tether_chain_positions_l13[0][i]);
                else
                    FastVecSub(s2B0, point_a, &g_tether_chain_positions_l13[0][i]);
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
            angle = math_wrap_angle_to_pi(g_tether_angle_phase_l13 + (float)i * g_tether_spiral_angle_step);
            amplitude = g_tether_spiral_amp_l13 * FastSin(math_wrap_angle_to_pi(g_tether_wave_phase_l13 + (float)i * g_tether_spiral_phase_step_l13));
            qcopy(&g_tether_chain_positions_l13[1][i], &g_tether_chain_positions_l13[0][i]);
            height_offset = amplitude * FastSin(angle) + math_random_signed_float_range(0.0f, 0.1f);
            g_tether_chain_mirror_heights_l13[i] = height_offset;
            g_tether_chain_positions_l13[1][i].f[2] = g_tether_chain_positions_l13[1][i].f[2] + height_offset;
            {
                float bearing = FastAddRotations(fast_arc_tan(offset[0], offset[1]), DEG(90));
                {
                    float radial = g_tether_spiral_radius_l13 * FastCos(angle);
                    swirl_offset[0] = FastCos(bearing) * radial;
                    swirl_offset[1] = FastSin(bearing) * radial;
                    swirl_offset[2] = 0.0f;
                    qcopy_nc(&g_tether_chain_offsets_l13[i], swirl_offset);
                }
            }
            FastVecAdd(&g_tether_chain_positions_l13[1][i], &g_tether_chain_positions_l13[1][i], swirl_offset);
        } else {
            mirror_index = 0x15 - i;
            qcopy(&g_tether_chain_positions_l13[1][i], &g_tether_chain_positions_l13[0][i]);
            g_tether_chain_positions_l13[1][i].f[2] = g_tether_chain_positions_l13[1][i].f[2] + g_tether_chain_mirror_heights_l13[mirror_index];
            FastVecAdd(&g_tether_chain_positions_l13[1][i], &g_tether_chain_positions_l13[1][i], &g_tether_chain_offsets_l13[mirror_index]);
            qcopy(swirl_offset, &g_tether_chain_offsets_l13[i]);
        }
        if (i >= 2 && (i == 0x13 || !(i & 1))) {
            FastVecSub(vb, &g_tether_chain_positions_l13[0][i], g_camera_l13.pos);
            if (g_spherical_world_l13 != 0) {
                float axial_distance = FastVecDot(vb, g_hero.moby->rot_rows[2]);
                {
                    char *ax = g_hero.moby->rot_rows[2];
                    FastVecScale(s2B0, ax, axial_distance);
                    FastVecSub(vb, vb, s2B0);
                }
            } else {
                vb[2] = 0;
            }
            flat_length_to_point = FastVecLength(vb);
            if (flat_length_to_point == 0.0f)
                vb[2] = 1.0f;
            else
                FastVecScale(vb, vb, 1.0f / flat_length_to_point);
            vb[3] = HIT_PUSH_MARK;
            qcopy(&hit, vb);
            hit_found = CollLine(g_tether_line_starts_l13[i], &g_tether_chain_positions_l13[0][i], 0x10, moby, 0);
            if (hit_found != 0) {
                struck = (Moby *)g_collision_hit_l13.moby;
                if (struck != 0) {
                    struck_pvars = moby_get_target_info(struck);
                    if ((float *)struck_pvars == 0) {
                        QueueMobyImpact(struck, &hit);
                    } else if (struck->pclass == 0 || struck->pclass->type != 5) {
                        QueueMobyImpact(struck, &hit);
                    } else {
                        hit_found = 0;
                        struck_mobys[struck_count++] = struck;
                        struck->collision = 0;
                    }
                }
                if (hit_found != 0) {
                    qcopy(&g_tether_chain_positions_l13[0][i], g_collision_hit_l13.point.f);
                    {
                        short last = i;
                        rope->point_count = last;
                    }
                    qcopy(rope->end, g_collision_hit_l13.point.f);
                    if ((Moby *)g_collision_hit_l13.moby == 0) {
                        rope->first_target = 0;
                        rope->u.s.first_frames = 0;
                    }
                    break;
                }
            }
        }
    }
    }
    /* Restore the word cleared on each damageable moby the rope passed through. */
    for (n = 0; n < struck_count; n++)
        struck_mobys[n]->collision = struck_mobys[n]->pclass->collision;
    if (hit_found == 0)
        qcopy(rope->end, &g_tether_end_point_l13);
    if (rope->first_target != 0 && (rope->u.q & 0x0000FFFF0000FFFFUL) == 0) {
        axial_part = hb.q;
        FastVecSub(s2B0, rope->first_target->position, g_camera_l13.pos);
        if (g_spherical_world_l13 != 0) {
            axial_a = FastVecDot(s2B0, g_hero.moby->rot_rows[2]);
            FastVecScale(axial_part, g_hero.moby->rot_rows[2], axial_a);
            FastVecSub(s2B0, s2B0, axial_part);
        } else {
            s2B0[2] = 0;
        }
        vec_scale_to_length(s2B0, s2B0, 1.0f);
        s2B0[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&hb.a.r, moby, 0x210000, s2B0, (&g_weapon_table_l13[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        hb.a.r.kind = 5;
        hb.a.r.strength = 3;
        hb.a.r.source_class = (unsigned short)moby->oclass;
        rehit_delay_a = 5;
        QueueMobyImpact(rope->first_target, &hb.a.r);
        info_a = moby_get_target_info(rope->first_target);
        if ((float *)info_a != 0) {
            if (info_a->max_health == 1)
                rehit_delay_a = 1;
        }
        {
            short result = rehit_delay_a;
            rope->u.s.unk_44 = result;
        }
    }
    if (rope->second_target != 0 && (rope->u.q & 0xFFFF0000FFFF0000UL) == 0) {
        FastVecSub(s2B0, rope->second_target->position, g_camera_l13.pos);
        if (g_spherical_world_l13 != 0) {
            axial_b = FastVecDot(s2B0, g_hero.moby->rot_rows[2]);
            FastVecScale(hb.q, g_hero.moby->rot_rows[2], axial_b);
            FastVecSub(s2B0, s2B0, hb.q);
        } else {
            s2B0[2] = 0;
        }
        vec_scale_to_length(s2B0, s2B0, 1.0f);
        s2B0[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&hb.b.r, moby, 0x210000, s2B0, (&g_weapon_table_l13[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        hb.b.r.kind = 5;
        hb.b.r.strength = 3;
        hb.b.r.source_class = (unsigned short)moby->oclass;
        rehit_delay_b = 5;
        QueueMobyImpact(rope->second_target, &hb.b.r);
        info_b = moby_get_target_info(rope->second_target);
        if ((float *)info_b != 0) {
            if (info_b->max_health == 1)
                rehit_delay_b = 1;
        }
        {
            short result = rehit_delay_b;
            rope->u.s.unk_46 = result;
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
        if (FastDecTimer(&g_tether_slot_timers_l13[k]) != 0) {
            g_tether_slot_timers_l13[k] = g_tether_reset_times_l13[k];
            g_tether_segment_fades_l13[k] = 0;
            angle0 = math_random_signed_float_range(DEG(30), DEG(60));
            angle1 = math_random_float_range(-DEG(60), DEG(10));
            FastVecScale(s2B0, beam_dir, spark_length);
            math_apply_axis_rotation_to_quat(s2B0, s2B0, g_hero.basis[1], angle1);
            math_apply_axis_rotation_to_quat(s2B0, s2B0, g_hero.basis[2], angle0);
            qcopy(g_tether_hit_nodes_l13[k].points, hb.q);
            kink_sign = 1.0f;
            FastVecAdd(&g_tether_hit_nodes_l13[k].points[1], hb.q, s2B0);
            for (j1 = 2; j1 < 5; j1++) {
                FastVecSub(hb.q + 4, &g_tether_hit_headers_l13[k].points[j1 - 1], g_camera_l13.pos);
                spark_age = math_random_float_range(DEG(10), DEG(55)) * kink_sign;
                kink_sign = -kink_sign;
                math_apply_axis_rotation_to_quat(s2B0, s2B0, hb.q + 4, spark_age);
                FastVecAdd(g_tether_hit_nodes_l13[k].points + j1, &g_tether_hit_headers_l13[k].points[j1 - 1], s2B0);
            }
        } else {
            for (j2 = 1; j2 < 5; j2++) {
                relative = tmp[j2];
                FastVecSub(relative, g_tether_hit_nodes_l13[k].points + j2, &g_tether_hit_headers_l13[k].points[j2 - 1]);
                relative[0] = relative[0] + math_random_signed_float_range(0.0f, 0.1f);
                relative[1] = relative[1] + math_random_signed_float_range(0.0f, 0.1f);
                relative[2] = relative[2] + math_random_signed_float_range(0.0f, 0.1f);
            }
            qcopy(g_tether_hit_nodes_l13[k].points, hb.q);
            for (j2 = 1; j2 < 5; j2++)
                FastVecAdd(g_tether_hit_nodes_l13[k].points + j2, &g_tether_hit_headers_l13[k].points[j2 - 1], tmp[j2]);
            {
                int x = g_tether_x_offsets_l13[k];
                int y = g_tether_slot_timers_l13[k];
                if (x < y)
                    x = y - x;
                else
                    x = x - y;
                spark_age = IntToFloat(x);
                spark_age = spark_age / IntToFloat(0xF);
            }
            {
                fade = FloatToInt((1.0f - spark_age) * 32.0f);
                g_tether_segment_fades_l13[k] = fade;
            }
        }
    }
    {
        angle0 = math_random_signed_float_range(DEG(30), DEG(60));
        angle1 = math_random_float_range(-DEG(30), DEG(60));
        FastVecScale(s2B0, beam_dir, g_tether_vec_scale_l13);
        math_apply_axis_rotation_to_quat(s2B0, s2B0, g_hero.basis[1], angle1);
        math_apply_axis_rotation_to_quat(s2B0, s2B0, g_hero.basis[2], angle0);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        glow_size = math_random_float_range(0.2f, 0.6f);
        part_spawn_ground_effect(rope, 0xF, glow_size * 0.3f, glow_size, g_beam_halo_color_l13 | 0x7F000000, 0, spin, s2B0, 0.0f, 1);
        spin = -spin;
        part_spawn_ground_effect(rope, 0xF, glow_size * 0.15f, glow_size * 0.5f, 0x307F7F7F, 0, spin, s2B0, 0.0f, 1);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        glow_size = math_random_float_range(0.15f, 3.0f);
        part_spawn_ground_effect(rope->end, 0xC, glow_size * 0.1f, glow_size, g_beam_halo_color_l13 | 0x7F000000, 0, spin, &g_zero_vector_l13, 0.0f, 1);
    }
}

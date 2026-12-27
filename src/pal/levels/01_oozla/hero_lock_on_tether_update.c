#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/camera.h"
#include "units.h"
#include "pal_frames.h"
#include "pvars/lock_on_tether.h"
#include "structs/collision.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/moby.h"
#include "structs/hit_info.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/collision.h"
#include "structs/tether.h"

/* The lock-on tether: a chain of twenty points that hangs from the player's hand to up to two
   locked targets, its glow spots and sparks. Only the fields this function touches are named. */

extern WeaponRow g_weapon_table_l01[];
extern int g_spherical_world_l01;
extern Vec4 g_zero_vector_l01 MACRO_ADDR;
extern int g_tether_beam_cooldown_l01;
extern short g_tether_slot_timers_l01[] MACRO_ADDR;
extern short g_tether_fades_l01[] MACRO_ADDR;
extern short g_tether_reset_times_l01[] MACRO_ADDR;
extern short g_tether_x_offsets_l01[] MACRO_ADDR;
extern CameraSystem g_camera_l01;
extern CollisionHit g_collision_hit_l01;
extern Moby *g_target_list_l01[];
extern float g_tether_ray_origins_l01[][4], g_tether_chain_steps_l01[][4];
extern Vec4 g_tether_chain_positions_l01[2][20];
extern VecQuad g_tether_anchor_copy;
extern float g_tether_chain_heights_l01[];
extern Vec4 g_tether_chain_offsets_l01[];
extern float g_tether_chain_mirror_heights_l01[];
extern TetherBoltBefore g_tether_headers_l01[];
extern TetherBolt g_tether_nodes_l01[];

extern float g_tether_reach_l01 __attribute__((sda));
extern float g_tether_squared_limit __attribute__((sda));
extern float g_tether_angle_limit_l01 __attribute__((sda));
extern float g_tether_wave_spacing_l01 __attribute__((sda));
extern float g_tether_amp_start_l01 __attribute__((sda));
extern float g_tether_amp_end_l01 __attribute__((sda));
extern float g_tether_height_phase_l01 __attribute__((sda));
extern float g_tether_wave_speed_l01 __attribute__((sda));
extern float g_tether_angle_phase_l01 __attribute__((sda));
extern float g_tether_spiral_speed_l01 __attribute__((sda));
extern float g_tether_spiral_spacing_l01 __attribute__((sda));
extern float g_tether_ripple_amp_l01 __attribute__((sda));
extern float g_tether_radial_scale_l01 __attribute__((sda));
extern float g_tether_wave_phase_l01 __attribute__((sda));
extern float g_tether_ripple_speed_l01 __attribute__((sda));
extern float g_tether_ripple_spacing_l01 __attribute__((sda));
extern float g_tether_jitter_min_l01 __attribute__((sda));
extern float g_tether_jitter_max_l01 __attribute__((sda));
extern float g_tether_vector_scale_l01 __attribute__((sda));
extern float g_tether_score_weight_l01 __attribute__((sda));
extern int g_beam_halo_color_l01 __attribute__((sda));

extern int coll_process_hit(void *, int, char *, void *, float);
extern char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, int, float);

/* Runs the lock-on beam from the player to the targets they have locked. It picks the best targets in front of the player, hangs a chain of twenty points between them and adds glow and sparks (PAL copy). */
void hero_lock_on_tether_update_l01_pal(Moby *self)
{
    int dual_lock = (&g_weapon_table_l01[g_item_slot_to_record[ITEM_TESLA_CLAW]])->level != 0;
    float point_spacing = g_tether_reach_l01 * 0.05f;
    LockOnTetherVars *rope = self->pvars;
    float lock_point_a[4] __attribute__((aligned(16)));
    float va[4] __attribute__((aligned(16)));
    float vb[4] __attribute__((aligned(16)));
    HitInfo hit_desc __attribute__((aligned(16)));
    float beam_direction[4] __attribute__((aligned(16)));
    float from_root[4] __attribute__((aligned(16)));
    float link[4] __attribute__((aligned(16)));
    float link_direction[4] __attribute__((aligned(16)));
    float ripple_offset[4] __attribute__((aligned(16)));
    Moby *skipped_targets[128];
    float s2B0[4] __attribute__((aligned(16)));
    union {
        float q[16];
        struct { HitInfo r; } b;
        struct { float pad[4]; HitInfo r; } a;
    } hb __attribute__((aligned(16)));
    float jitter_offsets[5][4] __attribute__((aligned(16)));
    Moby *best = 0, *second = 0;
    int line_hit, skipped_count;
    float best_score = 0.0f, second_score = 0.0f;
    float first_length;
    float spread_angle_a, spread_angle_b;
    int restore_index;
    Moby *candidate;
    int candidate_index;
    float lateral_distance, heading_error, side_angle, side_dot, side_length, score, along_aim, angle_closeness, distance_closeness;
    float first_distance;
    TargetInfo *lock_info_a;
    TargetInfo *lock_info_b;
    Moby *target_a, *target_b;
    float length, blend;
    float amp, height, spiral_angle, previous_height, links_left;
    int mirror_index;
    Moby *struck;
    TargetInfo *struck_info;
    float *tv, along_a;
    TargetInfo *impact_info_a;
    int rehit_delay_a;
    float along_b;
    TargetInfo *impact_info_b;
    int rehit_delay_b;
    float bolt_scale, kf, bend_sign;
    int joint, jitter_joint;
    float *q;
    int spin;
    float spark_size, end_links_left;
    Vec4 *previous_point;
    float along_aim_side, radial_length;
    /* Declared here, not in its block: k's pseudo number sets the bucket of k + 1 in the
       gcse hash, which orders the spill slots at 0x394 and 0x398. */
    short fade;
    int k;

    g_tether_height_phase_l01 = FastAddRotations(g_tether_height_phase_l01, g_tether_wave_speed_l01);
    g_tether_angle_phase_l01 = fast_subtract_rotations(g_tether_angle_phase_l01, g_tether_spiral_speed_l01);
    g_tether_wave_phase_l01 = FastAddRotations(g_tether_wave_phase_l01, g_tether_ripple_speed_l01);

    if (rope->first_target == 0 || (dual_lock && rope->second_target == 0)) {
        if (rope->second_target != 0) {
            rope->first_target = rope->second_target;
            rope->u.s.first_frames = rope->u.s.second_frames;
            rope->second_target = 0;
            rope->u.s.second_frames = 0;
        } else {
            candidate_index = 0;
            for (candidate = g_target_list_l01[0]; candidate != 0; candidate = g_target_list_l01[++candidate_index]) {
                if (candidate != rope->first_target && candidate != rope->second_target) {
                    if (candidate != 0 && candidate->pclass != 0 && candidate->pclass->type == 5) {
                        if (candidate->state != MOBY_FREE) {
                        if (candidate->state != MOBY_DELETED) {
                            if (moby_get_target_info(candidate) != 0) {
                                FastVecSub(lock_point_a, candidate->position, rope);
                                if (g_spherical_world_l01 != 0) {
                                    along_aim = FastVecDot(lock_point_a, g_hero.moby->rot_rows[2]);
                                    FastVecScale(va, g_hero.moby->rot_rows[2], along_aim);
                                    FastVecSub(vb, lock_point_a, va);
                                    lateral_distance = FastVecLength(vb);
                                } else {
                                    lateral_distance = vec_length_xy(lock_point_a);
                                }
                                if (!(g_tether_reach_l01 < lateral_distance)) {
                                    heading_error = FastDiffRots(g_camera_l01.rot[2], fast_arc_tan(candidate->position[0] - g_camera_l01.pos[0], candidate->position[1] - g_camera_l01.pos[1]));
                                    if (!(g_tether_angle_limit_l01 < heading_error)) {
                                        /* Dead on every path, but retail keeps it: the zero is reused by the
                                           `sm` test below ($f21, c.eq.s). */
                                        side_angle = 0.0f;
                                        if (g_spherical_world_l01 != 0) {
                                            FastVecSub(va, candidate->position, g_hero.motion.pos);
                                            along_aim_side = FastVecDot(va, g_hero.moby->rot_rows[2]);
                                            FastVecScale(vb, g_hero.moby->rot_rows[2], along_aim_side);
                                            FastVecSub(va, va, vb);
                                            side_dot = FastVecDot(va, g_hero.moby->rot_rows);
                                            side_length = FastVecLength(va);
                                            if (side_length == 0.0f)
                                                continue;
                                            side_angle = (PI / 2) - FastArcSin(side_dot / side_length);
                                        } else {
                                            side_angle = FastDiffRots(fast_arc_tan(candidate->position[0] - g_hero.motion.pos[0], candidate->position[1] - g_hero.motion.pos[1]), g_hero.motion.rot[2]);
                                        }
                                            if (!(g_tether_squared_limit < side_angle)) {
                                                angle_closeness = (g_tether_angle_limit_l01 - heading_error) / g_tether_angle_limit_l01;
                                                distance_closeness = (g_tether_reach_l01 - lateral_distance) / g_tether_reach_l01;
                                                score = angle_closeness * g_tether_score_weight_l01 + distance_closeness;
                                                if (best_score < score) {
                                                    second_score = best_score;
                                                    best_score = score;
                                                    second = best;
                                                    best = candidate;
                                                } else if (second_score < score) {
                                                    second = candidate;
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
        if (rope->first_target != 0) {
            second = best;
        } else {
            rope->first_target = best;
            rope->u.s.first_frames = 0;
            if (fast_dec_word_timer(&g_tether_beam_cooldown_l01) != 0)
                g_tether_beam_cooldown_l01 = 8;
        }
    }
    if (second != 0 && dual_lock) {
        first_distance = fast_vec_dist(rope, best->position);
        if (first_distance < g_tether_reach_l01 && first_distance + fast_vec_dist(best->position, second->position) < g_tether_reach_l01) {
            rope->u.s.second_frames = 0;
            rope->second_target = second;
        }
    }
    first_length = 0.0f;
    if (rope->first_target != 0) {
        lock_info_a = moby_get_target_info(rope->first_target);
        target_a = rope->first_target;
        qcopy(lock_point_a, target_a->position);
        FastVecScale(va, target_a->rot_rows[2], lock_info_a->aim_height);
        FastVecAdd(lock_point_a, lock_point_a, va);
        first_length = fast_vec_dist(rope, lock_point_a);
        point_spacing = first_length * 0.05f;
    }
    if (rope->second_target != 0) {
        lock_info_b = moby_get_target_info(rope->second_target);
        target_b = rope->second_target;
        qcopy(va, target_b->position);
        FastVecScale(vb, target_b->rot_rows[2], lock_info_b->aim_height);
        FastVecAdd(va, va, vb);
        point_spacing = (fast_vec_dist(lock_point_a, va) + first_length) * 0.05f;
    }
    if (dual_lock)
        g_beam_halo_color_l01 = 0x207F20;
    else
        g_beam_halo_color_l01 = 0x7F2020;
    vec_clear_128(vb);
    make_hit_descriptor(&hit_desc, self, 0x210000, vb, (&g_weapon_table_l01[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
    hit_desc.kind = 5;
    hit_desc.strength = 1;
    hit_desc.source_class = (unsigned short)self->oclass;
    rope->point_count = 0x14;
    coll_process_hit(rope, 0x10, g_hero.moby, &hit_desc, 0.3f);
    FastVecSub(beam_direction, rope->end, rope);
    vec_scale_to_length(beam_direction, beam_direction, 1.0f);
    if (rope->first_target != 0 || rope->second_target != 0) {
        FastVecCross(from_root, beam_direction, g_hero.gravity_dir);
        math_apply_axis_rotation_to_quat(beam_direction, beam_direction, from_root, DEG(10));
    }
    line_hit = 0;
    FastVecScale(link_direction, beam_direction, point_spacing);
    skipped_count = 0;
    /* These named pointers, and the short locals below, are live but also steer: each adds
       insns that exist at gcse and die later (asm operands keep the copy; the sign extension
       dies at combine). gcse's hash needs 677 buckets, max_cuid >= 1352, for retail's spill
       slots. See F4 in docs/contributing/matching-blockers.md. */
    {
        float *anchor = rope->start;
        qcopy(g_tether_chain_positions_l01[0], anchor);
    }
    {
        float *anchor = rope->start;
        qcopy(g_tether_chain_positions_l01[1], anchor);
    }
    {
    int i;
    for (i = 1; i < 20; i++) {
        amp = g_tether_amp_start_l01 + (g_tether_amp_end_l01 - g_tether_amp_start_l01) * (IntToFloat(i) * 0.05f);
        height = amp * FastSin(math_wrap_angle_to_pi(g_tether_height_phase_l01 + (float)i * g_tether_wave_spacing_l01));
        height += math_random_signed_float_range(g_tether_jitter_min_l01, g_tether_jitter_max_l01);
        previous_height = g_tether_chain_heights_l01[i];
        g_tether_chain_heights_l01[i] = height;
        g_tether_chain_positions_l01[0][i].f[2] = g_tether_chain_positions_l01[0][i].f[2] - previous_height;
        vec_transform_or_copy(&g_tether_chain_positions_l01[0][i], &g_tether_chain_positions_l01[0][i]);
        FastVecSub(from_root, &g_tether_chain_positions_l01[0][i], g_tether_chain_steps_l01[i]);
        lerp_vector(link, from_root, link_direction, 0.85f);
        {
            float link_length = FastVecLength(link);
            if (link_length == 0.0f) {
                previous_point = &g_tether_chain_positions_l01[0][i - 1];
                qcopy(&g_tether_chain_positions_l01[0][i], previous_point);
            } else {
                FastVecScale(link, link, point_spacing / link_length);
                FastVecAdd(&g_tether_chain_positions_l01[0][i], g_tether_chain_steps_l01[i], link);
                qcopy(link_direction, link);
            }
        }
        g_tether_chain_positions_l01[0][i].f[2] = g_tether_chain_positions_l01[0][i].f[2] + height;
        FastVecSub(from_root, &g_tether_chain_positions_l01[0][i], g_tether_chain_steps_l01[i]);
        if (rope->first_target != 0) {
            if (!dual_lock || rope->second_target == 0) {
                FastVecSub(s2B0, lock_point_a, &g_tether_chain_positions_l01[0][i]);
                length = FastVecLength(s2B0);
                if (length != 0.0f) {
                    if (i == 0x13) {
                        blend = 0.5f;
                        point_spacing = length;
                    } else if (i >= 0x10) {
                        blend = 0.5f;
                        links_left = IntToFloat(0x13 - i);
                        point_spacing = length / links_left;
                    } else {
                        blend = 0.1f;
                    }
                    FastVecScale(s2B0, s2B0, point_spacing / length);
                    lerp_vector(link_direction, link_direction, s2B0, blend);
                }
            } else {
                if (i >= 10)
                    FastVecSub(s2B0, va, &g_tether_chain_positions_l01[0][i]);
                else
                    FastVecSub(s2B0, lock_point_a, &g_tether_chain_positions_l01[0][i]);
                length = FastVecLength(s2B0);
                if (length != 0.0f) {
                    if (i == 9 || i == 0x13) {
                        blend = 0.7f;
                        point_spacing = length;
                    } else if (i >= 5 && i < 10) {
                        blend = 0.7f;
                        links_left = IntToFloat(9 - i);
                        point_spacing = length / links_left;
                    } else if (i >= 0xF) {
                        blend = 0.7f;
                        end_links_left = IntToFloat(0x13 - i);
                        point_spacing = length / end_links_left;
                    } else {
                        blend = 0.2f;
                    }
                    FastVecScale(s2B0, s2B0, point_spacing / length);
                    lerp_vector(link_direction, link_direction, s2B0, blend);
                }
            }
        }
        if (i < 10) {
            spiral_angle = math_wrap_angle_to_pi(g_tether_angle_phase_l01 + (float)i * g_tether_spiral_spacing_l01);
            amp = g_tether_ripple_amp_l01 * FastSin(math_wrap_angle_to_pi(g_tether_wave_phase_l01 + (float)i * g_tether_ripple_spacing_l01));
            qcopy(&g_tether_chain_positions_l01[1][i], &g_tether_chain_positions_l01[0][i]);
            height = amp * FastSin(spiral_angle) + math_random_signed_float_range(0.0f, 0.1f);
            g_tether_chain_mirror_heights_l01[i] = height;
            g_tether_chain_positions_l01[1][i].f[2] = g_tether_chain_positions_l01[1][i].f[2] + height;
            {
                float bearing = FastAddRotations(fast_arc_tan(from_root[0], from_root[1]), DEG(90));
                {
                    float radial = g_tether_radial_scale_l01 * FastCos(spiral_angle);
                    ripple_offset[0] = FastCos(bearing) * radial;
                    ripple_offset[1] = FastSin(bearing) * radial;
                    ripple_offset[2] = 0.0f;
                    qcopy_nc(&g_tether_chain_offsets_l01[i], ripple_offset);
                }
            }
            FastVecAdd(&g_tether_chain_positions_l01[1][i], &g_tether_chain_positions_l01[1][i], ripple_offset);
        } else {
            mirror_index = 0x15 - i;
            qcopy(&g_tether_chain_positions_l01[1][i], &g_tether_chain_positions_l01[0][i]);
            g_tether_chain_positions_l01[1][i].f[2] = g_tether_chain_positions_l01[1][i].f[2] + g_tether_chain_mirror_heights_l01[mirror_index];
            FastVecAdd(&g_tether_chain_positions_l01[1][i], &g_tether_chain_positions_l01[1][i], &g_tether_chain_offsets_l01[mirror_index]);
            qcopy(ripple_offset, &g_tether_chain_offsets_l01[i]);
        }
        if (i >= 2 && (i == 0x13 || !(i & 1))) {
            FastVecSub(vb, &g_tether_chain_positions_l01[0][i], g_camera_l01.pos);
            if (g_spherical_world_l01 != 0) {
                float cpj = FastVecDot(vb, g_hero.moby->rot_rows[2]);
                {
                    char *ax = g_hero.moby->rot_rows[2];
                    FastVecScale(s2B0, ax, cpj);
                    FastVecSub(vb, vb, s2B0);
                }
            } else {
                vb[2] = 0;
            }
            radial_length = FastVecLength(vb);
            if (radial_length == 0.0f)
                vb[2] = 1.0f;
            else
                FastVecScale(vb, vb, 1.0f / radial_length);
            vb[3] = HIT_PUSH_MARK;
            qcopy(&hit_desc, vb);
            line_hit = CollLine(g_tether_ray_origins_l01[i], &g_tether_chain_positions_l01[0][i], 0x10, self, 0);
            if (line_hit != 0) {
                struck = (Moby *)g_collision_hit_l01.moby;
                if (struck != 0) {
                    struck_info = moby_get_target_info(struck);
                    if ((float *)struck_info == 0) {
                        QueueMobyImpact(struck, &hit_desc);
                    } else if (struck->pclass == 0 || struck->pclass->type != 5) {
                        QueueMobyImpact(struck, &hit_desc);
                    } else {
                        line_hit = 0;
                        skipped_targets[skipped_count++] = struck;
                        struck->collision = 0;
                    }
                }
                if (line_hit != 0) {
                    qcopy(&g_tether_chain_positions_l01[0][i], g_collision_hit_l01.point.f);
                    {
                        short last = i;
                        rope->point_count = last;
                    }
                    qcopy(rope->end, g_collision_hit_l01.point.f);
                    if ((Moby *)g_collision_hit_l01.moby == 0) {
                        rope->first_target = 0;
                        rope->u.s.first_frames = 0;
                    }
                    break;
                }
            }
        }
    }
    }
    for (restore_index = 0; restore_index < skipped_count; restore_index++)
        skipped_targets[restore_index]->collision = skipped_targets[restore_index]->pclass->collision;
    if (line_hit == 0)
        qcopy(rope->end, &g_tether_anchor_copy);
    if (rope->first_target != 0 && (rope->u.q & 0x0000FFFF0000FFFFUL) == 0) {
        tv = hb.q;
        FastVecSub(s2B0, rope->first_target->position, g_camera_l01.pos);
        if (g_spherical_world_l01 != 0) {
            along_a = FastVecDot(s2B0, g_hero.moby->rot_rows[2]);
            FastVecScale(tv, g_hero.moby->rot_rows[2], along_a);
            FastVecSub(s2B0, s2B0, tv);
        } else {
            s2B0[2] = 0;
        }
        vec_scale_to_length(s2B0, s2B0, 1.0f);
        s2B0[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&hb.a.r, self, 0x210000, s2B0, (&g_weapon_table_l01[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        hb.a.r.kind = 5;
        hb.a.r.strength = 3;
        hb.a.r.source_class = (unsigned short)self->oclass;
        rehit_delay_a = 5;
        QueueMobyImpact(rope->first_target, &hb.a.r);
        impact_info_a = moby_get_target_info(rope->first_target);
        if ((float *)impact_info_a != 0) {
            if (impact_info_a->max_health == 1)
                rehit_delay_a = 1;
        }
        {
            short result = PAL_FRAMES(rehit_delay_a);
            rope->u.s.unk_44 = result;
        }
    }
    if (rope->second_target != 0 && (rope->u.q & 0xFFFF0000FFFF0000UL) == 0) {
        FastVecSub(s2B0, rope->second_target->position, g_camera_l01.pos);
        if (g_spherical_world_l01 != 0) {
            along_b = FastVecDot(s2B0, g_hero.moby->rot_rows[2]);
            FastVecScale(hb.q, g_hero.moby->rot_rows[2], along_b);
            FastVecSub(s2B0, s2B0, hb.q);
        } else {
            s2B0[2] = 0;
        }
        vec_scale_to_length(s2B0, s2B0, 1.0f);
        s2B0[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&hb.b.r, self, 0x210000, s2B0, (&g_weapon_table_l01[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        hb.b.r.kind = 5;
        hb.b.r.strength = 3;
        hb.b.r.source_class = (unsigned short)self->oclass;
        rehit_delay_b = 5;
        QueueMobyImpact(rope->second_target, &hb.b.r);
        impact_info_b = moby_get_target_info(rope->second_target);
        if ((float *)impact_info_b != 0) {
            if (impact_info_b->max_health == 1)
                rehit_delay_b = 1;
        }
        {
            short result = PAL_FRAMES(rehit_delay_b);
            rope->u.s.unk_46 = result;
        }
    }
    for (k = 0; k < 4; k++) {
        if (k < 2) {
            {
                float *from = rope->start;
                qcopy(hb.q, from);
            }
            bolt_scale = 0.4f;
        } else {
            qcopy(hb.q, rope->end);
            bolt_scale = 0.5f;
        }
        if (FastDecTimer(&g_tether_slot_timers_l01[k]) != 0) {
            g_tether_slot_timers_l01[k] = PAL_FRAMES(g_tether_reset_times_l01[k]);
            g_tether_fades_l01[k] = 0;
            spread_angle_a = math_random_signed_float_range(DEG(30), DEG(60));
            spread_angle_b = math_random_float_range(-DEG(60), DEG(10));
            FastVecScale(s2B0, beam_direction, bolt_scale);
            math_apply_axis_rotation_to_quat(s2B0, s2B0, g_hero.basis[1], spread_angle_b);
            math_apply_axis_rotation_to_quat(s2B0, s2B0, g_hero.basis[2], spread_angle_a);
            qcopy(g_tether_nodes_l01[k].points, hb.q);
            bend_sign = 1.0f;
            FastVecAdd(&g_tether_nodes_l01[k].points[1], hb.q, s2B0);
            for (joint = 2; joint < 5; joint++) {
                FastVecSub(hb.q + 4, &g_tether_headers_l01[k].points[joint - 1], g_camera_l01.pos);
                kf = math_random_float_range(DEG(10), DEG(55)) * bend_sign;
                bend_sign = -bend_sign;
                math_apply_axis_rotation_to_quat(s2B0, s2B0, hb.q + 4, kf);
                FastVecAdd(g_tether_nodes_l01[k].points + joint, &g_tether_headers_l01[k].points[joint - 1], s2B0);
            }
        } else {
            for (jitter_joint = 1; jitter_joint < 5; jitter_joint++) {
                q = jitter_offsets[jitter_joint];
                FastVecSub(q, g_tether_nodes_l01[k].points + jitter_joint, &g_tether_headers_l01[k].points[jitter_joint - 1]);
                q[0] = q[0] + math_random_signed_float_range(0.0f, 0.1f);
                q[1] = q[1] + math_random_signed_float_range(0.0f, 0.1f);
                q[2] = q[2] + math_random_signed_float_range(0.0f, 0.1f);
            }
            qcopy(g_tether_nodes_l01[k].points, hb.q);
            for (jitter_joint = 1; jitter_joint < 5; jitter_joint++)
                FastVecAdd(g_tether_nodes_l01[k].points + jitter_joint, &g_tether_headers_l01[k].points[jitter_joint - 1], jitter_offsets[jitter_joint]);
            {
                int frames_apart = g_tether_x_offsets_l01[k];
                int timer_value = g_tether_slot_timers_l01[k];
                if (frames_apart < timer_value)
                    frames_apart = timer_value - frames_apart;
                else
                    frames_apart = frames_apart - timer_value;
                kf = IntToFloat(frames_apart);
                kf = kf / IntToFloat(0xC);
            }
            {
                fade = FloatToInt((1.0f - kf) * 32.0f);
                g_tether_fades_l01[k] = fade;
            }
        }
    }
    {
        spread_angle_a = math_random_signed_float_range(DEG(30), DEG(60));
        spread_angle_b = math_random_float_range(-DEG(30), DEG(60));
        FastVecScale(s2B0, beam_direction, g_tether_vector_scale_l01 * 1.2f);
        math_apply_axis_rotation_to_quat(s2B0, s2B0, g_hero.basis[1], spread_angle_b);
        math_apply_axis_rotation_to_quat(s2B0, s2B0, g_hero.basis[2], spread_angle_a);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        spark_size = math_random_float_range(0.2f, 0.6f);
        part_spawn_ground_effect(rope, 0xC, spark_size * 0.3f, spark_size, g_beam_halo_color_l01 | 0x7F000000, 0, spin, s2B0, 1, 0.0f);
        spin = -spin;
        part_spawn_ground_effect(rope, 0xC, spark_size * 0.15f, spark_size * 0.5f, 0x307F7F7F, 0, spin, s2B0, 1, 0.0f);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        spark_size = math_random_float_range(0.15f, 3.0f);
        part_spawn_ground_effect(rope->end, 0xA, spark_size * 0.1f, spark_size, g_beam_halo_color_l01 | 0x7F000000, 0, spin, &g_zero_vector_l01, 1, 0.0f);
    }
}

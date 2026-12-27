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

extern WeaponRow g_weapon_table_l15[];
extern int g_spherical_world_l15;
extern Vec4 g_zero_vector_l15 MACRO_ADDR;
extern int g_tether_beam_cooldown_l15;
extern short g_tether_slot_timers_l15[] MACRO_ADDR;
extern short g_tether_l15_fade_table[] MACRO_ADDR;
extern short g_tether_reset_times_l15[] MACRO_ADDR;
extern short g_tether_x_offsets_l15[] MACRO_ADDR;
extern CameraSystem g_camera_l15;
extern CollisionHit g_collision_hit_l15;
extern Moby *g_target_list_l15[];
extern float g_tether_collision_start_table[][4], g_tether_chain_steps_l15[][4];
extern Vec4 g_tether_chain_positions_l15[2][20];
extern VecQuad g_tether_l15_end_point;
extern float g_tether_chain_heights_l15[];
extern Vec4 g_tether_chain_offsets_l15[];
extern float g_tether_chain_mirror_heights_l15[];
extern TetherBoltBefore g_tether_header_table[];
extern TetherBolt g_tether_l15_node_table[];

extern float g_tether_reach_l15 __attribute__((sda));
extern float g_tether_angle_limit_a __attribute__((sda));
extern float g_tether_angle_limit_b __attribute__((sda));
extern float g_tether_wave_a_spacing __attribute__((sda));
extern float g_tether_l15_wave_amp_start __attribute__((sda));
extern float g_tether_l15_wave_amp_end __attribute__((sda));
extern float g_tether_height_phase_l15 __attribute__((sda));
extern float g_tether_l15_wave_a_speed __attribute__((sda));
extern float g_tether_angle_phase_l15 __attribute__((sda));
extern float g_tether_l15_spiral_speed __attribute__((sda));
extern float g_tether_l15_spiral_spacing __attribute__((sda));
extern float g_tether_wave_b_amp __attribute__((sda));
extern float g_tether_l15_radial_scale __attribute__((sda));
extern float g_tether_wave_phase_l15 __attribute__((sda));
extern float g_tether_l15_wave_b_speed __attribute__((sda));
extern float g_tether_wave_b_spacing __attribute__((sda));
extern float g_tether_l15_jitter_min __attribute__((sda));
extern float g_tether_l15_jitter_max __attribute__((sda));
extern float g_tether_pull_scale __attribute__((sda));
extern float g_tether_l15_score_weight __attribute__((sda));
extern int g_beam_halo_color_l15 __attribute__((sda));

extern int coll_process_hit(void *, float, int, char *, void *);
extern char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, float, int);

/* Updates the lock-on tether: picks the best one or two targets in front of the player,
   swings a 20-point rope from the hand to them, and spawns the glow and sparks. */
void hero_l15_lock_on_tether_update(Moby *moby)
{
    int locked = (&g_weapon_table_l15[g_item_slot_to_record[ITEM_TESLA_CLAW]])->level != 0;
    float reach = g_tether_reach_l15 * 0.05f;
    LockOnTetherVars *tether = moby->pvars;
    float aim_point_a[4] __attribute__((aligned(16)));
    float aim_point_b[4] __attribute__((aligned(16)));
    float work_vec[4] __attribute__((aligned(16)));
    HitInfo rope_hit __attribute__((aligned(16)));
    float pull_dir[4] __attribute__((aligned(16)));
    float segment_vec[4] __attribute__((aligned(16)));
    float blended_segment[4] __attribute__((aligned(16)));
    float link_step[4] __attribute__((aligned(16)));
    float spiral_offset[4] __attribute__((aligned(16)));
    Moby *held_targets[128];
    float scratch[4] __attribute__((aligned(16)));
    union {
        float q[16];
        struct { HitInfo r; } b;
        struct { float pad[4]; HitInfo r; } a;
    } bolt_work __attribute__((aligned(16)));
    float jittered_deltas[5][4] __attribute__((aligned(16)));
    Moby *best = 0, *second = 0;
    int line_hit, held_count;
    float bestScore = 0.0f, secondScore = 0.0f;
    float len;
    float angle0, angle1;
    int held_index;
    Moby *target;
    int target_index;
    float dist, heading_diff, facing_diff, forward_dot, flat_length, score, proj, heading_score, distance_score;
    float first_target_dist;
    TargetInfo *info_a;
    TargetInfo *info_b;
    Moby *target_a, *target_b;
    float length, blend;
    float amp, height, angle, old, cd;
    int fa2;
    Moby *hit_moby;
    TargetInfo *hit_info;
    float *tv, axis_dot_a;
    TargetInfo *lock_info_a;
    int hit_delay_a;
    float axis_dot_b;
    TargetInfo *lock_info_b;
    int hit_delay_b;
    float bolt_length, bend_angle, bend_sign;
    int bolt_point, jitter_point;
    float *point_delta;
    int spin;
    float glow_size, cd2;
    Vec4 *prev;
    float proj2, view_length;
    /* Declared here, not in its block: k's pseudo number sets the bucket of k + 1 in the
       gcse hash, which orders the spill slots at 0x394 and 0x398. */
    short fade;
    int k;

    g_tether_height_phase_l15 = FastAddRotations(g_tether_height_phase_l15, g_tether_l15_wave_a_speed);
    g_tether_angle_phase_l15 = fast_subtract_rotations(g_tether_angle_phase_l15, g_tether_l15_spiral_speed);
    g_tether_wave_phase_l15 = FastAddRotations(g_tether_wave_phase_l15, g_tether_l15_wave_b_speed);

    if (tether->first_target == 0 || (locked && tether->second_target == 0)) {
        if (tether->second_target != 0) {
            tether->first_target = tether->second_target;
            tether->u.s.first_frames = tether->u.s.second_frames;
            tether->second_target = 0;
            tether->u.s.second_frames = 0;
        } else {
            target_index = 0;
            for (target = g_target_list_l15[0]; target != 0; target = g_target_list_l15[++target_index]) {
                if (target != tether->first_target && target != tether->second_target) {
                    if (target != 0 && target->pclass != 0 && target->pclass->type == 5) {
                        if (target->state != MOBY_FREE) {
                        if (target->state != MOBY_DELETED) {
                            if (moby_get_target_info(target) != 0) {
                                FastVecSub(aim_point_a, target->position, tether);
                                if (g_spherical_world_l15 != 0) {
                                    proj = FastVecDot(aim_point_a, g_hero.moby->rot_rows[2]);
                                    FastVecScale(aim_point_b, g_hero.moby->rot_rows[2], proj);
                                    FastVecSub(work_vec, aim_point_a, aim_point_b);
                                    dist = FastVecLength(work_vec);
                                } else {
                                    dist = vec_length_xy(aim_point_a);
                                }
                                if (!(g_tether_reach_l15 < dist)) {
                                    heading_diff = FastDiffRots(g_camera_l15.rot[2], fast_arc_tan(target->position[0] - g_camera_l15.pos[0], target->position[1] - g_camera_l15.pos[1]));
                                    if (!(g_tether_angle_limit_b < heading_diff)) {
                                        /* Dead on every path, but retail keeps it: the zero is reused by the
                                           `flat_length` test below ($f21, c.eq.s). */
                                        facing_diff = 0.0f;
                                        if (g_spherical_world_l15 != 0) {
                                            FastVecSub(aim_point_b, target->position, g_hero.motion.pos);
                                            proj2 = FastVecDot(aim_point_b, g_hero.moby->rot_rows[2]);
                                            FastVecScale(work_vec, g_hero.moby->rot_rows[2], proj2);
                                            FastVecSub(aim_point_b, aim_point_b, work_vec);
                                            forward_dot = FastVecDot(aim_point_b, g_hero.moby->rot_rows);
                                            flat_length = FastVecLength(aim_point_b);
                                            if (flat_length == 0.0f)
                                                continue;
                                            facing_diff = (PI / 2) - FastArcSin(forward_dot / flat_length);
                                        } else {
                                            facing_diff = FastDiffRots(fast_arc_tan(target->position[0] - g_hero.motion.pos[0], target->position[1] - g_hero.motion.pos[1]), g_hero.motion.rot[2]);
                                        }
                                            if (!(g_tether_angle_limit_a < facing_diff)) {
                                                heading_score = (g_tether_angle_limit_b - heading_diff) / g_tether_angle_limit_b;
                                                distance_score = (g_tether_reach_l15 - dist) / g_tether_reach_l15;
                                                score = heading_score * g_tether_l15_score_weight + distance_score;
                                                if (bestScore < score) {
                                                    secondScore = bestScore;
                                                    bestScore = score;
                                                    second = best;
                                                    best = target;
                                                } else if (secondScore < score) {
                                                    second = target;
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
            if (fast_dec_word_timer(&g_tether_beam_cooldown_l15) != 0)
                g_tether_beam_cooldown_l15 = 0xA;
        }
    }
    if (second != 0 && locked) {
        first_target_dist = fast_vec_dist(tether, best->position);
        if (first_target_dist < g_tether_reach_l15 && first_target_dist + fast_vec_dist(best->position, second->position) < g_tether_reach_l15) {
            tether->u.s.second_frames = 0;
            tether->second_target = second;
        }
    }
    len = 0.0f;
    if (tether->first_target != 0) {
        info_a = moby_get_target_info(tether->first_target);
        target_a = tether->first_target;
        qcopy(aim_point_a, target_a->position);
        FastVecScale(aim_point_b, target_a->rot_rows[2], info_a->aim_height);
        FastVecAdd(aim_point_a, aim_point_a, aim_point_b);
        len = fast_vec_dist(tether, aim_point_a);
        reach = len * 0.05f;
    }
    if (tether->second_target != 0) {
        info_b = moby_get_target_info(tether->second_target);
        target_b = tether->second_target;
        qcopy(aim_point_b, target_b->position);
        FastVecScale(work_vec, target_b->rot_rows[2], info_b->aim_height);
        FastVecAdd(aim_point_b, aim_point_b, work_vec);
        reach = (fast_vec_dist(aim_point_a, aim_point_b) + len) * 0.05f;
    }
    if (locked)
        g_beam_halo_color_l15 = 0x207F20;
    else
        g_beam_halo_color_l15 = 0x7F2020;
    vec_clear_128(work_vec);
    make_hit_descriptor(&rope_hit, moby, 0x210000, work_vec, (&g_weapon_table_l15[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
    rope_hit.kind = 5;
    rope_hit.strength = 1;
    rope_hit.source_class = (unsigned short)moby->oclass;
    tether->point_count = 0x14;
    coll_process_hit(tether, 0.3f, 0x10, g_hero.moby, &rope_hit);
    FastVecSub(pull_dir, tether->end, tether);
    vec_scale_to_length(pull_dir, pull_dir, 1.0f);
    if (tether->first_target != 0 || tether->second_target != 0) {
        FastVecCross(segment_vec, pull_dir, g_hero.gravity_dir);
        math_apply_axis_rotation_to_quat(pull_dir, pull_dir, segment_vec, DEG(10));
    }
    line_hit = 0;
    FastVecScale(link_step, pull_dir, reach);
    held_count = 0;
    /* These named pointers, and the short locals below, are live but also steer: each adds
       insns that exist at gcse and die later (asm operands keep the copy; the sign extension
       dies at combine). gcse's hash needs 677 buckets, max_cuid >= 1352, for retail's spill
       slots. See F4 in docs/contributing/matching-blockers.md. */
    {
        float *anchor = tether->start;
        qcopy(g_tether_chain_positions_l15[0], anchor);
    }
    {
        float *anchor = tether->start;
        qcopy(g_tether_chain_positions_l15[1], anchor);
    }
    {
    int i;
    for (i = 1; i < 20; i++) {
        amp = g_tether_l15_wave_amp_start + (g_tether_l15_wave_amp_end - g_tether_l15_wave_amp_start) * (IntToFloat(i) * 0.05f);
        height = amp * FastSin(math_wrap_angle_to_pi(g_tether_height_phase_l15 + (float)i * g_tether_wave_a_spacing));
        height += math_random_signed_float_range(g_tether_l15_jitter_min, g_tether_l15_jitter_max);
        old = g_tether_chain_heights_l15[i];
        g_tether_chain_heights_l15[i] = height;
        g_tether_chain_positions_l15[0][i].f[2] = g_tether_chain_positions_l15[0][i].f[2] - old;
        vec_transform_or_copy(&g_tether_chain_positions_l15[0][i], &g_tether_chain_positions_l15[0][i]);
        FastVecSub(segment_vec, &g_tether_chain_positions_l15[0][i], g_tether_chain_steps_l15[i]);
        lerp_vector(blended_segment, segment_vec, link_step, 0.85f);
        {
            float cm = FastVecLength(blended_segment);
            if (cm == 0.0f) {
                prev = &g_tether_chain_positions_l15[0][i - 1];
                qcopy(&g_tether_chain_positions_l15[0][i], prev);
            } else {
                FastVecScale(blended_segment, blended_segment, reach / cm);
                FastVecAdd(&g_tether_chain_positions_l15[0][i], g_tether_chain_steps_l15[i], blended_segment);
                qcopy(link_step, blended_segment);
            }
        }
        g_tether_chain_positions_l15[0][i].f[2] = g_tether_chain_positions_l15[0][i].f[2] + height;
        FastVecSub(segment_vec, &g_tether_chain_positions_l15[0][i], g_tether_chain_steps_l15[i]);
        if (tether->first_target != 0) {
            if (!locked || tether->second_target == 0) {
                FastVecSub(scratch, aim_point_a, &g_tether_chain_positions_l15[0][i]);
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
                    lerp_vector(link_step, link_step, scratch, blend);
                }
            } else {
                if (i >= 10)
                    FastVecSub(scratch, aim_point_b, &g_tether_chain_positions_l15[0][i]);
                else
                    FastVecSub(scratch, aim_point_a, &g_tether_chain_positions_l15[0][i]);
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
                    lerp_vector(link_step, link_step, scratch, blend);
                }
            }
        }
        if (i < 10) {
            angle = math_wrap_angle_to_pi(g_tether_angle_phase_l15 + (float)i * g_tether_l15_spiral_spacing);
            amp = g_tether_wave_b_amp * FastSin(math_wrap_angle_to_pi(g_tether_wave_phase_l15 + (float)i * g_tether_wave_b_spacing));
            qcopy(&g_tether_chain_positions_l15[1][i], &g_tether_chain_positions_l15[0][i]);
            height = amp * FastSin(angle) + math_random_signed_float_range(0.0f, 0.1f);
            g_tether_chain_mirror_heights_l15[i] = height;
            g_tether_chain_positions_l15[1][i].f[2] = g_tether_chain_positions_l15[1][i].f[2] + height;
            {
                float bearing = FastAddRotations(fast_arc_tan(segment_vec[0], segment_vec[1]), DEG(90));
                {
                    float radial = g_tether_l15_radial_scale * FastCos(angle);
                    spiral_offset[0] = FastCos(bearing) * radial;
                    spiral_offset[1] = FastSin(bearing) * radial;
                    spiral_offset[2] = 0.0f;
                    qcopy_nc(&g_tether_chain_offsets_l15[i], spiral_offset);
                }
            }
            FastVecAdd(&g_tether_chain_positions_l15[1][i], &g_tether_chain_positions_l15[1][i], spiral_offset);
        } else {
            fa2 = 0x15 - i;
            qcopy(&g_tether_chain_positions_l15[1][i], &g_tether_chain_positions_l15[0][i]);
            g_tether_chain_positions_l15[1][i].f[2] = g_tether_chain_positions_l15[1][i].f[2] + g_tether_chain_mirror_heights_l15[fa2];
            FastVecAdd(&g_tether_chain_positions_l15[1][i], &g_tether_chain_positions_l15[1][i], &g_tether_chain_offsets_l15[fa2]);
            qcopy(spiral_offset, &g_tether_chain_offsets_l15[i]);
        }
        if (i >= 2 && (i == 0x13 || !(i & 1))) {
            FastVecSub(work_vec, &g_tether_chain_positions_l15[0][i], g_camera_l15.pos);
            if (g_spherical_world_l15 != 0) {
                float cpj = FastVecDot(work_vec, g_hero.moby->rot_rows[2]);
                {
                    char *ax = g_hero.moby->rot_rows[2];
                    FastVecScale(scratch, ax, cpj);
                    FastVecSub(work_vec, work_vec, scratch);
                }
            } else {
                work_vec[2] = 0;
            }
            view_length = FastVecLength(work_vec);
            if (view_length == 0.0f)
                work_vec[2] = 1.0f;
            else
                FastVecScale(work_vec, work_vec, 1.0f / view_length);
            work_vec[3] = HIT_PUSH_MARK;
            qcopy(&rope_hit, work_vec);
            line_hit = CollLine(g_tether_collision_start_table[i], &g_tether_chain_positions_l15[0][i], 0x10, moby, 0);
            if (line_hit != 0) {
                hit_moby = (Moby *)g_collision_hit_l15.moby;
                if (hit_moby != 0) {
                    hit_info = moby_get_target_info(hit_moby);
                    if ((float *)hit_info == 0) {
                        QueueMobyImpact(hit_moby, &rope_hit);
                    } else if (hit_moby->pclass == 0 || hit_moby->pclass->type != 5) {
                        QueueMobyImpact(hit_moby, &rope_hit);
                    } else {
                        line_hit = 0;
                        held_targets[held_count++] = hit_moby;
                        hit_moby->collision = 0;
                    }
                }
                if (line_hit != 0) {
                    qcopy(&g_tether_chain_positions_l15[0][i], g_collision_hit_l15.point.f);
                    {
                        short last = i;
                        tether->point_count = last;
                    }
                    qcopy(tether->end, g_collision_hit_l15.point.f);
                    if ((Moby *)g_collision_hit_l15.moby == 0) {
                        tether->first_target = 0;
                        tether->u.s.first_frames = 0;
                    }
                    break;
                }
            }
        }
    }
    }
    /* Targets the rope passed through had f98 cleared during the line tests; restore it from
       their class. */
    for (held_index = 0; held_index < held_count; held_index++)
        held_targets[held_index]->collision = held_targets[held_index]->pclass->collision;
    if (line_hit == 0)
        qcopy(tether->end, &g_tether_l15_end_point);
    if (tether->first_target != 0 && (tether->u.q & 0x0000FFFF0000FFFFUL) == 0) {
        tv = bolt_work.q;
        FastVecSub(scratch, tether->first_target->position, g_camera_l15.pos);
        if (g_spherical_world_l15 != 0) {
            axis_dot_a = FastVecDot(scratch, g_hero.moby->rot_rows[2]);
            FastVecScale(tv, g_hero.moby->rot_rows[2], axis_dot_a);
            FastVecSub(scratch, scratch, tv);
        } else {
            scratch[2] = 0;
        }
        vec_scale_to_length(scratch, scratch, 1.0f);
        scratch[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&bolt_work.a.r, moby, 0x210000, scratch, (&g_weapon_table_l15[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        bolt_work.a.r.kind = 5;
        bolt_work.a.r.strength = 3;
        bolt_work.a.r.source_class = (unsigned short)moby->oclass;
        hit_delay_a = 5;
        QueueMobyImpact(tether->first_target, &bolt_work.a.r);
        lock_info_a = moby_get_target_info(tether->first_target);
        if ((float *)lock_info_a != 0) {
            if (lock_info_a->max_health == 1)
                hit_delay_a = 1;
        }
        {
            short result = hit_delay_a;
            tether->u.s.unk_44 = result;
        }
    }
    if (tether->second_target != 0 && (tether->u.q & 0xFFFF0000FFFF0000UL) == 0) {
        FastVecSub(scratch, tether->second_target->position, g_camera_l15.pos);
        if (g_spherical_world_l15 != 0) {
            axis_dot_b = FastVecDot(scratch, g_hero.moby->rot_rows[2]);
            FastVecScale(bolt_work.q, g_hero.moby->rot_rows[2], axis_dot_b);
            FastVecSub(scratch, scratch, bolt_work.q);
        } else {
            scratch[2] = 0;
        }
        vec_scale_to_length(scratch, scratch, 1.0f);
        scratch[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&bolt_work.b.r, moby, 0x210000, scratch, (&g_weapon_table_l15[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        bolt_work.b.r.kind = 5;
        bolt_work.b.r.strength = 3;
        bolt_work.b.r.source_class = (unsigned short)moby->oclass;
        hit_delay_b = 5;
        QueueMobyImpact(tether->second_target, &bolt_work.b.r);
        lock_info_b = moby_get_target_info(tether->second_target);
        if ((float *)lock_info_b != 0) {
            if (lock_info_b->max_health == 1)
                hit_delay_b = 1;
        }
        {
            short result = hit_delay_b;
            tether->u.s.unk_46 = result;
        }
    }
    /* Four five-point lightning bolts: two start at the hand, two at the rope's end. */
    for (k = 0; k < 4; k++) {
        if (k < 2) {
            {
                float *from = tether->start;
                qcopy(bolt_work.q, from);
            }
            bolt_length = 0.4f;
        } else {
            qcopy(bolt_work.q, tether->end);
            bolt_length = 0.5f;
        }
        if (FastDecTimer(&g_tether_slot_timers_l15[k]) != 0) {
            g_tether_slot_timers_l15[k] = g_tether_reset_times_l15[k];
            g_tether_l15_fade_table[k] = 0;
            angle0 = math_random_signed_float_range(DEG(30), DEG(60));
            angle1 = math_random_float_range(-DEG(60), DEG(10));
            FastVecScale(scratch, pull_dir, bolt_length);
            math_apply_axis_rotation_to_quat(scratch, scratch, g_hero.basis[1], angle1);
            math_apply_axis_rotation_to_quat(scratch, scratch, g_hero.basis[2], angle0);
            qcopy(g_tether_l15_node_table[k].points, bolt_work.q);
            bend_sign = 1.0f;
            FastVecAdd(&g_tether_l15_node_table[k].points[1], bolt_work.q, scratch);
            for (bolt_point = 2; bolt_point < 5; bolt_point++) {
                FastVecSub(bolt_work.q + 4, &g_tether_header_table[k].points[bolt_point - 1], g_camera_l15.pos);
                bend_angle = math_random_float_range(DEG(10), DEG(55)) * bend_sign;
                bend_sign = -bend_sign;
                math_apply_axis_rotation_to_quat(scratch, scratch, bolt_work.q + 4, bend_angle);
                FastVecAdd(g_tether_l15_node_table[k].points + bolt_point, &g_tether_header_table[k].points[bolt_point - 1], scratch);
            }
        } else {
            for (jitter_point = 1; jitter_point < 5; jitter_point++) {
                point_delta = jittered_deltas[jitter_point];
                FastVecSub(point_delta, g_tether_l15_node_table[k].points + jitter_point, &g_tether_header_table[k].points[jitter_point - 1]);
                point_delta[0] = point_delta[0] + math_random_signed_float_range(0.0f, 0.1f);
                point_delta[1] = point_delta[1] + math_random_signed_float_range(0.0f, 0.1f);
                point_delta[2] = point_delta[2] + math_random_signed_float_range(0.0f, 0.1f);
            }
            qcopy(g_tether_l15_node_table[k].points, bolt_work.q);
            for (jitter_point = 1; jitter_point < 5; jitter_point++)
                FastVecAdd(g_tether_l15_node_table[k].points + jitter_point, &g_tether_header_table[k].points[jitter_point - 1], jittered_deltas[jitter_point]);
            {
                int x = g_tether_x_offsets_l15[k];
                int y = g_tether_slot_timers_l15[k];
                if (x < y)
                    x = y - x;
                else
                    x = x - y;
                bend_angle = IntToFloat(x);
                bend_angle = bend_angle / IntToFloat(0xF);
            }
            {
                fade = FloatToInt((1.0f - bend_angle) * 32.0f);
                g_tether_l15_fade_table[k] = fade;
            }
        }
    }
    {
        angle0 = math_random_signed_float_range(DEG(30), DEG(60));
        angle1 = math_random_float_range(-DEG(30), DEG(60));
        FastVecScale(scratch, pull_dir, g_tether_pull_scale);
        math_apply_axis_rotation_to_quat(scratch, scratch, g_hero.basis[1], angle1);
        math_apply_axis_rotation_to_quat(scratch, scratch, g_hero.basis[2], angle0);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        glow_size = math_random_float_range(0.2f, 0.6f);
        part_spawn_ground_effect(tether, 0xF, glow_size * 0.3f, glow_size, g_beam_halo_color_l15 | 0x7F000000, 0, spin, scratch, 0.0f, 1);
        spin = -spin;
        part_spawn_ground_effect(tether, 0xF, glow_size * 0.15f, glow_size * 0.5f, 0x307F7F7F, 0, spin, scratch, 0.0f, 1);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        glow_size = math_random_float_range(0.15f, 3.0f);
        part_spawn_ground_effect(tether->end, 0xC, glow_size * 0.1f, glow_size, g_beam_halo_color_l15 | 0x7F000000, 0, spin, &g_zero_vector_l15, 0.0f, 1);
    }
}

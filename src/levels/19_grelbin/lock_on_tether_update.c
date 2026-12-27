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

extern WeaponRow g_weapon_table_l19[];
extern int g_spherical_world_l19;
extern Vec4 g_zero_vector_l19 MACRO_ADDR;
extern int g_tether_beam_cooldown_l19;
extern short g_tether_slot_timers_l19[] MACRO_ADDR;
extern short g_lock_tether_fades[] MACRO_ADDR;
extern short g_tether_reset_times_l19[] MACRO_ADDR;
extern short g_tether_x_offsets_l19[] MACRO_ADDR;
extern CameraSystem g_camera_l19;
extern CollisionHit g_collision_hit_l19;
extern Moby *g_target_list_l19[];
extern float g_tether_segment_starts_l19[][4], g_tether_chain_steps_l19[][4];
extern Vec4 g_tether_chain_positions_l19[2][20];
extern VecQuad g_tether_end_vec_l19;
extern float g_tether_chain_heights_l19[];
extern Vec4 g_tether_chain_offsets_l19[];
extern float g_tether_chain_mirror_heights_l19[];
extern TetherBoltBefore g_tether_spark_headers[];
extern TetherBolt g_tether_spark_nodes_l19[];

extern float g_tether_reach_l19 __attribute__((sda));
extern float g_tether_score_limit_l19 __attribute__((sda));
extern float g_tether_angle_limit_l19 __attribute__((sda));
extern float g_tether_wave_spacing_l19 __attribute__((sda));
extern float g_tether_amp_start_l19 __attribute__((sda));
extern float g_tether_amp_end_l19 __attribute__((sda));
extern float g_tether_height_phase_l19 __attribute__((sda));
extern float g_tether_wave_speed_l19 __attribute__((sda));
extern float g_tether_angle_phase_l19 __attribute__((sda));
extern float g_tether_twist_speed_l19 __attribute__((sda));
extern float g_tether_twist_spacing_l19 __attribute__((sda));
extern float g_tether_second_amp_l19 __attribute__((sda));
extern float g_tether_radial_scale_l19 __attribute__((sda));
extern float g_tether_wave_phase_l19 __attribute__((sda));
extern float g_tether_second_speed_l19 __attribute__((sda));
extern float g_tether_second_spacing_l19 __attribute__((sda));
extern float g_tether_jitter_min_l19 __attribute__((sda));
extern float g_tether_jitter_max_l19 __attribute__((sda));
extern float g_tether_direction_scale_l19 __attribute__((sda));
extern float g_tether_score_weight_l19 __attribute__((sda));
extern int g_beam_halo_color_l19 __attribute__((sda));

extern int coll_process_hit(void *, float, int, char *, void *);
extern char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, float, int);

/* Updates the lock-on tether: a rope of twenty points from the player's hand to up to two locked targets, with its sparks and glow spots. */
void lock_on_tether_update_l19(Moby *self)
{
    int locked = (&g_weapon_table_l19[g_item_slot_to_record[ITEM_TESLA_CLAW]])->level != 0;
    float reach = g_tether_reach_l19 * 0.05f;
    LockOnTetherVars *tether = self->pvars;
    float target_vec_a[4] __attribute__((aligned(16)));
    float target_vec_b[4] __attribute__((aligned(16)));
    float temp_vec[4] __attribute__((aligned(16)));
    HitInfo segment_hit __attribute__((aligned(16)));
    float direction[4] __attribute__((aligned(16)));
    float segment_offset[4] __attribute__((aligned(16)));
    float pull_vec[4] __attribute__((aligned(16)));
    float pull_dir[4] __attribute__((aligned(16)));
    float wobble[4] __attribute__((aligned(16)));
    Moby *pass_through_mobies[128];
    float scratch[4] __attribute__((aligned(16)));
    union {
        float q[16];
        struct { HitInfo r; } b;
        struct { float pad[4]; HitInfo r; } a;
    } hit_buf __attribute__((aligned(16)));
    float spark_offsets[5][4] __attribute__((aligned(16)));
    Moby *best = 0, *second = 0;
    int hit_something, pass_through_count;
    float bestScore = 0.0f, secondScore = 0.0f;
    float dist_to_target_a;
    float angle0, angle1;
    int n;
    Moby *candidate;
    int list_index;
    float dist, heading_diff, facing_diff, forward_dot, planar_length, score, up_projection, heading_score, distance_score;
    float dist_to_first;
    TargetInfo *pvars_a;
    TargetInfo *pvars_b;
    Moby *target_a, *target_b;
    float length, blend;
    float amp, height, angle, old, cd;
    int mirror_index;
    Moby *hit_moby;
    TargetInfo *hit_pvars;
    float *axis_part, up_projection_a;
    TargetInfo *info_a;
    int hit_delay_a;
    float up_projection_b;
    TargetInfo *info_b;
    int hit_delay_b;
    float ksize, kf, side_sign;
    int j1, j2;
    float *spark_offset;
    int spin;
    float spark_size, cd2;
    Vec4 *prev;
    float candidate_up_projection, planar_dist;
    /* Declared here, not in its block: k's pseudo number sets the bucket of k + 1 in the
       gcse hash, which orders the spill slots at 0x394 and 0x398. */
    short fade;
    int k;

    g_tether_height_phase_l19 = FastAddRotations(g_tether_height_phase_l19, g_tether_wave_speed_l19);
    g_tether_angle_phase_l19 = fast_subtract_rotations(g_tether_angle_phase_l19, g_tether_twist_speed_l19);
    g_tether_wave_phase_l19 = FastAddRotations(g_tether_wave_phase_l19, g_tether_second_speed_l19);

    if (tether->first_target == 0 || (locked && tether->second_target == 0)) {
        if (tether->second_target != 0) {
            tether->first_target = tether->second_target;
            tether->u.s.first_frames = tether->u.s.second_frames;
            tether->second_target = 0;
            tether->u.s.second_frames = 0;
        } else {
            /* No target held: score every moby of class id 5 and keep the two best. The target
               vectors serve as scratch here. */
            list_index = 0;
            for (candidate = g_target_list_l19[0]; candidate != 0; candidate = g_target_list_l19[++list_index]) {
                if (candidate != tether->first_target && candidate != tether->second_target) {
                    if (candidate != 0 && candidate->pclass != 0 && candidate->pclass->type == 5) {
                        if (candidate->state != MOBY_FREE) {
                        if (candidate->state != MOBY_DELETED) {
                            if (moby_get_target_info(candidate) != 0) {
                                FastVecSub(target_vec_a, candidate->position, tether);
                                if (g_spherical_world_l19 != 0) {
                                    up_projection = FastVecDot(target_vec_a, g_hero.moby->rot_rows[2]);
                                    FastVecScale(target_vec_b, g_hero.moby->rot_rows[2], up_projection);
                                    FastVecSub(temp_vec, target_vec_a, target_vec_b);
                                    dist = FastVecLength(temp_vec);
                                } else {
                                    dist = vec_length_xy(target_vec_a);
                                }
                                if (!(g_tether_reach_l19 < dist)) {
                                    heading_diff = FastDiffRots(g_camera_l19.rot[2], fast_arc_tan(candidate->position[0] - g_camera_l19.pos[0], candidate->position[1] - g_camera_l19.pos[1]));
                                    if (!(g_tether_angle_limit_l19 < heading_diff)) {
                                        /* Dead on every path, but retail keeps it: the zero is reused by the
                                           `planar_length` test below ($f21, c.eq.s). */
                                        facing_diff = 0.0f;
                                        if (g_spherical_world_l19 != 0) {
                                            FastVecSub(target_vec_b, candidate->position, g_hero.motion.pos);
                                            candidate_up_projection = FastVecDot(target_vec_b, g_hero.moby->rot_rows[2]);
                                            FastVecScale(temp_vec, g_hero.moby->rot_rows[2], candidate_up_projection);
                                            FastVecSub(target_vec_b, target_vec_b, temp_vec);
                                            forward_dot = FastVecDot(target_vec_b, g_hero.moby->rot_rows);
                                            planar_length = FastVecLength(target_vec_b);
                                            if (planar_length == 0.0f)
                                                continue;
                                            facing_diff = (PI / 2) - FastArcSin(forward_dot / planar_length);
                                        } else {
                                            facing_diff = FastDiffRots(fast_arc_tan(candidate->position[0] - g_hero.motion.pos[0], candidate->position[1] - g_hero.motion.pos[1]), g_hero.motion.rot[2]);
                                        }
                                            if (!(g_tether_score_limit_l19 < facing_diff)) {
                                                heading_score = (g_tether_angle_limit_l19 - heading_diff) / g_tether_angle_limit_l19;
                                                distance_score = (g_tether_reach_l19 - dist) / g_tether_reach_l19;
                                                score = heading_score * g_tether_score_weight_l19 + distance_score;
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
            if (fast_dec_word_timer(&g_tether_beam_cooldown_l19) != 0)
                g_tether_beam_cooldown_l19 = 0xA;
        }
    }
    if (second != 0 && locked) {
        dist_to_first = fast_vec_dist(tether, best->position);
        if (dist_to_first < g_tether_reach_l19 && dist_to_first + fast_vec_dist(best->position, second->position) < g_tether_reach_l19) {
            tether->u.s.second_frames = 0;
            tether->second_target = second;
        }
    }
    dist_to_target_a = 0.0f;
    if (tether->first_target != 0) {
        pvars_a = moby_get_target_info(tether->first_target);
        target_a = tether->first_target;
        qcopy(target_vec_a, target_a->position);
        FastVecScale(target_vec_b, target_a->rot_rows[2], pvars_a->aim_height);
        FastVecAdd(target_vec_a, target_vec_a, target_vec_b);
        dist_to_target_a = fast_vec_dist(tether, target_vec_a);
        reach = dist_to_target_a * 0.05f;
    }
    if (tether->second_target != 0) {
        pvars_b = moby_get_target_info(tether->second_target);
        target_b = tether->second_target;
        qcopy(target_vec_b, target_b->position);
        FastVecScale(temp_vec, target_b->rot_rows[2], pvars_b->aim_height);
        FastVecAdd(target_vec_b, target_vec_b, temp_vec);
        reach = (fast_vec_dist(target_vec_a, target_vec_b) + dist_to_target_a) * 0.05f;
    }
    if (locked)
        g_beam_halo_color_l19 = 0x207F20;
    else
        g_beam_halo_color_l19 = 0x7F2020;
    vec_clear_128(temp_vec);
    make_hit_descriptor(&segment_hit, self, 0x210000, temp_vec, (&g_weapon_table_l19[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
    segment_hit.kind = 5;
    segment_hit.strength = 1;
    segment_hit.source_class = (unsigned short)self->oclass;
    tether->point_count = 0x14;
    coll_process_hit(tether, 0.3f, 0x10, g_hero.moby, &segment_hit);
    FastVecSub(direction, tether->end, tether);
    vec_scale_to_length(direction, direction, 1.0f);
    if (tether->first_target != 0 || tether->second_target != 0) {
        FastVecCross(segment_offset, direction, g_hero.gravity_dir);
        math_apply_axis_rotation_to_quat(direction, direction, segment_offset, DEG(10));
    }
    hit_something = 0;
    FastVecScale(pull_dir, direction, reach);
    pass_through_count = 0;
    /* These named pointers, and the short locals below, are live but also steer: each adds
       insns that exist at gcse and die later (asm operands keep the copy; the sign extension
       dies at combine). gcse's hash needs 677 buckets, max_cuid >= 1352, for retail's spill
       slots. See F4 in docs/contributing/matching-blockers.md. */
    {
        float *anchor = tether->start;
        qcopy(g_tether_chain_positions_l19[0], anchor);
    }
    {
        float *anchor = tether->start;
        qcopy(g_tether_chain_positions_l19[1], anchor);
    }
    {
    int i;
    for (i = 1; i < 20; i++) {
        amp = g_tether_amp_start_l19 + (g_tether_amp_end_l19 - g_tether_amp_start_l19) * (IntToFloat(i) * 0.05f);
        height = amp * FastSin(math_wrap_angle_to_pi(g_tether_height_phase_l19 + (float)i * g_tether_wave_spacing_l19));
        height += math_random_signed_float_range(g_tether_jitter_min_l19, g_tether_jitter_max_l19);
        old = g_tether_chain_heights_l19[i];
        g_tether_chain_heights_l19[i] = height;
        g_tether_chain_positions_l19[0][i].f[2] = g_tether_chain_positions_l19[0][i].f[2] - old;
        vec_transform_or_copy(&g_tether_chain_positions_l19[0][i], &g_tether_chain_positions_l19[0][i]);
        FastVecSub(segment_offset, &g_tether_chain_positions_l19[0][i], g_tether_chain_steps_l19[i]);
        lerp_vector(pull_vec, segment_offset, pull_dir, 0.85f);
        {
            float cm = FastVecLength(pull_vec);
            if (cm == 0.0f) {
                prev = &g_tether_chain_positions_l19[0][i - 1];
                qcopy(&g_tether_chain_positions_l19[0][i], prev);
            } else {
                FastVecScale(pull_vec, pull_vec, reach / cm);
                FastVecAdd(&g_tether_chain_positions_l19[0][i], g_tether_chain_steps_l19[i], pull_vec);
                qcopy(pull_dir, pull_vec);
            }
        }
        g_tether_chain_positions_l19[0][i].f[2] = g_tether_chain_positions_l19[0][i].f[2] + height;
        FastVecSub(segment_offset, &g_tether_chain_positions_l19[0][i], g_tether_chain_steps_l19[i]);
        if (tether->first_target != 0) {
            if (!locked || tether->second_target == 0) {
                FastVecSub(scratch, target_vec_a, &g_tether_chain_positions_l19[0][i]);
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
                    lerp_vector(pull_dir, pull_dir, scratch, blend);
                }
            } else {
                if (i >= 10)
                    FastVecSub(scratch, target_vec_b, &g_tether_chain_positions_l19[0][i]);
                else
                    FastVecSub(scratch, target_vec_a, &g_tether_chain_positions_l19[0][i]);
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
                    lerp_vector(pull_dir, pull_dir, scratch, blend);
                }
            }
        }
        if (i < 10) {
            angle = math_wrap_angle_to_pi(g_tether_angle_phase_l19 + (float)i * g_tether_twist_spacing_l19);
            amp = g_tether_second_amp_l19 * FastSin(math_wrap_angle_to_pi(g_tether_wave_phase_l19 + (float)i * g_tether_second_spacing_l19));
            qcopy(&g_tether_chain_positions_l19[1][i], &g_tether_chain_positions_l19[0][i]);
            height = amp * FastSin(angle) + math_random_signed_float_range(0.0f, 0.1f);
            g_tether_chain_mirror_heights_l19[i] = height;
            g_tether_chain_positions_l19[1][i].f[2] = g_tether_chain_positions_l19[1][i].f[2] + height;
            {
                float bearing = FastAddRotations(fast_arc_tan(segment_offset[0], segment_offset[1]), DEG(90));
                {
                    float radial = g_tether_radial_scale_l19 * FastCos(angle);
                    wobble[0] = FastCos(bearing) * radial;
                    wobble[1] = FastSin(bearing) * radial;
                    wobble[2] = 0.0f;
                    qcopy_nc(&g_tether_chain_offsets_l19[i], wobble);
                }
            }
            FastVecAdd(&g_tether_chain_positions_l19[1][i], &g_tether_chain_positions_l19[1][i], wobble);
        } else {
            mirror_index = 0x15 - i;
            qcopy(&g_tether_chain_positions_l19[1][i], &g_tether_chain_positions_l19[0][i]);
            g_tether_chain_positions_l19[1][i].f[2] = g_tether_chain_positions_l19[1][i].f[2] + g_tether_chain_mirror_heights_l19[mirror_index];
            FastVecAdd(&g_tether_chain_positions_l19[1][i], &g_tether_chain_positions_l19[1][i], &g_tether_chain_offsets_l19[mirror_index]);
            qcopy(wobble, &g_tether_chain_offsets_l19[i]);
        }
        if (i >= 2 && (i == 0x13 || !(i & 1))) {
            FastVecSub(temp_vec, &g_tether_chain_positions_l19[0][i], g_camera_l19.pos);
            if (g_spherical_world_l19 != 0) {
                float cpj = FastVecDot(temp_vec, g_hero.moby->rot_rows[2]);
                {
                    char *ax = g_hero.moby->rot_rows[2];
                    FastVecScale(scratch, ax, cpj);
                    FastVecSub(temp_vec, temp_vec, scratch);
                }
            } else {
                temp_vec[2] = 0;
            }
            planar_dist = FastVecLength(temp_vec);
            if (planar_dist == 0.0f)
                temp_vec[2] = 1.0f;
            else
                FastVecScale(temp_vec, temp_vec, 1.0f / planar_dist);
            temp_vec[3] = HIT_PUSH_MARK;
            qcopy(&segment_hit, temp_vec);
            hit_something = CollLine(g_tether_segment_starts_l19[i], &g_tether_chain_positions_l19[0][i], 0x10, self, 0);
            if (hit_something != 0) {
                hit_moby = (Moby *)g_collision_hit_l19.moby;
                if (hit_moby != 0) {
                    hit_pvars = moby_get_target_info(hit_moby);
                    if ((float *)hit_pvars == 0) {
                        QueueMobyImpact(hit_moby, &segment_hit);
                    } else if (hit_moby->pclass == 0 || hit_moby->pclass->type != 5) {
                        QueueMobyImpact(hit_moby, &segment_hit);
                    } else {
                        hit_something = 0;
                        pass_through_mobies[pass_through_count++] = hit_moby;
                        hit_moby->collision = 0;
                    }
                }
                if (hit_something != 0) {
                    qcopy(&g_tether_chain_positions_l19[0][i], g_collision_hit_l19.point.f);
                    {
                        short last = i;
                        tether->point_count = last;
                    }
                    qcopy(tether->end, g_collision_hit_l19.point.f);
                    if ((Moby *)g_collision_hit_l19.moby == 0) {
                        tether->first_target = 0;
                        tether->u.s.first_frames = 0;
                    }
                    break;
                }
            }
        }
    }
    }
    /* Restore the word at 0x98, zeroed above so later segments' line checks pass these mobies. */
    for (n = 0; n < pass_through_count; n++)
        pass_through_mobies[n]->collision = pass_through_mobies[n]->pclass->collision;
    if (hit_something == 0)
        qcopy(tether->end, &g_tether_end_vec_l19);
    /* Sends a hit to the first target only while its halfwords at 0x40 and 0x44 are both zero;
       0x44 is then set to 5 or 1, probably a delay until the next hit. */
    if (tether->first_target != 0 && (tether->u.q & 0x0000FFFF0000FFFFUL) == 0) {
        axis_part = hit_buf.q;
        FastVecSub(scratch, tether->first_target->position, g_camera_l19.pos);
        if (g_spherical_world_l19 != 0) {
            up_projection_a = FastVecDot(scratch, g_hero.moby->rot_rows[2]);
            FastVecScale(axis_part, g_hero.moby->rot_rows[2], up_projection_a);
            FastVecSub(scratch, scratch, axis_part);
        } else {
            scratch[2] = 0;
        }
        vec_scale_to_length(scratch, scratch, 1.0f);
        scratch[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&hit_buf.a.r, self, 0x210000, scratch, (&g_weapon_table_l19[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        hit_buf.a.r.kind = 5;
        hit_buf.a.r.strength = 3;
        hit_buf.a.r.source_class = (unsigned short)self->oclass;
        hit_delay_a = 5;
        QueueMobyImpact(tether->first_target, &hit_buf.a.r);
        info_a = moby_get_target_info(tether->first_target);
        if ((float *)info_a != 0) {
            if (info_a->max_health == 1)
                hit_delay_a = 1;
        }
        {
            short result = hit_delay_a;
            tether->u.s.unk_44 = result;
        }
    }
    if (tether->second_target != 0 && (tether->u.q & 0xFFFF0000FFFF0000UL) == 0) {
        FastVecSub(scratch, tether->second_target->position, g_camera_l19.pos);
        if (g_spherical_world_l19 != 0) {
            up_projection_b = FastVecDot(scratch, g_hero.moby->rot_rows[2]);
            FastVecScale(hit_buf.q, g_hero.moby->rot_rows[2], up_projection_b);
            FastVecSub(scratch, scratch, hit_buf.q);
        } else {
            scratch[2] = 0;
        }
        vec_scale_to_length(scratch, scratch, 1.0f);
        scratch[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&hit_buf.b.r, self, 0x210000, scratch, (&g_weapon_table_l19[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        hit_buf.b.r.kind = 5;
        hit_buf.b.r.strength = 3;
        hit_buf.b.r.source_class = (unsigned short)self->oclass;
        hit_delay_b = 5;
        QueueMobyImpact(tether->second_target, &hit_buf.b.r);
        info_b = moby_get_target_info(tether->second_target);
        if ((float *)info_b != 0) {
            if (info_b->max_health == 1)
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
                float *from = tether->start;
                qcopy(hit_buf.q, from);
            }
            ksize = 0.4f;
        } else {
            qcopy(hit_buf.q, tether->end);
            ksize = 0.5f;
        }
        if (FastDecTimer(&g_tether_slot_timers_l19[k]) != 0) {
            g_tether_slot_timers_l19[k] = g_tether_reset_times_l19[k];
            g_lock_tether_fades[k] = 0;
            angle0 = math_random_signed_float_range(DEG(30), DEG(60));
            angle1 = math_random_float_range(-DEG(60), DEG(10));
            FastVecScale(scratch, direction, ksize);
            math_apply_axis_rotation_to_quat(scratch, scratch, g_hero.basis[1], angle1);
            math_apply_axis_rotation_to_quat(scratch, scratch, g_hero.basis[2], angle0);
            qcopy(g_tether_spark_nodes_l19[k].points, hit_buf.q);
            side_sign = 1.0f;
            FastVecAdd(&g_tether_spark_nodes_l19[k].points[1], hit_buf.q, scratch);
            for (j1 = 2; j1 < 5; j1++) {
                FastVecSub(hit_buf.q + 4, &g_tether_spark_headers[k].points[j1 - 1], g_camera_l19.pos);
                kf = math_random_float_range(DEG(10), DEG(55)) * side_sign;
                side_sign = -side_sign;
                math_apply_axis_rotation_to_quat(scratch, scratch, hit_buf.q + 4, kf);
                FastVecAdd(g_tether_spark_nodes_l19[k].points + j1, &g_tether_spark_headers[k].points[j1 - 1], scratch);
            }
        } else {
            for (j2 = 1; j2 < 5; j2++) {
                spark_offset = spark_offsets[j2];
                FastVecSub(spark_offset, g_tether_spark_nodes_l19[k].points + j2, &g_tether_spark_headers[k].points[j2 - 1]);
                spark_offset[0] = spark_offset[0] + math_random_signed_float_range(0.0f, 0.1f);
                spark_offset[1] = spark_offset[1] + math_random_signed_float_range(0.0f, 0.1f);
                spark_offset[2] = spark_offset[2] + math_random_signed_float_range(0.0f, 0.1f);
            }
            qcopy(g_tether_spark_nodes_l19[k].points, hit_buf.q);
            for (j2 = 1; j2 < 5; j2++)
                FastVecAdd(g_tether_spark_nodes_l19[k].points + j2, &g_tether_spark_headers[k].points[j2 - 1], spark_offsets[j2]);
            {
                int x = g_tether_x_offsets_l19[k];
                int y = g_tether_slot_timers_l19[k];
                if (x < y)
                    x = y - x;
                else
                    x = x - y;
                kf = IntToFloat(x);
                kf = kf / IntToFloat(0xF);
            }
            {
                fade = FloatToInt((1.0f - kf) * 32.0f);
                g_lock_tether_fades[k] = fade;
            }
        }
    }
    {
        angle0 = math_random_signed_float_range(DEG(30), DEG(60));
        angle1 = math_random_float_range(-DEG(30), DEG(60));
        FastVecScale(scratch, direction, g_tether_direction_scale_l19);
        math_apply_axis_rotation_to_quat(scratch, scratch, g_hero.basis[1], angle1);
        math_apply_axis_rotation_to_quat(scratch, scratch, g_hero.basis[2], angle0);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        spark_size = math_random_float_range(0.2f, 0.6f);
        part_spawn_ground_effect(tether, 0xF, spark_size * 0.3f, spark_size, g_beam_halo_color_l19 | 0x7F000000, 0, spin, scratch, 0.0f, 1);
        spin = -spin;
        part_spawn_ground_effect(tether, 0xF, spark_size * 0.15f, spark_size * 0.5f, 0x307F7F7F, 0, spin, scratch, 0.0f, 1);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        spark_size = math_random_float_range(0.15f, 3.0f);
        part_spawn_ground_effect(tether->end, 0xC, spark_size * 0.1f, spark_size, g_beam_halo_color_l19 | 0x7F000000, 0, spin, &g_zero_vector_l19, 0.0f, 1);
    }
}

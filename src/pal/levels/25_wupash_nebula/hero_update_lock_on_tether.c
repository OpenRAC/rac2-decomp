#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/camera.h"
#include "units.h"
#include "pal_frames.h"
#include "structs/tether.h"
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

/* The lock-on tether: a chain of twenty points that hangs from the player's hand to up to two
   locked targets, its glow spots and sparks. Only the fields this function touches are named. */


extern WeaponRow g_weapon_table_l25[];
extern int g_spherical_world_l25;
extern Vec4 g_zero_vector_l25 MACRO_ADDR;
extern int g_tether_beam_cooldown_l25;
extern short g_tether_slot_timers_l25[] MACRO_ADDR;
extern short g_lock_on_tether_fades_l25[] MACRO_ADDR;
extern short g_tether_reset_times_l25[] MACRO_ADDR;
extern short g_tether_x_offsets_l25[] MACRO_ADDR;
extern CameraSystem g_camera_l25;
extern CollisionHitPart g_hit_result_l25;
extern Moby *g_target_list_l25[];
extern float g_tether_segment_starts_l25[][4], g_tether_chain_steps_l25[][4];
extern Vec4 g_tether_chain_positions_l25[2][20];
extern VecQuad g_tether_end_point_l25;
extern float g_tether_chain_heights_l25[];
extern Vec4 g_tether_chain_offsets_l25[];
extern float g_tether_chain_mirror_heights_l25[];
extern TetherBoltBefore g_tether_hit_headers_l25[];
extern TetherBolt g_tether_rope_nodes_l25[];

extern float g_tether_reach_l25 __attribute__((sda));
extern float g_tether_camera_angle_limit_l25 __attribute__((sda));
extern float g_tether_angle_limit_l25 __attribute__((sda));
extern float g_tether_wave_height_spacing_l25 __attribute__((sda));
extern float g_tether_wave_amp_start_l25 __attribute__((sda));
extern float g_tether_wave_amp_end_l25 __attribute__((sda));
extern float g_tether_height_phase_l25 __attribute__((sda));
extern float g_tether_wave_height_speed_l25 __attribute__((sda));
extern float g_tether_angle_phase_l25 __attribute__((sda));
extern float g_tether_wave_side_speed_l25 __attribute__((sda));
extern float g_tether_wave_side_spacing_l25 __attribute__((sda));
extern float g_tether_wave_amp_scale_l25 __attribute__((sda));
extern float g_tether_radial_scale_l25 __attribute__((sda));
extern float g_tether_wave_phase_l25 __attribute__((sda));
extern float g_tether_wave_amp_speed_l25 __attribute__((sda));
extern float g_tether_wave_amp_spacing_l25 __attribute__((sda));
extern float g_tether_height_jitter_min_l25 __attribute__((sda));
extern float g_tether_height_jitter_max_l25 __attribute__((sda));
extern float g_tether_dir_scale_l25 __attribute__((sda));
extern float g_tether_angle_score_weight_l25 __attribute__((sda));
extern int g_beam_halo_color_l25 __attribute__((sda));

extern int coll_process_hit(void *, int, char *, void *, float);
extern char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, int, float);

/* Updates the lock-on tether (PAL): picks up to two lock targets, lays out the twenty rope points with their waves, hit tests them, and spawns sparks and glows. */
void hero_update_lock_on_tether_l25_pal(Moby *self)
{
    int locked = (&g_weapon_table_l25[g_item_slot_to_record[ITEM_TESLA_CLAW]])->level != 0;
    float reach = g_tether_reach_l25 * 0.05f;
    LockOnTetherVars *rope = self->pvars;
    float aim_point_a[4] __attribute__((aligned(16)));
    float aim_point_b[4] __attribute__((aligned(16)));
    float scratch_vec[4] __attribute__((aligned(16)));
    HitInfo probe_hit __attribute__((aligned(16)));
    float rope_dir[4] __attribute__((aligned(16)));
    float link_offset[4] __attribute__((aligned(16)));
    float pull[4] __attribute__((aligned(16)));
    float link_step[4] __attribute__((aligned(16)));
    float sway[4] __attribute__((aligned(16)));
    Moby *held_targets[128];
    float temp_vec[4] __attribute__((aligned(16)));
    union {
        float q[16];
        struct { HitInfo r; } b;
        struct { float pad[4]; HitInfo r; } a;
    } hit_buf __attribute__((aligned(16)));
    float jitter[5][4] __attribute__((aligned(16)));
    Moby *best_target = 0, *second = 0;
    int hit_found, held_count;
    float bestScore = 0.0f, secondScore = 0.0f;
    float lock_a_length;
    float angle0, angle1;
    int held_index;
    Moby *target;
    int target_index;
    float dist, ang, facing_angle, facing_dot, flat_length, score, up_projection, angle_factor, dist_factor;
    float dist_to_best;
    TargetInfo *pvars_a;
    TargetInfo *pvars_b;
    Moby *target_a, *target_b;
    float length, blend;
    float amp, height, angle, old_height, links_left;
    int mirror_index;
    Moby *hit_target;
    TargetInfo *hit_pvars;
    float *temp_ptr, up_projection_a;
    TargetInfo *impact_pvars_a;
    int hit_delay_a;
    float up_projection_b;
    TargetInfo *impact_pvars_b;
    int hit_delay_b;
    float spark_size, spark_factor, spark_sign;
    int new_point, old_point;
    float *jitter_vec;
    int spin;
    float glow_size, links_left_end;
    Vec4 *prev_point;
    float hand_projection, dir_length;
    /* Declared here, not in its block: k's pseudo number sets the bucket of k + 1 in the
       gcse hash, which orders the spill slots at 0x394 and 0x398. */
    short fade;
    int k;

    g_tether_height_phase_l25 = FastAddRotations(g_tether_height_phase_l25, g_tether_wave_height_speed_l25);
    g_tether_angle_phase_l25 = fast_subtract_rotations(g_tether_angle_phase_l25, g_tether_wave_side_speed_l25);
    g_tether_wave_phase_l25 = FastAddRotations(g_tether_wave_phase_l25, g_tether_wave_amp_speed_l25);

    if (rope->first_target == 0 || (locked && rope->second_target == 0)) {
        if (rope->second_target != 0) {
            rope->first_target = rope->second_target;
            rope->u.s.first_frames = rope->u.s.second_frames;
            rope->second_target = 0;
            rope->u.s.second_frames = 0;
        } else {
            target_index = 0;
            for (target = g_target_list_l25[0]; target != 0; target = g_target_list_l25[++target_index]) {
                if (target != rope->first_target && target != rope->second_target) {
                    if (target != 0 && target->pclass != 0 && target->pclass->type == 5) {
                        if (target->state != MOBY_FREE) {
                        if (target->state != MOBY_DELETED) {
                            if (moby_get_target_info(target) != 0) {
                                FastVecSub(aim_point_a, target->position, rope);
                                if (g_spherical_world_l25 != 0) {
                                    up_projection = FastVecDot(aim_point_a, g_hero.moby->rot_rows[2]);
                                    FastVecScale(aim_point_b, g_hero.moby->rot_rows[2], up_projection);
                                    FastVecSub(scratch_vec, aim_point_a, aim_point_b);
                                    dist = FastVecLength(scratch_vec);
                                } else {
                                    dist = vec_length_xy(aim_point_a);
                                }
                                if (!(g_tether_reach_l25 < dist)) {
                                    ang = FastDiffRots(g_camera_l25.rot[2], fast_arc_tan(target->position[0] - g_camera_l25.pos[0], target->position[1] - g_camera_l25.pos[1]));
                                    if (!(g_tether_angle_limit_l25 < ang)) {
                                        /* Dead on every path, but retail keeps it: the zero is reused by the
                                           `side_len` test below ($f21, c.eq.s). */
                                        facing_angle = 0.0f;
                                        if (g_spherical_world_l25 != 0) {
                                            FastVecSub(aim_point_b, target->position, g_hero.motion.pos);
                                            hand_projection = FastVecDot(aim_point_b, g_hero.moby->rot_rows[2]);
                                            FastVecScale(scratch_vec, g_hero.moby->rot_rows[2], hand_projection);
                                            FastVecSub(aim_point_b, aim_point_b, scratch_vec);
                                            facing_dot = FastVecDot(aim_point_b, g_hero.moby->rot_rows);
                                            flat_length = FastVecLength(aim_point_b);
                                            if (flat_length == 0.0f)
                                                continue;
                                            facing_angle = (PI / 2) - FastArcSin(facing_dot / flat_length);
                                        } else {
                                            facing_angle = FastDiffRots(fast_arc_tan(target->position[0] - g_hero.motion.pos[0], target->position[1] - g_hero.motion.pos[1]), g_hero.motion.rot[2]);
                                        }
                                            if (!(g_tether_camera_angle_limit_l25 < facing_angle)) {
                                                angle_factor = (g_tether_angle_limit_l25 - ang) / g_tether_angle_limit_l25;
                                                dist_factor = (g_tether_reach_l25 - dist) / g_tether_reach_l25;
                                                score = angle_factor * g_tether_angle_score_weight_l25 + dist_factor;
                                                if (bestScore < score) {
                                                    secondScore = bestScore;
                                                    bestScore = score;
                                                    second = best_target;
                                                    best_target = target;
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

    if (best_target != 0) {
        if (rope->first_target != 0) {
            second = best_target;
        } else {
            rope->first_target = best_target;
            rope->u.s.first_frames = 0;
            if (fast_dec_word_timer(&g_tether_beam_cooldown_l25) != 0)
                g_tether_beam_cooldown_l25 = 8;
        }
    }
    if (second != 0 && locked) {
        dist_to_best = fast_vec_dist(rope, best_target->position);
        if (dist_to_best < g_tether_reach_l25 && dist_to_best + fast_vec_dist(best_target->position, second->position) < g_tether_reach_l25) {
            rope->u.s.second_frames = 0;
            rope->second_target = second;
        }
    }
    lock_a_length = 0.0f;
    if (rope->first_target != 0) {
        pvars_a = moby_get_target_info(rope->first_target);
        target_a = rope->first_target;
        qcopy(aim_point_a, target_a->position);
        FastVecScale(aim_point_b, target_a->rot_rows[2], pvars_a->aim_height);
        FastVecAdd(aim_point_a, aim_point_a, aim_point_b);
        lock_a_length = fast_vec_dist(rope, aim_point_a);
        reach = lock_a_length * 0.05f;
    }
    if (rope->second_target != 0) {
        pvars_b = moby_get_target_info(rope->second_target);
        target_b = rope->second_target;
        qcopy(aim_point_b, target_b->position);
        FastVecScale(scratch_vec, target_b->rot_rows[2], pvars_b->aim_height);
        FastVecAdd(aim_point_b, aim_point_b, scratch_vec);
        reach = (fast_vec_dist(aim_point_a, aim_point_b) + lock_a_length) * 0.05f;
    }
    if (locked)
        g_beam_halo_color_l25 = 0x207F20;
    else
        g_beam_halo_color_l25 = 0x7F2020;
    vec_clear_128(scratch_vec);
    make_hit_descriptor(&probe_hit, self, 0x210000, scratch_vec, (&g_weapon_table_l25[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
    probe_hit.kind = 5;
    probe_hit.strength = 1;
    probe_hit.source_class = (unsigned short)self->oclass;
    rope->point_count = 0x14;
    coll_process_hit(rope, 0x10, g_hero.moby, &probe_hit, 0.3f);
    FastVecSub(rope_dir, rope->end, rope);
    vec_scale_to_length(rope_dir, rope_dir, 1.0f);
    if (rope->first_target != 0 || rope->second_target != 0) {
        FastVecCross(link_offset, rope_dir, g_hero.gravity_dir);
        math_apply_axis_rotation_to_quat(rope_dir, rope_dir, link_offset, DEG(10));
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
        qcopy(g_tether_chain_positions_l25[0], anchor);
    }
    {
        float *anchor = rope->start;
        qcopy(g_tether_chain_positions_l25[1], anchor);
    }
    {
    int i;
    for (i = 1; i < 20; i++) {
        amp = g_tether_wave_amp_start_l25 + (g_tether_wave_amp_end_l25 - g_tether_wave_amp_start_l25) * (IntToFloat(i) * 0.05f);
        height = amp * FastSin(math_wrap_angle_to_pi(g_tether_height_phase_l25 + (float)i * g_tether_wave_height_spacing_l25));
        height += math_random_signed_float_range(g_tether_height_jitter_min_l25, g_tether_height_jitter_max_l25);
        old_height = g_tether_chain_heights_l25[i];
        g_tether_chain_heights_l25[i] = height;
        g_tether_chain_positions_l25[0][i].f[2] = g_tether_chain_positions_l25[0][i].f[2] - old_height;
        vec_transform_or_copy(&g_tether_chain_positions_l25[0][i], &g_tether_chain_positions_l25[0][i]);
        FastVecSub(link_offset, &g_tether_chain_positions_l25[0][i], g_tether_chain_steps_l25[i]);
        lerp_vector(pull, link_offset, link_step, 0.85f);
        {
            float chain_length = FastVecLength(pull);
            if (chain_length == 0.0f) {
                prev_point = &g_tether_chain_positions_l25[0][i - 1];
                qcopy(&g_tether_chain_positions_l25[0][i], prev_point);
            } else {
                FastVecScale(pull, pull, reach / chain_length);
                FastVecAdd(&g_tether_chain_positions_l25[0][i], g_tether_chain_steps_l25[i], pull);
                qcopy(link_step, pull);
            }
        }
        g_tether_chain_positions_l25[0][i].f[2] = g_tether_chain_positions_l25[0][i].f[2] + height;
        FastVecSub(link_offset, &g_tether_chain_positions_l25[0][i], g_tether_chain_steps_l25[i]);
        if (rope->first_target != 0) {
            if (!locked || rope->second_target == 0) {
                FastVecSub(temp_vec, aim_point_a, &g_tether_chain_positions_l25[0][i]);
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
                    FastVecSub(temp_vec, aim_point_b, &g_tether_chain_positions_l25[0][i]);
                else
                    FastVecSub(temp_vec, aim_point_a, &g_tether_chain_positions_l25[0][i]);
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
            angle = math_wrap_angle_to_pi(g_tether_angle_phase_l25 + (float)i * g_tether_wave_side_spacing_l25);
            amp = g_tether_wave_amp_scale_l25 * FastSin(math_wrap_angle_to_pi(g_tether_wave_phase_l25 + (float)i * g_tether_wave_amp_spacing_l25));
            qcopy(&g_tether_chain_positions_l25[1][i], &g_tether_chain_positions_l25[0][i]);
            height = amp * FastSin(angle) + math_random_signed_float_range(0.0f, 0.1f);
            g_tether_chain_mirror_heights_l25[i] = height;
            g_tether_chain_positions_l25[1][i].f[2] = g_tether_chain_positions_l25[1][i].f[2] + height;
            {
                float bearing = FastAddRotations(fast_arc_tan(link_offset[0], link_offset[1]), DEG(90));
                {
                    float radial = g_tether_radial_scale_l25 * FastCos(angle);
                    sway[0] = FastCos(bearing) * radial;
                    sway[1] = FastSin(bearing) * radial;
                    sway[2] = 0.0f;
                    qcopy_nc(&g_tether_chain_offsets_l25[i], sway);
                }
            }
            FastVecAdd(&g_tether_chain_positions_l25[1][i], &g_tether_chain_positions_l25[1][i], sway);
        } else {
            mirror_index = 0x15 - i;
            qcopy(&g_tether_chain_positions_l25[1][i], &g_tether_chain_positions_l25[0][i]);
            g_tether_chain_positions_l25[1][i].f[2] = g_tether_chain_positions_l25[1][i].f[2] + g_tether_chain_mirror_heights_l25[mirror_index];
            FastVecAdd(&g_tether_chain_positions_l25[1][i], &g_tether_chain_positions_l25[1][i], &g_tether_chain_offsets_l25[mirror_index]);
            qcopy(sway, &g_tether_chain_offsets_l25[i]);
        }
        if (i >= 2 && (i == 0x13 || !(i & 1))) {
            FastVecSub(scratch_vec, &g_tether_chain_positions_l25[0][i], g_camera_l25.pos);
            if (g_spherical_world_l25 != 0) {
                float projection_c = FastVecDot(scratch_vec, g_hero.moby->rot_rows[2]);
                {
                    char *up_axis = g_hero.moby->rot_rows[2];
                    FastVecScale(temp_vec, up_axis, projection_c);
                    FastVecSub(scratch_vec, scratch_vec, temp_vec);
                }
            } else {
                scratch_vec[2] = 0;
            }
            dir_length = FastVecLength(scratch_vec);
            if (dir_length == 0.0f)
                scratch_vec[2] = 1.0f;
            else
                FastVecScale(scratch_vec, scratch_vec, 1.0f / dir_length);
            scratch_vec[3] = HIT_PUSH_MARK;
            qcopy(&probe_hit, scratch_vec);
            hit_found = CollLine(g_tether_segment_starts_l25[i], &g_tether_chain_positions_l25[0][i], 0x10, self, 0);
            if (hit_found != 0) {
                hit_target = g_hit_result_l25.moby;
                if (hit_target != 0) {
                    hit_pvars = moby_get_target_info(hit_target);
                    if ((float *)hit_pvars == 0) {
                        QueueMobyImpact(hit_target, &probe_hit);
                    } else if (hit_target->pclass == 0 || hit_target->pclass->type != 5) {
                        QueueMobyImpact(hit_target, &probe_hit);
                    } else {
                        hit_found = 0;
                        held_targets[held_count++] = hit_target;
                        hit_target->collision = 0;
                    }
                }
                if (hit_found != 0) {
                    qcopy(&g_tether_chain_positions_l25[0][i], g_hit_result_l25.point);
                    {
                        short last = i;
                        rope->point_count = last;
                    }
                    qcopy(rope->end, g_hit_result_l25.point);
                    if (g_hit_result_l25.moby == 0) {
                        rope->first_target = 0;
                        rope->u.s.first_frames = 0;
                    }
                    break;
                }
            }
        }
    }
    }
    for (held_index = 0; held_index < held_count; held_index++)
        held_targets[held_index]->collision = held_targets[held_index]->pclass->collision;
    if (hit_found == 0)
        qcopy(rope->end, &g_tether_end_point_l25);
    if (rope->first_target != 0 && (rope->u.q & 0x0000FFFF0000FFFFUL) == 0) {
        temp_ptr = hit_buf.q;
        FastVecSub(temp_vec, rope->first_target->position, g_camera_l25.pos);
        if (g_spherical_world_l25 != 0) {
            up_projection_a = FastVecDot(temp_vec, g_hero.moby->rot_rows[2]);
            FastVecScale(temp_ptr, g_hero.moby->rot_rows[2], up_projection_a);
            FastVecSub(temp_vec, temp_vec, temp_ptr);
        } else {
            temp_vec[2] = 0;
        }
        vec_scale_to_length(temp_vec, temp_vec, 1.0f);
        temp_vec[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&hit_buf.a.r, self, 0x210000, temp_vec, (&g_weapon_table_l25[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        hit_buf.a.r.kind = 5;
        hit_buf.a.r.strength = 3;
        hit_buf.a.r.source_class = (unsigned short)self->oclass;
        hit_delay_a = 5;
        QueueMobyImpact(rope->first_target, &hit_buf.a.r);
        impact_pvars_a = moby_get_target_info(rope->first_target);
        if ((float *)impact_pvars_a != 0) {
            if (impact_pvars_a->max_health == 1)
                hit_delay_a = 1;
        }
        {
            short result = PAL_FRAMES(hit_delay_a);
            rope->u.s.unk_44 = result;
        }
    }
    if (rope->second_target != 0 && (rope->u.q & 0xFFFF0000FFFF0000UL) == 0) {
        FastVecSub(temp_vec, rope->second_target->position, g_camera_l25.pos);
        if (g_spherical_world_l25 != 0) {
            up_projection_b = FastVecDot(temp_vec, g_hero.moby->rot_rows[2]);
            FastVecScale(hit_buf.q, g_hero.moby->rot_rows[2], up_projection_b);
            FastVecSub(temp_vec, temp_vec, hit_buf.q);
        } else {
            temp_vec[2] = 0;
        }
        vec_scale_to_length(temp_vec, temp_vec, 1.0f);
        temp_vec[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&hit_buf.b.r, self, 0x210000, temp_vec, (&g_weapon_table_l25[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        hit_buf.b.r.kind = 5;
        hit_buf.b.r.strength = 3;
        hit_buf.b.r.source_class = (unsigned short)self->oclass;
        hit_delay_b = 5;
        QueueMobyImpact(rope->second_target, &hit_buf.b.r);
        impact_pvars_b = moby_get_target_info(rope->second_target);
        if ((float *)impact_pvars_b != 0) {
            if (impact_pvars_b->max_health == 1)
                hit_delay_b = 1;
        }
        {
            short result = PAL_FRAMES(hit_delay_b);
            rope->u.s.unk_46 = result;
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
        if (FastDecTimer(&g_tether_slot_timers_l25[k]) != 0) {
            g_tether_slot_timers_l25[k] = PAL_FRAMES(g_tether_reset_times_l25[k]);
            g_lock_on_tether_fades_l25[k] = 0;
            angle0 = math_random_signed_float_range(DEG(30), DEG(60));
            angle1 = math_random_float_range(-DEG(60), DEG(10));
            FastVecScale(temp_vec, rope_dir, spark_size);
            math_apply_axis_rotation_to_quat(temp_vec, temp_vec, g_hero.basis[1], angle1);
            math_apply_axis_rotation_to_quat(temp_vec, temp_vec, g_hero.basis[2], angle0);
            qcopy(g_tether_rope_nodes_l25[k].points, hit_buf.q);
            spark_sign = 1.0f;
            FastVecAdd(&g_tether_rope_nodes_l25[k].points[1], hit_buf.q, temp_vec);
            for (new_point = 2; new_point < 5; new_point++) {
                FastVecSub(hit_buf.q + 4, &g_tether_hit_headers_l25[k].points[new_point - 1], g_camera_l25.pos);
                spark_factor = math_random_float_range(DEG(10), DEG(55)) * spark_sign;
                spark_sign = -spark_sign;
                math_apply_axis_rotation_to_quat(temp_vec, temp_vec, hit_buf.q + 4, spark_factor);
                FastVecAdd(g_tether_rope_nodes_l25[k].points + new_point, &g_tether_hit_headers_l25[k].points[new_point - 1], temp_vec);
            }
        } else {
            for (old_point = 1; old_point < 5; old_point++) {
                jitter_vec = jitter[old_point];
                FastVecSub(jitter_vec, g_tether_rope_nodes_l25[k].points + old_point, &g_tether_hit_headers_l25[k].points[old_point - 1]);
                jitter_vec[0] = jitter_vec[0] + math_random_signed_float_range(0.0f, 0.1f);
                jitter_vec[1] = jitter_vec[1] + math_random_signed_float_range(0.0f, 0.1f);
                jitter_vec[2] = jitter_vec[2] + math_random_signed_float_range(0.0f, 0.1f);
            }
            qcopy(g_tether_rope_nodes_l25[k].points, hit_buf.q);
            for (old_point = 1; old_point < 5; old_point++)
                FastVecAdd(g_tether_rope_nodes_l25[k].points + old_point, &g_tether_hit_headers_l25[k].points[old_point - 1], jitter[old_point]);
            {
                int x = g_tether_x_offsets_l25[k];
                int y = g_tether_slot_timers_l25[k];
                if (x < y)
                    x = y - x;
                else
                    x = x - y;
                spark_factor = IntToFloat(x);
                spark_factor = spark_factor / IntToFloat(0xC);
            }
            {
                fade = FloatToInt((1.0f - spark_factor) * 32.0f);
                g_lock_on_tether_fades_l25[k] = fade;
            }
        }
    }
    {
        angle0 = math_random_signed_float_range(DEG(30), DEG(60));
        angle1 = math_random_float_range(-DEG(30), DEG(60));
        FastVecScale(temp_vec, rope_dir, g_tether_dir_scale_l25 * 1.2f);
        math_apply_axis_rotation_to_quat(temp_vec, temp_vec, g_hero.basis[1], angle1);
        math_apply_axis_rotation_to_quat(temp_vec, temp_vec, g_hero.basis[2], angle0);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        glow_size = math_random_float_range(0.2f, 0.6f);
        part_spawn_ground_effect(rope, 0xC, glow_size * 0.3f, glow_size, g_beam_halo_color_l25 | 0x7F000000, 0, spin, temp_vec, 1, 0.0f);
        spin = -spin;
        part_spawn_ground_effect(rope, 0xC, glow_size * 0.15f, glow_size * 0.5f, 0x307F7F7F, 0, spin, temp_vec, 1, 0.0f);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        glow_size = math_random_float_range(0.15f, 3.0f);
        part_spawn_ground_effect(rope->end, 0xA, glow_size * 0.1f, glow_size, g_beam_halo_color_l25 | 0x7F000000, 0, spin, &g_zero_vector_l25, 1, 0.0f);
    }
}

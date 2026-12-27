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

extern WeaponRow g_weapon_table_l04[];
extern int g_spherical_world_l04;
extern Vec4 g_zero_vector_l04 MACRO_ADDR;
extern int g_tether_beam_cooldown_l04;
extern short g_tether_slot_timers_l04[] MACRO_ADDR;
extern short g_tether_l04_fade_table[] MACRO_ADDR;
extern short g_tether_reset_times_l04[] MACRO_ADDR;
extern short g_tether_x_offsets_l04[] MACRO_ADDR;
extern CameraSystem g_camera_l04;
extern CollisionHit g_collision_hit_l04;
extern Moby *g_target_list_l04[];
extern float g_tether_l04_ray_origins[][4], g_tether_chain_steps_l04[][4];
extern Vec4 g_tether_chain_positions_l04[2][20];
extern VecQuad g_tether_l04_end_point;
extern float g_tether_chain_heights_l04[];
extern Vec4 g_tether_chain_offsets_l04[];
extern float g_tether_chain_mirror_heights_l04[];
extern TetherBoltBefore g_tether_l04_segment_headers[];
extern TetherBolt g_tether_l04_nodes[];

extern float g_tether_reach_l04 __attribute__((sda));
extern float g_tether_lock_second_limit __attribute__((sda));
extern float g_tether_lock_angle_limit __attribute__((sda));
extern float g_tether_l04_wave_phase_step __attribute__((sda));
extern float g_tether_l04_wave_amp_start __attribute__((sda));
extern float g_tether_l04_wave_amp_end __attribute__((sda));
extern float g_tether_height_phase_l04 __attribute__((sda));
extern float g_tether_l04_wave_phase_speed __attribute__((sda));
extern float g_tether_angle_phase_l04 __attribute__((sda));
extern float g_tether_l04_spiral_phase_speed __attribute__((sda));
extern float g_tether_l04_spiral_phase_step __attribute__((sda));
extern float g_tether_l04_spiral_amp __attribute__((sda));
extern float g_tether_l04_spiral_radius __attribute__((sda));
extern float g_tether_wave_phase_l04 __attribute__((sda));
extern float g_tether_l04_amp_phase_speed __attribute__((sda));
extern float g_tether_amp_phase_step __attribute__((sda));
extern float g_tether_l04_jitter_min __attribute__((sda));
extern float g_tether_l04_jitter_max __attribute__((sda));
extern float g_tether_l04_vec_scale __attribute__((sda));
extern float g_tether_l04_angle_score_weight __attribute__((sda));
extern int g_beam_halo_color_l04 __attribute__((sda));

extern int coll_process_hit(void *, float, int, char *, void *);
extern char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, float, int);

/* Updates the lock-on tether, a chain of twenty points from the player's hand to up to two locked targets. It picks the targets, makes the chain wave and draws its glow spots and sparks. */
void tether_l04_update_lock_on(Moby *self)
{
    int locked = (&g_weapon_table_l04[g_item_slot_to_record[ITEM_TESLA_CLAW]])->level != 0;
    float reach = g_tether_reach_l04 * 0.05f;
    LockOnTetherVars *tether = self->pvars;
    float point_a[4] __attribute__((aligned(16)));
    float point_b[4] __attribute__((aligned(16)));
    float point_c[4] __attribute__((aligned(16)));
    HitInfo hit_record __attribute__((aligned(16)));
    float direction[4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    float step[4] __attribute__((aligned(16)));
    float pull[4] __attribute__((aligned(16)));
    float side_shift[4] __attribute__((aligned(16)));
    Moby *held[128];
    float scratch[4] __attribute__((aligned(16)));
    union {
        float q[16];
        struct { HitInfo r; } b;
        struct { float pad[4]; HitInfo r; } a;
    } hit_buf __attribute__((aligned(16)));
    float jitter[5][4] __attribute__((aligned(16)));
    Moby *best = 0, *second = 0;
    int line_hit, held_count;
    float bestScore = 0.0f, secondScore = 0.0f;
    float first_length;
    float angle0, angle1;
    int n;
    Moby *candidate;
    int scan_index;
    float dist, angle_error, facing_error, forward_dot, flat_length, score, axis_dot, angle_closeness, distance_closeness;
    float first_distance;
    TargetInfo *lock_data_a;
    TargetInfo *lock_data_b;
    Moby *target_a, *target_b;
    float length, blend;
    float amp, height, angle, old_height, segments_left;
    int mirror_index;
    Moby *hit_target;
    TargetInfo *hit_info;
    float *axis_part, lock_a_axis_dot;
    TargetInfo *hit_data_a;
    int hit_delay_a;
    float lock_b_axis_dot;
    TargetInfo *hit_data_b;
    int hit_delay_b;
    float bolt_length, kf, bend_sign;
    int j1, j2;
    float *jitter_point;
    int spin;
    float spark_size, tip_segments_left;
    Vec4 *prev;
    float hero_axis_dot, point_length;
    /* Declared here, not in its block: k's pseudo number sets the bucket of k + 1 in the
       gcse hash, which orders the spill slots at 0x394 and 0x398. */
    short fade;
    int k;

    g_tether_height_phase_l04 = FastAddRotations(g_tether_height_phase_l04, g_tether_l04_wave_phase_speed);
    g_tether_angle_phase_l04 = fast_subtract_rotations(g_tether_angle_phase_l04, g_tether_l04_spiral_phase_speed);
    g_tether_wave_phase_l04 = FastAddRotations(g_tether_wave_phase_l04, g_tether_l04_amp_phase_speed);

    if (tether->first_target == 0 || (locked && tether->second_target == 0)) {
        if (tether->second_target != 0) {
            tether->first_target = tether->second_target;
            tether->u.s.first_frames = tether->u.s.second_frames;
            tether->second_target = 0;
            tether->u.s.second_frames = 0;
        } else {
            scan_index = 0;
            for (candidate = g_target_list_l04[0]; candidate != 0; candidate = g_target_list_l04[++scan_index]) {
                if (candidate != tether->first_target && candidate != tether->second_target) {
                    if (candidate != 0 && candidate->pclass != 0 && candidate->pclass->type == 5) {
                        if (candidate->state != MOBY_FREE) {
                        if (candidate->state != MOBY_DELETED) {
                            if (moby_get_target_info(candidate) != 0) {
                                FastVecSub(point_a, candidate->position, tether);
                                if (g_spherical_world_l04 != 0) {
                                    axis_dot = FastVecDot(point_a, g_hero.moby->rot_rows[2]);
                                    FastVecScale(point_b, g_hero.moby->rot_rows[2], axis_dot);
                                    FastVecSub(point_c, point_a, point_b);
                                    dist = FastVecLength(point_c);
                                } else {
                                    dist = vec_length_xy(point_a);
                                }
                                if (!(g_tether_reach_l04 < dist)) {
                                    angle_error = FastDiffRots(g_camera_l04.rot[2], fast_arc_tan(candidate->position[0] - g_camera_l04.pos[0], candidate->position[1] - g_camera_l04.pos[1]));
                                    if (!(g_tether_lock_angle_limit < angle_error)) {
                                        /* Dead on every path, but retail keeps it: the zero is reused by the
                                           `flat_length` test below ($f21, c.eq.s). */
                                        facing_error = 0.0f;
                                        if (g_spherical_world_l04 != 0) {
                                            FastVecSub(point_b, candidate->position, g_hero.motion.pos);
                                            hero_axis_dot = FastVecDot(point_b, g_hero.moby->rot_rows[2]);
                                            FastVecScale(point_c, g_hero.moby->rot_rows[2], hero_axis_dot);
                                            FastVecSub(point_b, point_b, point_c);
                                            forward_dot = FastVecDot(point_b, g_hero.moby->rot_rows);
                                            flat_length = FastVecLength(point_b);
                                            if (flat_length == 0.0f)
                                                continue;
                                            facing_error = (PI / 2) - FastArcSin(forward_dot / flat_length);
                                        } else {
                                            facing_error = FastDiffRots(fast_arc_tan(candidate->position[0] - g_hero.motion.pos[0], candidate->position[1] - g_hero.motion.pos[1]), g_hero.motion.rot[2]);
                                        }
                                            if (!(g_tether_lock_second_limit < facing_error)) {
                                                angle_closeness = (g_tether_lock_angle_limit - angle_error) / g_tether_lock_angle_limit;
                                                distance_closeness = (g_tether_reach_l04 - dist) / g_tether_reach_l04;
                                                score = angle_closeness * g_tether_l04_angle_score_weight + distance_closeness;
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
            if (fast_dec_word_timer(&g_tether_beam_cooldown_l04) != 0)
                g_tether_beam_cooldown_l04 = 0xA;
        }
    }
    if (second != 0 && locked) {
        first_distance = fast_vec_dist(tether, best->position);
        if (first_distance < g_tether_reach_l04 && first_distance + fast_vec_dist(best->position, second->position) < g_tether_reach_l04) {
            tether->u.s.second_frames = 0;
            tether->second_target = second;
        }
    }
    first_length = 0.0f;
    if (tether->first_target != 0) {
        lock_data_a = moby_get_target_info(tether->first_target);
        target_a = tether->first_target;
        qcopy(point_a, target_a->position);
        FastVecScale(point_b, target_a->rot_rows[2], lock_data_a->aim_height);
        FastVecAdd(point_a, point_a, point_b);
        first_length = fast_vec_dist(tether, point_a);
        reach = first_length * 0.05f;
    }
    if (tether->second_target != 0) {
        lock_data_b = moby_get_target_info(tether->second_target);
        target_b = tether->second_target;
        qcopy(point_b, target_b->position);
        FastVecScale(point_c, target_b->rot_rows[2], lock_data_b->aim_height);
        FastVecAdd(point_b, point_b, point_c);
        reach = (fast_vec_dist(point_a, point_b) + first_length) * 0.05f;
    }
    if (locked)
        g_beam_halo_color_l04 = 0x207F20;
    else
        g_beam_halo_color_l04 = 0x7F2020;
    vec_clear_128(point_c);
    make_hit_descriptor(&hit_record, self, 0x210000, point_c, (&g_weapon_table_l04[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
    hit_record.kind = 5;
    hit_record.strength = 1;
    hit_record.source_class = (unsigned short)self->oclass;
    tether->point_count = 0x14;
    coll_process_hit(tether, 0.3f, 0x10, g_hero.moby, &hit_record);
    FastVecSub(direction, tether->end, tether);
    vec_scale_to_length(direction, direction, 1.0f);
    if (tether->first_target != 0 || tether->second_target != 0) {
        FastVecCross(offset, direction, g_hero.gravity_dir);
        math_apply_axis_rotation_to_quat(direction, direction, offset, DEG(10));
    }
    line_hit = 0;
    FastVecScale(pull, direction, reach);
    held_count = 0;
    /* These named pointers, and the short locals below, are live but also steer: each adds
       insns that exist at gcse and die later (asm operands keep the copy; the sign extension
       dies at combine). gcse's hash needs 677 buckets, max_cuid >= 1352, for retail's spill
       slots. See F4 in docs/contributing/matching-blockers.md. */
    {
        float *anchor = tether->start;
        qcopy(g_tether_chain_positions_l04[0], anchor);
    }
    {
        float *anchor = tether->start;
        qcopy(g_tether_chain_positions_l04[1], anchor);
    }
    {
    int i;
    for (i = 1; i < 20; i++) {
        amp = g_tether_l04_wave_amp_start + (g_tether_l04_wave_amp_end - g_tether_l04_wave_amp_start) * (IntToFloat(i) * 0.05f);
        height = amp * FastSin(math_wrap_angle_to_pi(g_tether_height_phase_l04 + (float)i * g_tether_l04_wave_phase_step));
        height += math_random_signed_float_range(g_tether_l04_jitter_min, g_tether_l04_jitter_max);
        old_height = g_tether_chain_heights_l04[i];
        g_tether_chain_heights_l04[i] = height;
        g_tether_chain_positions_l04[0][i].f[2] = g_tether_chain_positions_l04[0][i].f[2] - old_height;
        vec_transform_or_copy(&g_tether_chain_positions_l04[0][i], &g_tether_chain_positions_l04[0][i]);
        FastVecSub(offset, &g_tether_chain_positions_l04[0][i], g_tether_chain_steps_l04[i]);
        lerp_vector(step, offset, pull, 0.85f);
        {
            float step_length = FastVecLength(step);
            if (step_length == 0.0f) {
                prev = &g_tether_chain_positions_l04[0][i - 1];
                qcopy(&g_tether_chain_positions_l04[0][i], prev);
            } else {
                FastVecScale(step, step, reach / step_length);
                FastVecAdd(&g_tether_chain_positions_l04[0][i], g_tether_chain_steps_l04[i], step);
                qcopy(pull, step);
            }
        }
        g_tether_chain_positions_l04[0][i].f[2] = g_tether_chain_positions_l04[0][i].f[2] + height;
        FastVecSub(offset, &g_tether_chain_positions_l04[0][i], g_tether_chain_steps_l04[i]);
        if (tether->first_target != 0) {
            if (!locked || tether->second_target == 0) {
                FastVecSub(scratch, point_a, &g_tether_chain_positions_l04[0][i]);
                length = FastVecLength(scratch);
                if (length != 0.0f) {
                    if (i == 0x13) {
                        blend = 0.5f;
                        reach = length;
                    } else if (i >= 0x10) {
                        blend = 0.5f;
                        segments_left = IntToFloat(0x13 - i);
                        reach = length / segments_left;
                    } else {
                        blend = 0.1f;
                    }
                    FastVecScale(scratch, scratch, reach / length);
                    lerp_vector(pull, pull, scratch, blend);
                }
            } else {
                if (i >= 10)
                    FastVecSub(scratch, point_b, &g_tether_chain_positions_l04[0][i]);
                else
                    FastVecSub(scratch, point_a, &g_tether_chain_positions_l04[0][i]);
                length = FastVecLength(scratch);
                if (length != 0.0f) {
                    if (i == 9 || i == 0x13) {
                        blend = 0.7f;
                        reach = length;
                    } else if (i >= 5 && i < 10) {
                        blend = 0.7f;
                        segments_left = IntToFloat(9 - i);
                        reach = length / segments_left;
                    } else if (i >= 0xF) {
                        blend = 0.7f;
                        tip_segments_left = IntToFloat(0x13 - i);
                        reach = length / tip_segments_left;
                    } else {
                        blend = 0.2f;
                    }
                    FastVecScale(scratch, scratch, reach / length);
                    lerp_vector(pull, pull, scratch, blend);
                }
            }
        }
        if (i < 10) {
            angle = math_wrap_angle_to_pi(g_tether_angle_phase_l04 + (float)i * g_tether_l04_spiral_phase_step);
            amp = g_tether_l04_spiral_amp * FastSin(math_wrap_angle_to_pi(g_tether_wave_phase_l04 + (float)i * g_tether_amp_phase_step));
            qcopy(&g_tether_chain_positions_l04[1][i], &g_tether_chain_positions_l04[0][i]);
            height = amp * FastSin(angle) + math_random_signed_float_range(0.0f, 0.1f);
            g_tether_chain_mirror_heights_l04[i] = height;
            g_tether_chain_positions_l04[1][i].f[2] = g_tether_chain_positions_l04[1][i].f[2] + height;
            {
                float bearing = FastAddRotations(fast_arc_tan(offset[0], offset[1]), DEG(90));
                {
                    float radial = g_tether_l04_spiral_radius * FastCos(angle);
                    side_shift[0] = FastCos(bearing) * radial;
                    side_shift[1] = FastSin(bearing) * radial;
                    side_shift[2] = 0.0f;
                    qcopy_nc(&g_tether_chain_offsets_l04[i], side_shift);
                }
            }
            FastVecAdd(&g_tether_chain_positions_l04[1][i], &g_tether_chain_positions_l04[1][i], side_shift);
        } else {
            mirror_index = 0x15 - i;
            qcopy(&g_tether_chain_positions_l04[1][i], &g_tether_chain_positions_l04[0][i]);
            g_tether_chain_positions_l04[1][i].f[2] = g_tether_chain_positions_l04[1][i].f[2] + g_tether_chain_mirror_heights_l04[mirror_index];
            FastVecAdd(&g_tether_chain_positions_l04[1][i], &g_tether_chain_positions_l04[1][i], &g_tether_chain_offsets_l04[mirror_index]);
            qcopy(side_shift, &g_tether_chain_offsets_l04[i]);
        }
        if (i >= 2 && (i == 0x13 || !(i & 1))) {
            FastVecSub(point_c, &g_tether_chain_positions_l04[0][i], g_camera_l04.pos);
            if (g_spherical_world_l04 != 0) {
                float point_axis_dot = FastVecDot(point_c, g_hero.moby->rot_rows[2]);
                {
                    char *axis = g_hero.moby->rot_rows[2];
                    FastVecScale(scratch, axis, point_axis_dot);
                    FastVecSub(point_c, point_c, scratch);
                }
            } else {
                point_c[2] = 0;
            }
            point_length = FastVecLength(point_c);
            if (point_length == 0.0f)
                point_c[2] = 1.0f;
            else
                FastVecScale(point_c, point_c, 1.0f / point_length);
            point_c[3] = HIT_PUSH_MARK;
            qcopy(&hit_record, point_c);
            line_hit = CollLine(g_tether_l04_ray_origins[i], &g_tether_chain_positions_l04[0][i], 0x10, self, 0);
            if (line_hit != 0) {
                hit_target = (Moby *)g_collision_hit_l04.moby;
                if (hit_target != 0) {
                    hit_info = moby_get_target_info(hit_target);
                    if ((float *)hit_info == 0) {
                        QueueMobyImpact(hit_target, &hit_record);
                    } else if (hit_target->pclass == 0 || hit_target->pclass->type != 5) {
                        QueueMobyImpact(hit_target, &hit_record);
                    } else {
                        line_hit = 0;
                        held[held_count++] = hit_target;
                        hit_target->collision = 0;
                    }
                }
                if (line_hit != 0) {
                    qcopy(&g_tether_chain_positions_l04[0][i], g_collision_hit_l04.point.f);
                    {
                        short last = i;
                        tether->point_count = last;
                    }
                    qcopy(tether->end, g_collision_hit_l04.point.f);
                    if ((Moby *)g_collision_hit_l04.moby == 0) {
                        tether->first_target = 0;
                        tether->u.s.first_frames = 0;
                    }
                    break;
                }
            }
        }
    }
    }
    for (n = 0; n < held_count; n++)
        held[n]->collision = held[n]->pclass->collision;
    if (line_hit == 0)
        qcopy(tether->end, &g_tether_l04_end_point);
    /* HitInfo each locked target when its two counters for that target are zero (probably a delay
       between hits). */
    if (tether->first_target != 0 && (tether->u.q & 0x0000FFFF0000FFFFUL) == 0) {
        axis_part = hit_buf.q;
        FastVecSub(scratch, tether->first_target->position, g_camera_l04.pos);
        if (g_spherical_world_l04 != 0) {
            lock_a_axis_dot = FastVecDot(scratch, g_hero.moby->rot_rows[2]);
            FastVecScale(axis_part, g_hero.moby->rot_rows[2], lock_a_axis_dot);
            FastVecSub(scratch, scratch, axis_part);
        } else {
            scratch[2] = 0;
        }
        vec_scale_to_length(scratch, scratch, 1.0f);
        scratch[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&hit_buf.a.r, self, 0x210000, scratch, (&g_weapon_table_l04[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        hit_buf.a.r.kind = 5;
        hit_buf.a.r.strength = 3;
        hit_buf.a.r.source_class = (unsigned short)self->oclass;
        hit_delay_a = 5;
        QueueMobyImpact(tether->first_target, &hit_buf.a.r);
        hit_data_a = moby_get_target_info(tether->first_target);
        if ((float *)hit_data_a != 0) {
            if (hit_data_a->max_health == 1)
                hit_delay_a = 1;
        }
        {
            short result = hit_delay_a;
            tether->u.s.unk_44 = result;
        }
    }
    if (tether->second_target != 0 && (tether->u.q & 0xFFFF0000FFFF0000UL) == 0) {
        FastVecSub(scratch, tether->second_target->position, g_camera_l04.pos);
        if (g_spherical_world_l04 != 0) {
            lock_b_axis_dot = FastVecDot(scratch, g_hero.moby->rot_rows[2]);
            FastVecScale(hit_buf.q, g_hero.moby->rot_rows[2], lock_b_axis_dot);
            FastVecSub(scratch, scratch, hit_buf.q);
        } else {
            scratch[2] = 0;
        }
        vec_scale_to_length(scratch, scratch, 1.0f);
        scratch[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&hit_buf.b.r, self, 0x210000, scratch, (&g_weapon_table_l04[g_item_slot_to_record[ITEM_TESLA_CLAW]])->damage);
        hit_buf.b.r.kind = 5;
        hit_buf.b.r.strength = 3;
        hit_buf.b.r.source_class = (unsigned short)self->oclass;
        hit_delay_b = 5;
        QueueMobyImpact(tether->second_target, &hit_buf.b.r);
        hit_data_b = moby_get_target_info(tether->second_target);
        if ((float *)hit_data_b != 0) {
            if (hit_data_b->max_health == 1)
                hit_delay_b = 1;
        }
        {
            short result = hit_delay_b;
            tether->u.s.unk_46 = result;
        }
    }
    /* Four jagged bolts of five points each, two at the hand end and two at the far end; each is
       rebuilt when its timer runs out and jittered in between. */
    for (k = 0; k < 4; k++) {
        if (k < 2) {
            {
                float *from = tether->start;
                qcopy(hit_buf.q, from);
            }
            bolt_length = 0.4f;
        } else {
            qcopy(hit_buf.q, tether->end);
            bolt_length = 0.5f;
        }
        if (FastDecTimer(&g_tether_slot_timers_l04[k]) != 0) {
            g_tether_slot_timers_l04[k] = g_tether_reset_times_l04[k];
            g_tether_l04_fade_table[k] = 0;
            angle0 = math_random_signed_float_range(DEG(30), DEG(60));
            angle1 = math_random_float_range(-DEG(60), DEG(10));
            FastVecScale(scratch, direction, bolt_length);
            math_apply_axis_rotation_to_quat(scratch, scratch, g_hero.basis[1], angle1);
            math_apply_axis_rotation_to_quat(scratch, scratch, g_hero.basis[2], angle0);
            qcopy(g_tether_l04_nodes[k].points, hit_buf.q);
            bend_sign = 1.0f;
            FastVecAdd(&g_tether_l04_nodes[k].points[1], hit_buf.q, scratch);
            for (j1 = 2; j1 < 5; j1++) {
                FastVecSub(hit_buf.q + 4, &g_tether_l04_segment_headers[k].points[j1 - 1], g_camera_l04.pos);
                kf = math_random_float_range(DEG(10), DEG(55)) * bend_sign;
                bend_sign = -bend_sign;
                math_apply_axis_rotation_to_quat(scratch, scratch, hit_buf.q + 4, kf);
                FastVecAdd(g_tether_l04_nodes[k].points + j1, &g_tether_l04_segment_headers[k].points[j1 - 1], scratch);
            }
        } else {
            for (j2 = 1; j2 < 5; j2++) {
                jitter_point = jitter[j2];
                FastVecSub(jitter_point, g_tether_l04_nodes[k].points + j2, &g_tether_l04_segment_headers[k].points[j2 - 1]);
                jitter_point[0] = jitter_point[0] + math_random_signed_float_range(0.0f, 0.1f);
                jitter_point[1] = jitter_point[1] + math_random_signed_float_range(0.0f, 0.1f);
                jitter_point[2] = jitter_point[2] + math_random_signed_float_range(0.0f, 0.1f);
            }
            qcopy(g_tether_l04_nodes[k].points, hit_buf.q);
            for (j2 = 1; j2 < 5; j2++)
                FastVecAdd(g_tether_l04_nodes[k].points + j2, &g_tether_l04_segment_headers[k].points[j2 - 1], jitter[j2]);
            {
                int x = g_tether_x_offsets_l04[k];
                int y = g_tether_slot_timers_l04[k];
                if (x < y)
                    x = y - x;
                else
                    x = x - y;
                kf = IntToFloat(x);
                kf = kf / IntToFloat(0xF);
            }
            {
                fade = FloatToInt((1.0f - kf) * 32.0f);
                g_tether_l04_fade_table[k] = fade;
            }
        }
    }
    {
        angle0 = math_random_signed_float_range(DEG(30), DEG(60));
        angle1 = math_random_float_range(-DEG(30), DEG(60));
        FastVecScale(scratch, direction, g_tether_l04_vec_scale);
        math_apply_axis_rotation_to_quat(scratch, scratch, g_hero.basis[1], angle1);
        math_apply_axis_rotation_to_quat(scratch, scratch, g_hero.basis[2], angle0);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        spark_size = math_random_float_range(0.2f, 0.6f);
        part_spawn_ground_effect(tether, 0xF, spark_size * 0.3f, spark_size, g_beam_halo_color_l04 | 0x7F000000, 0, spin, scratch, 0.0f, 1);
        spin = -spin;
        part_spawn_ground_effect(tether, 0xF, spark_size * 0.15f, spark_size * 0.5f, 0x307F7F7F, 0, spin, scratch, 0.0f, 1);
        spin = math_random_int_range(1, 8);
        if (math_random_int_below(2) != 0)
            spin = -spin;
        spark_size = math_random_float_range(0.15f, 3.0f);
        part_spawn_ground_effect(tether->end, 0xC, spark_size * 0.1f, spark_size, g_beam_halo_color_l04 | 0x7F000000, 0, spin, &g_zero_vector_l04, 0.0f, 1);
    }
}

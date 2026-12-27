#include "common.h"
#include "structs/path.h"
#include "structs/cuboid.h"
#include "structs/level_chunks.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "moby_classes.h"
#include "pvars/tribe_fighter.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/collision.h"
#include "game/particles.h"

/* tribe_fighter_update_pal, the PAL copy of tribe_fighter_update: the same C at 50 Hz. Animation
   blend frames and the 0x260 timer are scaled by PAL_FRAMES(x) (constants folded:
   10 -> 8, 30 -> 25, 40 -> 33, the 300 timer limit -> 250), per-frame speeds are x6/5 and
   per-frame accelerations x36/25; the 15-degree facing test stays, the shared vector scale
   0.5f becomes 0.6f and the two 11.0f animation-frame tests become 14.0f and 12.0f.
   PAL-own callees take their func_PAL_ names. */

/* tribe_fighter_update: the level's two-switch AI update (state 0x95, then animation state 0x20).
   Built -G8 -g in its own unit: g_tribe_fighter_spark_color_a/0FF8/0FFC are $gp-relative in ordinary flow,
   while the incomplete sda arrays below keep retail's lui form outside delay slots (and the
   $gp store of g_active_rider_count inside one). -g supplies the pre-div.s nop pair.
   The moby table base is read-only here; its const qualifier lets sched1 order the
   0x548 load before the 0x290 store as retail does. */

/* The hero block at g_hero; 0x80 is the position read as g_hero_position elsewhere. */

extern u8 *const g_moby_pool_start_l11[] __attribute__((sda));
extern Cuboid *g_cuboids_l11[] __attribute__((sda));
extern void *g_moby_group_lists_l11[];
extern LevelPath *g_paths_l11[];
extern LevelChunks g_level_chunks_l11;
extern s32 g_active_rider_count[] __attribute__((sda));
extern s32 g_moby_group_count_l11 __attribute__((sda));
extern s32 g_tribe_fighter_spark_color_a __attribute__((sda));
extern s32 g_tribe_fighter_spark_color_b __attribute__((sda));
extern f32 g_tribe_fighter_spark_frame_scale __attribute__((sda));
extern Vec4 g_zero_vector_l11 __attribute__((sda));

extern void anim_start_blended_pal(u8 *a0, u32 a1, u32 a2, u32 a3);
extern s32 jobian_lieutenant_update_pal(u8 *);
extern s32 moby_step_controller_pal(u8 *, void *, f32);
extern s32 path_follow_nodes_pal(u8 *, void *);
extern int moby_turn_toward_target_l01_pal(u8 *, void *);
extern s32 moby_turn_toward_target_and_step_pal(u8 *, void *, f32);
extern s32 math_is_value_within_step_pal(u8 *, f32);
extern char *SpawnStateVectorMoby(u8 *, f32 *, f32 *, f32);
extern void *part_spawn_ground_effect(void *, u32, u32, u32, s32, void *, f32, f32, f32, s32);
extern int coll_sweep_from_object(void *, void *, s32, f32, f32, f32, s32, s32, s32);
extern void SetDeathBits_pal(u8 *, s32, s32);
extern void part_spawn_explosion_with_sparks_pal(u8 *, void *, f32, f32, s32);
extern s32 tribesman_tick_linked_clock(u8 *);
extern void saur_beast_prepare_two_stage_anim_pal(u8 *arg0);
extern int saur_beast_walk_to_target_pal(u8 *object, void *target, f32 desiredHeading, f32 speed, f32 stopDistance, f32 margin);

/* Updates one of the Joba tribe fighters (a sibling of the Tribesman). It picks animations
   from its mode, chases and faces the hero, throws spark shots, rides or follows a linked
   partner, and removes itself when it is done (PAL: 50 Hz timings). */
void tribe_fighter_update_pal(Moby *moby) {
    f32 work_vec[4] __attribute__((aligned(16)));
    f32 offset_vec[4] __attribute__((aligned(16)));
    f32 start_vec[4] __attribute__((aligned(16)));
    f32 end_vec[4] __attribute__((aligned(16)));
    TribeFighterVars *vars;
    f32 start_z;
    f32 max_turn;
    f32 turn_angle;
    s32 phase;
    f32 best_distance;
    s32 node_idx;
    s32 nearest_node;
    f32 node_distance;
    s32 hit_flags;
    Moby *partner;
    Moby *saddle;
    Moby *hurt_effect;
    Moby *rider;
    u8 *rider_vars;
    f32 tilt_angle;
    f32 ground_distance;
    f32 ground_distance2;
    s32 flag;
    s32 roll;
    Moby *target_moby;
    u8 partner_frame;
    LevelPath *path_a;
    f32 dist_to_start_a;
    LevelPath *path_b;
    f32 dist_to_start_b;
    u8 group_id;
    u16 *group_cursor;
    u8 *moby_table;
    Moby *group_member;
    TribeFighterVars *member_vars;
    f32 member_distance;
    Moby *linked;
    u8 *linked_vars;
    Moby *linked_moby;
    u8 *linked_moby2;
    s32 *patrol_point;
    s32 *patrol_point2;
    Moby *linked_moby3;
    s32 chance;
    f32 spark_size;
    f32 anim_frame;
    s32 spark_sign;
    f32 spark_size2, anim_frame2;
    f32 anim_frame3;
    s32 spark_sign2;

    if (g_level_chunks_l11.current != 0)
        return;
    if (g_hero.state.current == HERO_STATE_STAND_STILL && moby->behavior != TRIBE_FIGHTER_WAS_HIT)
        return;
    start_z = moby->position[2];
    vars = moby->pvars;
    if (jobian_lieutenant_update_pal(moby) != 0) {
        DeleteMoby(moby);
        return;
    }
    switch (moby->behavior) {
    case 9:
        if (vec_distance_xy(moby->position, g_hero.motion.pos) < 6.0f) {
            max_turn = DEG(90);
            turn_angle = fast_subtract_rotations(fast_arc_tan(g_hero.moby->position[0] - moby->position[0],
                                            g_hero.moby->position[1] - moby->position[1]),
                              moby->rot[2]);
            if (flag_is_third_pending_set(moby) != 0)
                turn_angle = -turn_angle;
            if (turn_angle > max_turn)
                turn_angle = max_turn;
            else if (turn_angle < -max_turn)
                turn_angle = -max_turn;
            vars->joint4_turn.goal[2] = turn_angle;
        }
        if (g_hero.items[0].item_id != 0x41)
            moby->behavior = TRIBE_FIGHTER_IS_CALM;
        break;
    case TRIBE_FIGHTER_IS_CALM:
        if (flag_set_second_pending(moby) != 0)
            moby_set_controller_speed_limits(moby, 0.0022f, PAL_SPEED(PER_SEC(2.75f)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
        if (vars->zone == 2) {
            if (vars->escape_path != -1) {
                if (moby->next_seq != 3)
                    anim_start_blended_pal(moby, 3, 0, 0x8);
                moby_set_state(moby, TRIBE_FIGHTER_FOLLOWS_ESCAPE_PATH, TRIBE_FIGHTER_FIGHTS);
            }
            if (vars->linked_moby_3 != -1) {
                if (moby->next_seq != 3)
                    anim_start_blended_pal(moby, 3, 0, 0x8);
                moby_set_state(moby, TRIBE_FIGHTER_RUNS_TO_FLYER, TRIBE_FIGHTER_FIGHTS);
            } else if (vars->mood == 1) {
                if (moby->next_seq != 0xA)
                    anim_start_blended_pal(moby, 0xA, math_random_int_below(4), PAL_FRAMES(math_random_int_range(7, 0x14)));
                moby_set_state(moby, TRIBE_FIGHTER_TAUNTS, TRIBE_FIGHTER_FIGHTS);
            } else {
                if (vars->is_on_platform != 0) {
                    if (moby->next_seq != 2)
                        anim_start_blended_pal(moby, 2, 0, 0x8);
                    moby_set_state(moby, TRIBE_FIGHTER_TAUNTS, TRIBE_FIGHTER_WARNS);
                } else {
                    vars->has_shot = 1;
                    if (moby->next_seq != 2)
                        anim_start_blended_pal(moby, 2, 0, 0x21);
                    moby_set_state(moby, TRIBE_FIGHTER_TAUNTS, TRIBE_FIGHTER_WARNS);
                }
            }
        } else if (vars->was_hit != 0) {
            if (vars->ride_path != -1) {
                phase = vars->bump_count;
                if (phase == 1) {
                    if (moby->next_seq != 9)
                        anim_start_blended_pal(moby, 9, 0, PAL_FRAMES(math_random_int_range(5, 0xF)));
                    moby_set_state(moby, TRIBE_FIGHTER_STARTS_PATH, -1);
                } else if (phase >= 2) {
                    if (moby->next_seq != 3)
                        anim_start_blended_pal(moby, 3, 0, PAL_FRAMES(math_random_int_range(5, 0xF)));
                    moby_set_state(moby, TRIBE_FIGHTER_FOLLOWS_RIDE_PATH, -1);
                    moby_set_controller_speed_limits(moby, PAL_ACCEL(PER_SEC_SQ(14)), PAL_SPEED(PER_SEC(7)), 0.004886923f, PAL_SPEED(DEG_PER_SEC(900)));
                }
            }
            if (vars->linked_moby_3 != -1) {
                if (moby->next_seq != 3)
                    anim_start_blended_pal(moby, 3, 0, 0x8);
                moby_set_state(moby, TRIBE_FIGHTER_RUNS_TO_FLYER, TRIBE_FIGHTER_FIGHTS);
            }
            if ((u16)(vars->zone - 1) < 2) {
                if (vars->mood == 1) {
                    if (moby->next_seq != 0xA)
                        anim_start_blended_pal(moby, 0xA, 0, PAL_FRAMES(math_random_int_range(0xA, 0x14)));
                    moby_set_state(moby, TRIBE_FIGHTER_TAUNTS, TRIBE_FIGHTER_FIGHTS);
                } else if (vars->is_on_platform != 0) {
                    if (moby->next_seq != 2)
                        anim_start_blended_pal(moby, 2, 0, 0x21);
                    moby_set_state(moby, TRIBE_FIGHTER_TAUNTS, TRIBE_FIGHTER_WARNS);
                } else {
                    vars->has_shot = 1;
                    if (moby->next_seq != 2)
                        anim_start_blended_pal(moby, 2, 0, 0x8);
                    moby_set_state(moby, TRIBE_FIGHTER_TAUNTS, TRIBE_FIGHTER_WARNS);
                }
            }
            vars->was_hit = 0;
        }
        break;
    case TRIBE_FIGHTER_IS_ALERT:
        if (flag_set_second_pending(moby) != 0) {
            moby_set_controller_speed_limits(moby, 0.0022f, PAL_SPEED(PER_SEC(2.75f)), PAL_ACCEL(PER_SEC_SQ(DEG(780))), PAL_SPEED(DEG_PER_SEC(1020)));
            vars->unk_12C = 6.0f;
        }
        if ((u16)(vars->zone - 1) < 2) {
            if (vars->escape_path != -1) {
                if (moby->next_seq != 3)
                    anim_start_blended_pal(moby, 3, 0, 0x8);
                best_distance = 100.0f;
                moby_set_state(moby, TRIBE_FIGHTER_FOLLOWS_ESCAPE_PATH, TRIBE_FIGHTER_FIGHTS);
                node_idx = 0;
                nearest_node = 0;
                for (; node_idx < g_paths_l11[vars->escape_path]->count; ) {
                    node_distance = vec_distance_xy(moby->position, &g_paths_l11[vars->escape_path]->points[node_idx].x);
                    if (node_distance < best_distance) {
                        best_distance = node_distance;
                        nearest_node = node_idx;
                    }
                    node_idx++;
                }
                path_set_follower_nodes(moby, g_paths_l11[vars->escape_path], -1, nearest_node);
            }
            if (vars->linked_moby_3 != -1) {
                if (moby->next_seq != 3)
                    anim_start_blended_pal(moby, 3, 0, 0x8);
                moby_set_state(moby, TRIBE_FIGHTER_RUNS_TO_FLYER, TRIBE_FIGHTER_FIGHTS);
            } else if (vars->mood == 1) {
                if (moby->next_seq != 0xA)
                    anim_start_blended_pal(moby, 0xA, math_random_int_below(4), PAL_FRAMES(math_random_int_range(7, 0x14)));
                moby_set_state(moby, TRIBE_FIGHTER_TAUNTS, TRIBE_FIGHTER_FIGHTS);
            } else {
                vars->has_shot = 1;
                if (moby->next_seq != 2)
                    anim_start_blended_pal(moby, 2, 0, 0x21);
                moby_set_state(moby, TRIBE_FIGHTER_TAUNTS, TRIBE_FIGHTER_WARNS);
            }
        }
        break;
    case TRIBE_FIGHTER_FIGHTS:
        if (flag_set_second_pending(moby) != 0)
            moby_set_controller_speed_limits(moby, PAL_ACCEL(PER_SEC_SQ(14)), PAL_SPEED(PER_SEC(7)), PAL_ACCEL(PER_SEC_SQ(DEG(780))), PAL_SPEED(DEG_PER_SEC(1020)));
        if ((u16)(vars->zone - 1) >= 2 && moby->state != TRIBE_FIGHTER_RUNS_TO_FLYER && math_random_int_below(4) == 1) {
            moby->anim_speed = 1.0f;
            if (moby->next_seq != 2)
                anim_start_blended_pal(moby, 2, 0, 0x8);
            moby_set_state(moby, TRIBE_FIGHTER_STANDS, TRIBE_FIGHTER_IS_ALERT);
            vars->bump_count = 0;
            vars->attack_delay = PAL_FRAMES(math_random_int_range(0x244, 0x258));
        }
        if (g_hero.state.current == HERO_STATE_RIDE && vars->ride_path != -1) {
            if (moby->next_seq != 3)
                anim_start_blended_pal(moby, 3, 0, PAL_FRAMES(math_random_int_range(5, 0xF)));
            moby_set_state(moby, TRIBE_FIGHTER_FOLLOWS_RIDE_PATH, TRIBE_FIGHTER_SEES_GRIND);
            moby_set_controller_speed_limits(moby, PAL_ACCEL(PER_SEC_SQ(14)), PAL_SPEED(PER_SEC(7)), 0.004886923f, PAL_SPEED(DEG_PER_SEC(900)));
        }
        break;
    case TRIBE_FIGHTER_SEES_GRIND:
        if (g_hero.state.current != HERO_STATE_RIDE) {
            if (vars->linked_moby_3 != -1) {
                if (moby->next_seq != 3)
                    anim_start_blended_pal(moby, 3, 0, 0x8);
                moby_set_state(moby, TRIBE_FIGHTER_RUNS_TO_FLYER, TRIBE_FIGHTER_FIGHTS);
            } else {
                if (moby->next_seq != 0xA)
                    anim_start_blended_pal(moby, 0xA, 0, 0x8);
                moby_set_state(moby, TRIBE_FIGHTER_TAUNTS, TRIBE_FIGHTER_FIGHTS);
            }
        }
        break;
    case TRIBE_FIGHTER_WAS_HIT:
        if (vars->info.health > 0.0f)
            moby_step_controller_pal(moby, moby->position, fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                                                           g_hero.motion.pos[1] - moby->position[1]));
        hit_flags = moby_dispatch_action_by_kind(moby, &vars->reaction.fade.timer);
        if (hit_flags & 1) {
            DeleteMoby(vars->child_278);
            g_active_rider_count[0] = g_active_rider_count[0] - 1;
            SetDeathBits_pal(moby, 0, 3);
            part_queue_moby_for_glow(moby, 0, 0);
            return;
        }
        if (hit_flags & 2) {
            vars->info.hit_timer = 0;
            if ((u16)(vars->zone - 1) < 2) {
                if (moby->next_seq != 3)
                    anim_start_blended_pal(moby, 3, 0, 0x8);
                moby_set_state(moby, TRIBE_FIGHTER_CHASES, TRIBE_FIGHTER_FIGHTS);
                if (vec_distance_xy(moby->position, g_hero.motion.pos) < 6.5f &&
                    FastDiffRots(moby->rot[2], fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                                                                     g_hero.motion.pos[1] - moby->position[1])) < DEG(35)) {
                    if (moby->next_seq != 5)
                        anim_start_blended_pal(moby, 5, 1, 3);
                    moby_set_controller_speed_limits(moby, PAL_ACCEL(PER_SEC_SQ(14)), PAL_SPEED(PER_SEC(7)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
                    moby_set_state(moby, TRIBE_FIGHTER_HITS, TRIBE_FIGHTER_FIGHTS);
                }
            } else if (vars->ride_path != -1) {
                if (moby->next_seq != 3)
                    anim_start_blended_pal(moby, 3, 0, PAL_FRAMES(math_random_int_range(5, 0xF)));
                moby_set_state(moby, TRIBE_FIGHTER_FOLLOWS_RIDE_PATH, TRIBE_FIGHTER_IS_CALM);
                moby_set_controller_speed_limits(moby, PAL_ACCEL(PER_SEC_SQ(14)), PAL_SPEED(PER_SEC(7)), 0.004886923f, PAL_SPEED(DEG_PER_SEC(900)));
            } else {
                if (moby->next_seq != 0)
                    anim_start_blended_pal(moby, 0, 0, 0x8);
                moby_set_state(moby, TRIBE_FIGHTER_STANDS, TRIBE_FIGHTER_IS_ALERT);
                vars->attack_delay = PAL_FRAMES(math_random_int_range(0x244, 0x258));
            }
        }
        break;
    case TRIBE_FIGHTER_WARNS:
        if (flag_set_second_pending(moby) != 0)
            moby_set_controller_speed_limits(moby, PAL_ACCEL(PER_SEC_SQ(14)), PAL_SPEED(PER_SEC(7)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
        if (vars->mood == 1) {
            if (moby->next_seq != 3)
                anim_start_blended_pal(moby, 3, 0, 0x8);
            moby_set_state(moby, TRIBE_FIGHTER_CHASES, TRIBE_FIGHTER_FIGHTS);
            if (vars->escape_path != -1) {
                if (moby->next_seq != 3)
                    anim_start_blended_pal(moby, 3, 0, 0x8);
                moby_set_state(moby, TRIBE_FIGHTER_FOLLOWS_ESCAPE_PATH, TRIBE_FIGHTER_FIGHTS);
            }
        }
        if ((u16)(vars->zone - 1) >= 2) {
            if (moby->next_seq != 0xB)
                anim_start_blended_pal(moby, 0xB, 0, 0x19);
            moby_set_state(moby, TRIBE_FIGHTER_STANDS, TRIBE_FIGHTER_IS_ALERT);
            vars->attack_delay = PAL_FRAMES(math_random_int_range(0x244, 0x258));
            vars->bump_count = 0;
        }
        break;
    case TRIBE_FIGHTER_RIDES:
        if ((void *)vars->child_278 != 0)
            moby_copy_joint_transform_to_object(moby, vars->child_278, 1, 0);
        partner = vars->mount;
        qcopy(moby->position, partner->position);
        qcopy(moby->rot, partner->rot);
        saddle = vars->child_280;
        qcopy(saddle->position, moby->position);
        qcopy(saddle->rot, moby->rot);
        qcopy(saddle->position, moby->position);
        saddle->position[2] = saddle->position[2] + 0.65f;
        if (vars->is_startled == 0) {
            part_spawn_explosion_with_sparks_pal(moby, vars->child_278->position, 0.5f, 3.0f, -1);
            DeleteMoby(vars->child_278);
            DeleteMoby(vars->child_280);
            *(s32 *)(vars->mount->pvars + 0x27C) = 0;
            moby_set_state(moby, TRIBE_FIGHTER_JUMPS_OFF, TRIBE_FIGHTER_FALLS_OFF);
        } else if (tribesman_tick_linked_clock(moby) != 0) {
            part_spawn_explosion_with_sparks_pal(moby, vars->child_278->position, 0.5f, 3.0f, -1);
            DeleteMoby(vars->child_278);
            DeleteMoby(vars->child_280);
            *(s32 *)(vars->mount->pvars + 0x27C) = 0;
            if (moby->next_seq != 0)
                anim_start_blended_pal(moby, 0, 0, 0);
            moby_set_state(moby, TRIBE_FIGHTER_IS_THROWN_OFF, TRIBE_FIGHTER_FALLS_OFF);
        }
        break;
    case TRIBE_FIGHTER_FALLS_OFF:
        if (flag_set_second_pending(moby) != 0) {
            hurt_effect = CreateMoby(0x9AC);
            vars->child_29C = hurt_effect;
            if (hurt_effect != 0) {
                hurt_effect->update_dist = moby->update_dist;
                vars->child_29C->draw_dist = (u16)moby->draw_dist;
                (((u8 *)vars->child_29C))[0x31] = 1;
                vars->child_29C->light = moby->light;
                refresh_moby_spatial_bounds(vars->child_29C);
                vars->child_29C->collision = 0;
                moby_copy_joint_transform_to_object(moby, vars->child_29C, 3, 0);
                vars->has_shot = 1;
                moby->rot[0] = 0.0f;
                moby->rot[1] = 0.0f;
                euler_rotation_basis(moby->rot_rows, moby->rot);
            } else {
                DeleteMoby(moby);
                return;
            }
        }
        break;
    case TRIBE_FIGHTER_IS_FLYING:
        vars->has_shot = 0;
        rider = g_moby_pool_start_l11[0] + (vars->linked_moby_3 << 8);
        rider_vars = rider->pvars;
        if (moby->state != TRIBE_FIGHTER_FLIES) {
            moby_step_controller_pal(moby, moby->position, fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                                                           g_hero.motion.pos[1] - moby->position[1]));
            tilt_angle = fast_arc_tan(vec_distance_xy(moby->position, g_hero.motion.near_ground_point),
                                 g_hero.motion.near_ground_point[2] - moby->position[2]);
            build_axis_rotation_quaternion(rider_vars + 0x10, 1, -tilt_angle);
        }
        moby->position[0] = rider->position[0];
        moby->position[1] = rider->position[1];
        moby->position[2] = rider->position[2] + 1.5f;
        euler_rotation_basis(rider->rot_rows, moby->rot);
        if ((u16)(vars->zone - 1) >= 2 && moby->state != TRIBE_FIGHTER_RISES) {
            if (moby->next_seq != 0)
                anim_start_blended_pal(moby, 0, 0, 0x8);
            anim_start_blended_pal(rider, 0, 0, 0x8);
            moby_set_state(moby, TRIBE_FIGHTER_FLIES, -1);
        }
        if (moby->state == TRIBE_FIGHTER_FLIES && vars->zone == 2) {
            if (moby->next_seq != 0)
                anim_start_blended_pal(moby, 0, 0, 0x8);
            moby_set_state(moby, TRIBE_FIGHTER_HOVERS, -1);
            anim_start_blended_pal(rider, 1, 0, 0x8);
        }
        break;
    }

    switch (moby->state) {
    case TRIBE_FIGHTER_SITS:
        break;
    case TRIBE_FIGHTER_JUMPS_OFF:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            moby->flags |= MOBY_IS_TARGET | MOBY_TAKES_HITS;
            moby->collision = moby->pclass->collision;
            moby_set_state(moby, TRIBE_FIGHTER_STANDS, TRIBE_FIGHTER_IS_ALERT);
            if (vars->attack_delay < 0xFA)
                vars->attack_delay = PAL_FRAMES(math_random_int_range(0x1E0, 0x258));
            if (moby->next_seq != 1)
                anim_start_blended_pal(moby, 1, 0, 0x8);
        }
        ground_distance = moby_get_anim_value(moby);
        if (ground_distance >= 10.0f)
            moby->position[2] = coll_probe_ground_height_below(moby->position, 0, 0.5f);
        if (ground_distance >= 1.5f && ground_distance <= 17.0f) {
            work_vec[0] = FastCos(moby->rot[2] + DEG(180)) * 0.15f;
            work_vec[1] = FastSin(moby->rot[2] + DEG(180)) * 0.15f;
            work_vec[2] = 0.0f;
            FastVecAdd(moby->position, moby->position, work_vec);
            offset_vec[0] = FastCos(moby->rot[2] + DEG(90)) * 0.05f;
            offset_vec[1] = FastSin(moby->rot[2] + DEG(90)) * 0.05f;
            offset_vec[2] = 0.0f;
            FastVecAdd(moby->position, moby->position, offset_vec);
        }
        break;
    case TRIBE_FIGHTER_IS_THROWN_OFF:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            moby->flags |= MOBY_IS_TARGET | MOBY_TAKES_HITS;
            moby->collision = moby->pclass->collision;
            moby_set_state(moby, TRIBE_FIGHTER_STANDS, TRIBE_FIGHTER_IS_ALERT);
            if (vars->attack_delay < 0xFA)
                vars->attack_delay = PAL_FRAMES(math_random_int_range(0x1E0, 0x258));
            if (moby->next_seq != 1)
                anim_start_blended_pal(moby, 1, 0, 0x8);
        }
        ground_distance2 = moby_get_anim_value(moby);
        if (ground_distance2 >= 10.0f)
            moby->position[2] = coll_probe_ground_height_below(moby->position, 0, 0.5f);
        if (ground_distance2 >= 1.5f && ground_distance2 <= 17.0f) {
            work_vec[0] = FastCos(moby->rot[2] + DEG(180)) * 0.15f;
            work_vec[1] = FastSin(moby->rot[2] + DEG(180)) * 0.15f;
            work_vec[2] = 0.0f;
            offset_vec[0] = FastCos(moby->rot[2] + DEG(90)) * 0.05f;
            offset_vec[1] = FastSin(moby->rot[2] + DEG(90)) * 0.05f;
            offset_vec[2] = 0.0f;
            qcopy(start_vec, moby->position);
            FastVecAdd(start_vec, moby->position, offset_vec);
            FastVecAdd(start_vec, moby->position, work_vec);
            moby_move_over_ground(moby, moby->position, start_vec, 0.5f, 0.55f, 0.5f, DEG(30), 0);
        }
        break;
    case TRIBE_FIGHTER_TALKS:
        if (vars->partner != 0) {
            flag = vars->partner_kind;
            if (flag == 1 && moby->seq == 0xD) {
                roll = math_random_int_below(0xC8);
                if (roll == flag) {
                    if (moby->next_seq != 0xC)
                        anim_start_blended_pal(moby, 0xC, 0, 0x19);
                    if (math_random_int_below(3) == roll && moby->next_seq != 0xB)
                        anim_start_blended_pal(moby, 0xB, 0, 0x19);
                }
            }
            if ((u8)(moby->seq - 0xB) < 2 && (moby->anim_flags & MOBY_ANIM_ENDED)) {
                if (moby->next_seq != 0xE)
                    anim_start_blended_pal(moby, 0xE, 0, 0x19);
                target_moby = vars->partner;
                if (target_moby->oclass == MOBY_CLASS_TRIBE_FIGHTER) {
                    *(s32 *)(target_moby->pvars + 0x540) = 1;
                    vars->partner_kind = 2;
                }
            }
            if (moby->seq == 0xE && (moby->anim_flags & MOBY_ANIM_ENDED)) {
                if (moby->next_seq != 0xF)
                    anim_start_blended_pal(moby, 0xF, 0, 0x19);
                if (vars->partner_kind == 1 && moby->next_seq != 0xD)
                    anim_start_blended_pal(moby, 0xD, 0, 0x19);
            }
            if (vars->partner_kind == 1 && moby->seq == 0xF && moby->next_seq != 0xE)
                anim_start_blended_pal(moby, 0xE, 0, 0x11);
            if (vars->partner_kind == 3) {
                partner_frame = (((u8 *)vars->partner))[0x42];
                if (partner_frame == 0xE && moby->next_seq != partner_frame)
                    anim_start_blended_pal(moby, 0xE, 0, 0x1D);
            }
        }
        break;
    case TRIBE_FIGHTER_STARTS_PATH:
        vars->has_shot = 1;
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_state(moby, TRIBE_FIGHTER_FOLLOWS_RIDE_PATH, -1);
            if (moby->next_seq != 4)
                anim_start_blended_pal(moby, 4, 0, 0x19);
            vars->has_shot = 0;
        }
        break;
    case TRIBE_FIGHTER_FOLLOWS_RIDE_PATH:
        if (path_follow_nodes_pal(moby, g_paths_l11[vars->ride_path]) != 0) {
            moby_set_state(moby, TRIBE_FIGHTER_ENDS_PATH, -1);
            if (moby->next_seq != 9)
                anim_start_blended_pal(moby, 9, 0, 0x11);
        }
        break;
    case TRIBE_FIGHTER_ENDS_PATH:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            moby_set_controller_speed_limits(moby, 0.0022f, PAL_SPEED(PER_SEC(2.75f)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
            if (moby_count_group_not_in_state(moby->group, -1) >= 2) {
                vars->partner = moby_find_linked_object(moby);
                moby_set_state(moby, TRIBE_FIGHTER_TURNS_TO_GROUP, -1);
                if (moby->next_seq != 0xD)
                    anim_start_blended_pal(moby, 0xD, 0, 0x19);
                vars->partner_kind = 1;
                if ((((u8 *)vars->partner))[0x42] == 0xD) {
                    if (moby->next_seq != 0xF)
                        anim_start_blended_pal(moby, 0xF, 0, 0x19);
                    vars->partner_kind = 2;
                }
            }
        }
        break;
    case TRIBE_FIGHTER_TURNS_TO_GROUP:
        moby_step_controller_pal(moby, moby->position, fast_arc_tan(vars->partner->position[0] - moby->position[0],
                                                       vars->partner->position[1] - moby->position[1]));
        if (FastDiffRots(moby->rot[2], fast_arc_tan(vars->partner->position[0] - moby->position[0],
                                                              vars->partner->position[1] - moby->position[1])) < 0.087266475f)
            moby_set_state(moby, TRIBE_FIGHTER_TALKS, -1);
        break;
    case TRIBE_FIGHTER_FOLLOWS_ENTER_PATH:
        moby_set_controller_speed_limits(moby, 0.0022f, PAL_SPEED(PER_SEC(2.75f)), PAL_ACCEL(PER_SEC_SQ(DEG(780))), PAL_SPEED(DEG_PER_SEC(1020)));
        if (path_follow_nodes_pal(moby, g_paths_l11[vars->enter_path]) != 0) {
            moby_set_state(moby, TRIBE_FIGHTER_PAUSES, -1);
            if (moby->next_seq != 1)
                anim_start_blended_pal(moby, 1, 0, 0x11);
        }
        break;
    case TRIBE_FIGHTER_PAUSES:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            path_a = g_paths_l11[vars->enter_path];
            dist_to_start_a = vec_distance_xy(moby->position, path_a->points);
            if (vec_distance_xy(moby->position, (unsigned char *)((u8 *)path_a + (path_a->count) * 16)) < dist_to_start_a)
                path_set_follower_nodes(moby, g_paths_l11[vars->enter_path], 0, path_a->count - 1);
            else
                path_set_follower_nodes(moby, g_paths_l11[vars->enter_path], path_a->count - 1, 0);
            moby_set_state(moby, TRIBE_FIGHTER_FOLLOWS_ENTER_PATH, -1);
            if (moby->next_seq != 4)
                anim_start_blended_pal(moby, 4, 0, 0x11);
        }
        break;
    case TRIBE_FIGHTER_STANDS:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (moby->next_seq != 4)
                anim_start_blended_pal(moby, 4, 0, 0x11);
            moby_set_state(moby, TRIBE_FIGHTER_WANDERS, -1);
            if (vars->exit_path != -1)
                moby_set_state(moby, TRIBE_FIGHTER_FOLLOWS_EXIT_PATH, -1);
        }
        break;
    case TRIBE_FIGHTER_WANDERS:
        moby_turn_toward_target_l01_pal(moby, vars->target);
        if (vec_distance_xy(moby->position, vars->target) < 2.0f) {
            moby_set_state(moby, TRIBE_FIGHTER_ENDS_WANDER, -1);
            if (moby->next_seq != 9)
                anim_start_blended_pal(moby, 9, 0, 0x11);
        }
        break;
    case TRIBE_FIGHTER_FOLLOWS_EXIT_PATH:
        moby_set_controller_speed_limits(moby, 0.0022f, PAL_SPEED(PER_SEC(2.75f)), PAL_ACCEL(PER_SEC_SQ(DEG(780))), PAL_SPEED(DEG_PER_SEC(1020)));
        if (path_follow_nodes_pal(moby, g_paths_l11[vars->exit_path]) != 0) {
            moby_set_state(moby, TRIBE_FIGHTER_PAUSES_ON_EXIT_PATH, -1);
            if (moby->next_seq != 9)
                anim_start_blended_pal(moby, 9, 0, 0x11);
        }
        break;
    case TRIBE_FIGHTER_PAUSES_ON_EXIT_PATH:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            path_b = g_paths_l11[vars->exit_path];
            dist_to_start_b = vec_distance_xy(moby->position, path_b->points);
            if (vec_distance_xy(moby->position, (unsigned char *)((u8 *)path_b + (path_b->count) * 16)) < dist_to_start_b)
                path_set_follower_nodes(moby, g_paths_l11[vars->exit_path], 0, path_b->count - 1);
            else
                path_set_follower_nodes(moby, g_paths_l11[vars->exit_path], path_b->count - 1, 0);
            moby_set_state(moby, TRIBE_FIGHTER_FOLLOWS_EXIT_PATH, -1);
            if (moby->next_seq != 4)
                anim_start_blended_pal(moby, 4, 0, 0x11);
        }
        break;
    case TRIBE_FIGHTER_CHASES:
        if (vars->home_cuboid != -1) {
            moby_set_state(moby, TRIBE_FIGHTER_RUNS_TO_POST, -1);
        } else if (vec_distance_xy(moby->position, g_hero.motion.pos) < 3.5f &&
                   FastDiffRots(moby->rot[2], fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                                                                    g_hero.motion.pos[1] - moby->position[1])) < DEG(20)) {
            if (moby->next_seq != 5)
                anim_start_blended_pal(moby, 5, 0, 5);
            moby_set_controller_speed_limits(moby, PAL_ACCEL(PER_SEC_SQ(14)), PAL_SPEED(PER_SEC(7)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
            moby_set_state(moby, TRIBE_FIGHTER_SHOOTS, TRIBE_FIGHTER_FIGHTS);
        } else if (vec_distance_xy(moby->position, g_hero.motion.pos) < 3.5f) {
            moby_step_controller_pal(moby, moby->position, fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                                                           g_hero.motion.pos[1] - moby->position[1]));
        } else if (vars->has_route != 0) {
            if (saur_beast_walk_to_target_pal(moby, g_hero.motion.pos, moby->rot[2], 7.0f, 0.25f, vars->margin) != 0) {
                group_id = moby->group;
                if (g_moby_group_count_l11 >= group_id && moby_count_group_not_in_state(group_id, -1) >= 2) {
                    moby_table = g_moby_pool_start_l11[0];
                    group_cursor = g_moby_group_lists_l11[moby->group];
                    do {
                        group_member = moby_table + ((*group_cursor & 0x7FFF) << 8);
                        member_vars = group_member->pvars;
                        if (member_vars->mood == 0) {
                            member_distance = vec_distance_xy(group_member->position, g_hero.motion.pos);
                            if (member_distance < vec_distance_xy(moby->position, g_hero.motion.pos) && member_vars->info.health > 0.0f) {
                                member_vars->mood = 1;
                                vars->mood = 0;
                                if (moby->next_seq != 2)
                                    anim_start_blended_pal(moby, 2, 0, 0x8);
                                moby_set_state(moby, TRIBE_FIGHTER_TAUNTS, TRIBE_FIGHTER_WARNS);
                            }
                            break;
                        }
                    } while (*(s16 *)group_cursor++ >= 0);
                }
            }
        } else {
            moby_turn_toward_target_and_step_pal(moby, g_hero.motion.pos, vars->margin);
        }
        break;
    case TRIBE_FIGHTER_RUNS_TO_POST:
        vars->has_shot = 0;
        moby_set_controller_speed_limits(moby, PAL_ACCEL(PER_SEC_SQ(14)), PAL_SPEED(PER_SEC(7)), 0.004886923f, 0.33510327f);
        vec_copy(work_vec, &((u8 *)g_cuboids_l11[0])[(vars->home_cuboid << 7) + 0x30]);
        moby_turn_toward_target_l01_pal(moby, work_vec);
        if (vec_distance_xy(moby->position, work_vec) < 1.5f) {
            if (moby->next_seq != 0x12)
                anim_start_blended_pal(moby, 0x12, 0, 0xD);
            moby_set_controller_speed_limits(moby, PAL_ACCEL(PER_SEC_SQ(14)), PAL_SPEED(PER_SEC(7)), PAL_ACCEL(DEG_PER_SEC_SQ(740)), 0.33510327f);
            moby_set_state(moby, TRIBE_FIGHTER_CHARGES_SHOT, TRIBE_FIGHTER_FIGHTS);
        }
        if (vec_distance_xy(moby->position, g_hero.motion.pos) < 3.5f) {
            if (moby->next_seq != 5)
                anim_start_blended_pal(moby, 5, 0, 5);
            moby_set_controller_speed_limits(moby, PAL_ACCEL(PER_SEC_SQ(14)), PAL_SPEED(PER_SEC(7)), PAL_ACCEL(DEG_PER_SEC_SQ(740)), 0.33510327f);
            moby_set_state(moby, TRIBE_FIGHTER_HITS, TRIBE_FIGHTER_FIGHTS);
        }
        break;
    case TRIBE_FIGHTER_RUNS_TO_FLYER:
        linked = g_moby_pool_start_l11[0] + (vars->linked_moby_3 << 8);
        linked_vars = linked->pvars;
        if (linked->state != 5) {
            vec_spring_to_target(linked->rot, moby->rot, &vars->mount_velocity, PAL_ACCEL(DEG_PER_SEC(4)), PAL_ACCEL(DEG_PER_SEC(8)), PAL_SPEED(PER_SEC(DEG(360))));
            euler_rotation_basis(linked->rot_rows, linked->rot);
            linked->position[2] = linked->position[2] + ((*(f32 *)(linked_vars + 0x5C) - 1.2f) - linked->position[2]) * 0.11f;
        }
        moby_turn_toward_target_l01_pal(moby, linked->position);
        if (vec_distance_xy(moby->position, linked->position) < 1.5f && linked->state != 5) {
            linked->state = 6;
            moby->position[0] = linked->position[0];
            moby->position[1] = linked->position[1];
            moby->position[2] = linked->position[2] + 1.5f;
            vars->ride_height = linked->position[2] + 0.75f;
            if (moby->next_seq != 0)
                anim_start_blended_pal(moby, 0, 0, 0x15);
            moby_set_state(moby, TRIBE_FIGHTER_RISES, TRIBE_FIGHTER_IS_FLYING);
            moby->command = 1;
        }
        break;
    case TRIBE_FIGHTER_RISES:
        linked_moby = g_moby_pool_start_l11[0] + (vars->linked_moby_3 << 8);
        math_spring_float_to_goal(&linked_moby->position[2], &vars->mount_velocity, vars->ride_height, PAL_ACCEL(PER_SEC_SQ(1)), 0.0024f, PAL_SPEED(PER_SEC(2)));
        moby->position[2] = linked_moby->position[2] + 1.5f;
        if (math_fabs(linked_moby->position[2] - vars->ride_height) < 0.1f) {
            if (moby->next_seq != 0)
                anim_start_blended_pal(moby, 0, 0, 4);
            moby_set_state(moby, TRIBE_FIGHTER_HOVERS, -1);
            if (linked_moby->next_seq != 1)
                anim_start_blended_pal(linked_moby, 1, 0, 4);
        }
        if (FastDiffRots(moby->rot[2], fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                                                              g_hero.motion.pos[1] - moby->position[1])) < DEG_PER_SEC(900) &&
            linked_moby->next_seq != 1) {
            anim_start_blended_pal(linked_moby, 1, 0, 4);
            if (moby->next_seq != 0)
                anim_start_blended_pal(moby, 0, 0, 4);
        } else if (linked_moby->seq == 1) {
            if (math_is_value_within_step_pal(linked_moby, 6.0f) != 0 || math_is_value_within_step_pal(linked_moby, 12.0f) != 0 || math_is_value_within_step_pal(linked_moby, 0.0f) != 0) {
                moby_transform_joint_to_world(linked_moby, 1, work_vec);
                FastVecSub(offset_vec, g_hero.motion.near_ground_point, work_vec);
                vec_scale_to_length(offset_vec, offset_vec, 0.6f);
                SpawnStateVectorMoby(linked_moby, offset_vec, work_vec, 1.0f);
            } else if (math_is_value_within_step_pal(linked_moby, 3.0f) != 0 || math_is_value_within_step_pal(linked_moby, 9.0f) != 0 || math_is_value_within_step_pal(linked_moby, 15.0f) != 0) {
                moby_transform_joint_to_world(linked_moby, 0, work_vec);
                FastVecSub(offset_vec, g_hero.motion.near_ground_point, work_vec);
                vec_scale_to_length(offset_vec, offset_vec, 0.6f);
                SpawnStateVectorMoby(linked_moby, offset_vec, work_vec, 1.0f);
            }
        }
        break;
    case TRIBE_FIGHTER_HOVERS:
        linked_moby2 = g_moby_pool_start_l11[0] + (vars->linked_moby_3 << 8);
        if (math_is_value_within_step_pal(linked_moby2, 6.0f) != 0 || math_is_value_within_step_pal(linked_moby2, 12.0f) != 0 || math_is_value_within_step_pal(linked_moby2, 0.0f) != 0) {
            moby_transform_joint_to_world(linked_moby2, 1, work_vec);
            FastVecSub(offset_vec, g_hero.motion.near_ground_point, work_vec);
            vec_scale_to_length(offset_vec, offset_vec, 0.6f);
            SpawnStateVectorMoby(linked_moby2, offset_vec, work_vec, 1.0f);
        } else if (math_is_value_within_step_pal(linked_moby2, 3.0f) != 0 || math_is_value_within_step_pal(linked_moby2, 9.0f) != 0 || math_is_value_within_step_pal(linked_moby2, 15.0f) != 0) {
            moby_transform_joint_to_world(linked_moby2, 0, work_vec);
            FastVecSub(offset_vec, g_hero.motion.near_ground_point, work_vec);
            vec_scale_to_length(offset_vec, offset_vec, 0.6f);
            SpawnStateVectorMoby(linked_moby2, offset_vec, work_vec, 1.0f);
        }
        break;
    case TRIBE_FIGHTER_FLIES:
        if (vars->route_path != -1) {
            patrol_point = (int *)((u8 *)g_paths_l11[vars->route_path] + (vars->route_point) * 16);
            linked_moby3 = g_moby_pool_start_l11[0] + (vars->linked_moby_3 << 8);
            moby_step_controller_pal(moby, moby->position, fast_arc_tan(*(f32 *)((u8 *)patrol_point + 0x10) - moby->position[0],
                                                           *(f32 *)((u8 *)patrol_point + 0x14) - moby->position[1]));
            moby->position[0] = linked_moby3->position[0];
            moby->position[1] = linked_moby3->position[1];
            moby->position[2] = linked_moby3->position[2] + 1.5f;
            euler_rotation_basis(linked_moby3->rot_rows, moby->rot);
            patrol_point2 = (int *)((u8 *)g_paths_l11[vars->route_path] + (vars->route_point) * 16);
            if (fast_arc_tan(*(f32 *)((u8 *)patrol_point2 + 0x10) - moby->position[0],
                              *(f32 *)((u8 *)patrol_point2 + 0x14) - moby->position[1]) <= 0.6108653f) {
                if (++vars->route_point >= 2)
                    vars->route_point = 0;
            }
        }
        break;
    case TRIBE_FIGHTER_TAUNTS:
        vars->has_shot = 0;
        moby_step_controller_pal(moby, moby->position, fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                                                       g_hero.motion.pos[1] - moby->position[1]));
        if (vars->mood == 0) {
            vars->has_shot = 1;
            if (moby->next_seq != 0x11)
                anim_start_blended_pal(moby, 0x11, 0, 0x8);
            moby_set_state(moby, TRIBE_FIGHTER_WATCHES, -1);
        } else {
            if (moby->next_seq != 3)
                anim_start_blended_pal(moby, 3, 0, 0x8);
            moby_set_state(moby, TRIBE_FIGHTER_CHASES, TRIBE_FIGHTER_FIGHTS);
            if (vars->escape_path != -1) {
                if (moby->next_seq != 3)
                    anim_start_blended_pal(moby, 3, 0, 0x8);
                moby_set_state(moby, TRIBE_FIGHTER_FOLLOWS_ESCAPE_PATH, TRIBE_FIGHTER_FIGHTS);
            }
        }
        break;
    case TRIBE_FIGHTER_WATCHES:
        moby_turn_toward_position(moby, g_hero.moby, &vars->brake, 0.001f, 0.01f, 0.1f);
        if (vec_distance_xy(moby->position, g_hero.motion.pos) < 3.5f) {
            if (moby->next_seq != 5)
                anim_start_blended_pal(moby, 5, 0, 0x8);
            moby_set_state(moby, TRIBE_FIGHTER_SHOOTS, -1);
        }
        chance = math_random_int_below(3);
        if (chance == 1 && (moby->anim_flags & MOBY_ANIM_ENDED)) {
            if (moby->next_seq != 0xA)
                anim_start_blended_pal(moby, 0xA, 0, 0x8);
            if (math_random_int_below(3) == chance && moby->next_seq != 9)
                anim_start_blended_pal(moby, 9, 0, 0x8);
            moby_set_state(moby, TRIBE_FIGHTER_TAUNTS, TRIBE_FIGHTER_WARNS);
        }
        break;
    case TRIBE_FIGHTER_COMES_CLOSER:
        if (vars->has_route != 0) {
            if (saur_beast_walk_to_target_pal(moby, g_hero.motion.pos, moby->rot[2], 7.0f, 0.25f, vars->margin) != 0) {
                if (moby->next_seq != 0x11)
                    anim_start_blended_pal(moby, 0x11, 0, 0x8);
                moby_set_state(moby, TRIBE_FIGHTER_WATCHES, -1);
            }
        } else {
            moby_turn_toward_target_and_step_pal(moby, g_hero.motion.pos, vars->margin);
        }
        if (vec_distance_xy(moby->position, g_hero.motion.pos) < 8.0f) {
            if (moby->next_seq != 0x11)
                anim_start_blended_pal(moby, 0x11, 0, 0x8);
            moby_set_state(moby, TRIBE_FIGHTER_WATCHES, -1);
        }
        break;
    case TRIBE_FIGHTER_CHARGES:
        if (vec_distance_xy(moby->position, g_hero.motion.pos) < 3.5f &&
            FastDiffRots(moby->rot[2], fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                                                             g_hero.motion.pos[1] - moby->position[1])) < DEG(20)) {
            if (moby->next_seq != 5)
                anim_start_blended_pal(moby, 5, 0, 5);
            moby_set_controller_speed_limits(moby, PAL_ACCEL(PER_SEC_SQ(14)), PAL_SPEED(PER_SEC(7)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
            moby_set_state(moby, TRIBE_FIGHTER_SHOOTS, TRIBE_FIGHTER_FIGHTS);
        } else if (vec_distance_xy(moby->position, g_hero.motion.pos) < 3.5f) {
            moby_step_controller_pal(moby, moby->position, fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                                                           g_hero.motion.pos[1] - moby->position[1]));
        } else if (vec_distance_xy(moby->position, g_hero.motion.pos) > 6.0f) {
            moby_set_controller_speed_limits(moby, PAL_ACCEL(PER_SEC_SQ(14)), PAL_SPEED(PER_SEC(7)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
            if (moby->next_seq != 3)
                anim_start_blended_pal(moby, 3, 0, 0x8);
            moby_set_state(moby, TRIBE_FIGHTER_CHASES, -1);
        } else {
            moby_set_controller_speed_limits(moby, PAL_ACCEL(PER_SEC_SQ(2)), PAL_SPEED(PER_SEC(1)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
            moby_turn_toward_target_and_step_pal(moby, g_hero.motion.pos, vars->margin);
        }
        break;
    case TRIBE_FIGHTER_FOLLOWS_ESCAPE_PATH:
        vars->move.arrive_distance = 1.5f;
        if (vec_distance_xy(moby->position, g_hero.motion.pos) < 3.5f) {
            if (moby->next_seq != 5)
                anim_start_blended_pal(moby, 5, 0, 2);
            moby_set_state(moby, TRIBE_FIGHTER_SHOOTS, -1);
            vars->escape_path = -1;
            vars->move.braking = PAL_ACCEL(PER_SEC_SQ(3));
        } else {
            vars->move.braking = 0.006f;
            if (path_follow_nodes_pal(moby, g_paths_l11[vars->escape_path]) != 0) {
                if (vars->mood == 1) {
                    if (moby->next_seq != 3)
                        anim_start_blended_pal(moby, 3, 0, 0x8);
                    moby_set_state(moby, TRIBE_FIGHTER_CHASES, TRIBE_FIGHTER_FIGHTS);
                } else {
                    vars->has_shot = 1;
                    if (math_random_int_below(3) == 1) {
                        if (moby->next_seq != 2)
                            anim_start_blended_pal(moby, 2, 0, 0x8);
                        moby_set_state(moby, TRIBE_FIGHTER_TAUNTS, TRIBE_FIGHTER_WARNS);
                    } else {
                        if (moby->next_seq != 3)
                            anim_start_blended_pal(moby, 3, 0, 0x8);
                        moby_set_state(moby, TRIBE_FIGHTER_COMES_CLOSER, TRIBE_FIGHTER_WARNS);
                    }
                }
                vars->escape_path = -1;
            }
        }
        break;
    case TRIBE_FIGHTER_CHARGES_SHOT:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (moby->next_seq != 0x13)
                anim_start_blended_pal(moby, 0x13, 0, 5);
            moby_set_controller_speed_limits(moby, PAL_ACCEL(PER_SEC_SQ(14)), PAL_SPEED(PER_SEC(7)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
            moby_set_state(moby, TRIBE_FIGHTER_SHOOTS, TRIBE_FIGHTER_FIGHTS);
        }
        moby_step_controller_pal(moby, moby->position, fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                                                       g_hero.motion.pos[1] - moby->position[1]));
        if (moby->seq == 0x12) {
            anim_frame = moby_get_anim_value(moby);
            moby_transform_joint_to_world(vars->child_278, 0, work_vec);
            offset_vec[0] = FastCos(moby->rot[2]) * 0.1f;
            offset_vec[1] = FastSin(moby->rot[2]) * 0.1f;
            offset_vec[2] = 0.0f;
            FastVecAdd(work_vec, work_vec, offset_vec);
            work_vec[2] = work_vec[2] - 0.05f;
            spark_size = math_random_float_range(0.2f, 0.9f) * (anim_frame / g_tribe_fighter_spark_frame_scale);
            spark_sign = math_random_int_below(2);
            if (spark_sign == 0) spark_sign = spark_sign - 1;
            part_spawn_ground_effect(work_vec, 2, g_tribe_fighter_spark_color_a, 0, spark_sign, &g_zero_vector_l11, spark_size * 0.3f, spark_size, 0.0f, 0);
            part_spawn_ground_effect(work_vec, 2, g_tribe_fighter_spark_color_b, 1, -spark_sign, &g_zero_vector_l11, spark_size * 0.04f, spark_size * 0.4f, 0.0f, 0);
            vars->beam_frames = vars->beam_frames + 1.0f;
        }
        if (vec_distance_xy(moby->position, g_hero.motion.pos) < 3.5f) {
            if (moby->next_seq != 5)
                anim_start_blended_pal(moby, 5, 0, 5);
            moby_set_controller_speed_limits(moby, PAL_ACCEL(PER_SEC_SQ(14)), PAL_SPEED(PER_SEC(7)), PAL_ACCEL(DEG_PER_SEC_SQ(740)), 0.33510327f);
            moby_set_state(moby, TRIBE_FIGHTER_HITS, TRIBE_FIGHTER_FIGHTS);
        }
        break;
    case TRIBE_FIGHTER_SHOOTS:
        moby_step_controller_pal(moby, moby->position, fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                                                       g_hero.motion.pos[1] - moby->position[1]));
        vars->has_shot = 0;
        if (math_is_value_within_step_pal(moby, 1.0f) != 0 || math_is_value_within_step_pal(moby, 7.0f) != 0 || math_is_value_within_step_pal(moby, 14.0f) != 0) {
            if (FastDiffRots(moby->rot[2], fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                                                                  g_hero.motion.pos[1] - moby->position[1])) < DEG(45)) {
                moby_transform_joint_to_world(vars->child_278, 0, work_vec);
                offset_vec[0] = FastCos(moby->rot[2]) * 0.1f;
                offset_vec[1] = FastSin(moby->rot[2]) * 0.1f;
                offset_vec[2] = 0.0f;
                FastVecAdd(work_vec, work_vec, offset_vec);
                work_vec[2] = work_vec[2] - 0.05f;
                vec_copy(vars->beam_start, work_vec);
                FastVecSub(vars->beam_step, g_hero.motion.near_ground_point, work_vec);
                vars->unk_578 = 0;
                moby_set_flag_bit(moby, 0);
                vec_copy(start_vec, vars->beam_start);
                vec_copy(end_vec, vars->beam_step);
                SpawnStateVectorMoby(moby, start_vec, end_vec, vars->shot_damage);
                FastVecSub(start_vec, g_hero.motion.near_ground_point, work_vec);
                vec_scale_to_length(start_vec, start_vec, PAL_SPEED(PER_SEC(50)));
            } else {
                moby_transform_joint_to_world(vars->child_278, 0, work_vec);
                offset_vec[0] = FastCos(moby->rot[2]) * 0.1f;
                offset_vec[1] = FastSin(moby->rot[2]) * 0.1f;
                offset_vec[2] = 0.0f;
                FastVecAdd(work_vec, work_vec, offset_vec);
                work_vec[2] = work_vec[2] - 0.05f;
                vec_copy(vars->beam_start, work_vec);
                offset_vec[0] = FastCos(moby->rot[2]) * 25.0f;
                offset_vec[1] = FastSin(moby->rot[2]) * 25.0f;
                offset_vec[2] = 0.0f;
                FastVecAdd(offset_vec, offset_vec, moby->position);
                FastVecSub(vars->beam_step, offset_vec, work_vec);
                vars->unk_578 = 0;
                moby_set_flag_bit(moby, 0);
                vec_copy(start_vec, vars->beam_start);
                vec_copy(end_vec, vars->beam_step);
                SpawnStateVectorMoby(moby, start_vec, end_vec, vars->shot_damage);
            }
        }
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (moby->next_seq != 0x14)
                anim_start_blended_pal(moby, 0x14, 0, 0x11);
            if (vars->is_beam_on != 0 && moby->next_seq != 0xA)
                anim_start_blended_pal(moby, 0xA, 0, 0x11);
            moby_set_state(moby, TRIBE_FIGHTER_RECOVERS, -1);
            if (moby->behavior != TRIBE_FIGHTER_FIGHTS) {
                moby_set_state(moby, TRIBE_FIGHTER_WATCHES, -1);
                if (moby->next_seq != 0x11)
                    anim_start_blended_pal(moby, 0x11, 0, 0x8);
            }
            vars->beam_frames = 0.0f;
        }
        break;
    case TRIBE_FIGHTER_HITS:
        moby_step_controller_pal(moby, moby->position, fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                                                       g_hero.motion.pos[1] - moby->position[1]));
        vars->has_shot = 0;
        if (moby->seq == 5 && moby_get_anim_value(moby) < 14.0f) {
            anim_frame3 = moby_get_anim_value(moby);
            moby_transform_joint_to_world(vars->child_278, 0, work_vec);
            offset_vec[0] = FastCos(moby->rot[2]) * 0.1f;
            offset_vec[1] = FastSin(moby->rot[2]) * 0.1f;
            offset_vec[2] = 0.0f;
            FastVecAdd(work_vec, work_vec, offset_vec);
            work_vec[2] = work_vec[2] - 0.05f;
            spark_size2 = math_random_float_range(0.2f, 0.9f) * (anim_frame3 / g_tribe_fighter_spark_frame_scale);
            spark_sign2 = math_random_int_below(2);
            if (spark_sign2 == 0) spark_sign2 = spark_sign2 - 1;
            part_spawn_ground_effect(work_vec, 2, g_tribe_fighter_spark_color_a, 0, spark_sign2, &g_zero_vector_l11, spark_size2 * 0.3f, spark_size2, 0.0f, 0);
            part_spawn_ground_effect(work_vec, 2, g_tribe_fighter_spark_color_b, 1, -spark_sign2, &g_zero_vector_l11, spark_size2 * 0.04f, spark_size2 * 0.4f, 0.0f, 0);
            vars->beam_frames = vars->beam_frames + 1.0f;
        }
        if (math_is_value_within_step_pal(moby, 12.0f) != 0) {
            if (FastDiffRots(moby->rot[2], fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                                                                  g_hero.motion.pos[1] - moby->position[1])) < DEG(45)) {
                moby_transform_joint_to_world(vars->child_278, 0, work_vec);
                offset_vec[0] = FastCos(moby->rot[2]) * 0.1f;
                offset_vec[1] = FastSin(moby->rot[2]) * 0.1f;
                offset_vec[2] = 0.0f;
                FastVecAdd(work_vec, work_vec, offset_vec);
                work_vec[2] = work_vec[2] - 0.05f;
                vec_copy(vars->beam_start, work_vec);
                FastVecSub(vars->beam_step, g_hero.motion.near_ground_point, work_vec);
                vars->unk_578 = 0;
                moby_set_flag_bit(moby, 0);
                vec_copy(start_vec, vars->beam_start);
                vec_copy(end_vec, vars->beam_step);
                SpawnStateVectorMoby(moby, start_vec, end_vec, vars->shot_damage);
            } else {
                moby_transform_joint_to_world(vars->child_278, 0, work_vec);
                offset_vec[0] = FastCos(moby->rot[2]) * 0.1f;
                offset_vec[1] = FastSin(moby->rot[2]) * 0.1f;
                offset_vec[2] = 0.0f;
                FastVecAdd(work_vec, work_vec, offset_vec);
                work_vec[2] = work_vec[2] - 0.05f;
                vec_copy(vars->beam_start, work_vec);
                offset_vec[0] = FastCos(moby->rot[2]) * 25.0f;
                offset_vec[1] = FastSin(moby->rot[2]) * 25.0f;
                offset_vec[2] = 0.0f;
                FastVecAdd(offset_vec, offset_vec, moby->position);
                FastVecSub(vars->beam_step, offset_vec, work_vec);
                vars->unk_578 = 0;
                moby_set_flag_bit(moby, 0);
                vec_copy(start_vec, vars->beam_start);
                vec_copy(end_vec, vars->beam_step);
                SpawnStateVectorMoby(moby, start_vec, end_vec, vars->shot_damage);
            }
        }
        anim_frame2 = moby_get_anim_value(moby);
        if (moby->seq == 5 && anim_frame2 >= 10.0f && anim_frame2 <= 15.0f) {
            moby_transform_joint_to_world(vars->child_278, 0, work_vec);
            coll_sweep_from_object(moby, work_vec, 1, 0.4f, vars->shot_damage, 1.0f, 0, 1, 0);
        }
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (moby->next_seq != 0x11)
                anim_start_blended_pal(moby, 0x11, 0, 0x11);
            math_random_int_below(3);
            moby_set_state(moby, TRIBE_FIGHTER_RECOVERS, -1);
            if (moby->behavior != TRIBE_FIGHTER_FIGHTS) {
                moby_set_state(moby, TRIBE_FIGHTER_WATCHES, -1);
                if (moby->next_seq != 0x11)
                    anim_start_blended_pal(moby, 0x11, 0, 0x8);
            }
            vars->beam_frames = 0.0f;
        }
        break;
    case TRIBE_FIGHTER_RECOVERS:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            vars->unk_5B0 = 0;
            if (vec_distance_xy(moby->position, g_hero.motion.pos) < 3.5f) {
                if (moby->next_seq != 3)
                    anim_start_blended_pal(moby, 3, 0, 0x8);
                moby_set_state(moby, TRIBE_FIGHTER_CHASES, -1);
            } else {
                if (moby->next_seq != 3)
                    anim_start_blended_pal(moby, 3, 0, 0x8);
                moby_set_state(moby, TRIBE_FIGHTER_CHASES, -1);
            }
            vec_copy(work_vec, &((u8 *)g_cuboids_l11[0])[(vars->home_cuboid << 7) + 0x30]);
            moby_turn_toward_target_l01_pal(moby, work_vec);
            if (vec_distance_xy(moby->position, work_vec) < 1.5f) {
                if (vars->is_beam_on != 0) {
                    if (moby->next_seq != 0x12)
                        anim_start_blended_pal(moby, 0x12, 0, 0x11);
                } else if (moby->next_seq != 0x12) {
                    anim_start_blended_pal(moby, 0x12, 0, 5);
                }
                moby_set_controller_speed_limits(moby, PAL_ACCEL(PER_SEC_SQ(14)), PAL_SPEED(PER_SEC(7)), PAL_ACCEL(DEG_PER_SEC_SQ(740)), 0.33510327f);
                moby_set_state(moby, TRIBE_FIGHTER_CHARGES_SHOT, TRIBE_FIGHTER_FIGHTS);
            }
            if (vec_distance_xy(moby->position, g_hero.motion.pos) < 3.5f) {
                if (moby->next_seq != 5)
                    anim_start_blended_pal(moby, 5, 0, 5);
                moby_set_controller_speed_limits(moby, PAL_ACCEL(PER_SEC_SQ(14)), PAL_SPEED(PER_SEC(7)), PAL_ACCEL(DEG_PER_SEC_SQ(740)), 0.33510327f);
                moby_set_state(moby, TRIBE_FIGHTER_HITS, TRIBE_FIGHTER_FIGHTS);
            }
        }
        break;
    }
    saur_beast_prepare_two_stage_anim_pal(moby);
    if (math_fabs(moby->position[2] - start_z) < 0.005f)
        moby->position[2] = start_z;
}

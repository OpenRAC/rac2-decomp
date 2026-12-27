#include "common.h"
#include "structs/path.h"
#include "structs/collision.h"
#include "structs/level_chunks.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "enums/game_mode.h"
#include "pvars/barlow_creature.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "vector_math.h"
#include "structs/point_light.h"
#include "game/collision.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/particles.h"
#include "game/render.h"

extern void DeleteMoby(void *object);
extern int moby_dispatch_action_by_kind(void *, void *);
extern float moby_get_anim_value(struct Moby *moby);
extern void moby_set_controller_speed_limits(void *object, float, float y, float z, float w);
extern void moby_set_flag_bit(struct Moby *object, int enable);
extern void moby_set_state(struct Moby *moby, int new_state, int sub_state);
extern float moby_turn_toward_position(void *object, void *target, void *value, float speed, float damping,
    float limit);

/* barlow_creature_update_pal, the PAL copy of barlow_creature_update: the same C at 50 Hz, where turn and move
   rates grow by 36/25 or 6/5, timers and frame numbers become PAL_FRAMES(x), the math_is_value_within_step(arg0, 3.0f)
   test is a written-out frame window, and the random timers are scaled where they are stored.
   Its own -G8 unit with -frac2-hazard-labels, as the template; see the template for how the C was reached. */

extern LevelChunks g_level_chunks_l04;
extern s32 g_current_game_mode_l04;
extern LevelPath *g_paths_l04[];
extern u8 *g_cuboids_l04[] __attribute__((sda));
extern Vec4 g_zero_vector_l04 __attribute__((sda));
extern PointLight g_point_lights_l04[];
extern CollisionHit g_collision_hit_l04;

extern s32 barlow_enemy_update_core_pal(u8 *);
extern void barlow_creature_tick_timers(u8 *);
extern void object_draw_linked_beam(u8 *);
extern void object_move_along_anim_sparks_pal(u8 *, void *);
extern void SelectRandomOtherLiveSlot(u8 *);
extern void anim_start_blended_pal(u8 *a0, u32 a1, u32 a2, u32 a3);
extern void SetDeathBits_pal(u8 *, s32, s32);
extern void moby_wander_around_home_point_pal(u8 *, void *, f32, f32);
extern s32 path_follow_nodes_pal(u8 *, void *);
extern s32 moby_turn_toward_target_l01_pal(u8 *, void *);
extern void make_hit_descriptor(void *, void *, s32, f32, void *);
extern int coll_sweep_from_object(void *, void *, s32, f32, f32, f32, s32, s32, s32);
extern s32 coll_process_hit(void *, f32, s32, void *, void *);
extern s32 moby_move_to_target_temp_limits_pal(u8 *, void *, f32, s32, f32, f32);
extern void *part_spawn_ground_effect(void *, u32, f32, f32, u32, u32, s32, void *, f32, s32);
extern s32 coll_test_hit_at_bone(void *, f32, f32, s32, s32, f32, s32, s32, s32);
extern void part_spawn_paired_sparks_l04_pal(void *, s32);
extern s32 moby_step_controller_pal(u8 *, void *, f32);
extern void barlow_creature_start_paired_anims(u8 *arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4);

/* Barlow creature update: runs its core, then its state machine (idle, chase, throw, attack and tether states) (PAL). */
void barlow_creature_update_pal(Moby *moby) {
    BarlowCreatureVars *vars;

    vars = moby->pvars;
    if (g_level_chunks_l04.current == 1) {
        if (g_current_game_mode_l04 == GAME_MODE_CUTSCENE) {
            moby->collision = 0;
            moby->flags = (moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
        } else {
            moby->flags = (moby->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
            moby->collision = moby->pclass->collision;
        }
    }
    if (barlow_enemy_update_core_pal(moby) != 0) {
        DeleteMoby(moby);
        return;
    }

    switch (moby->behavior) {
    case BARLOW_CREATURE_IS_CALM: {
        s32 link_index;

        link_index = vars->home_slot;
        if (link_index != -1)
            break;
        if (flag_set_second_pending(moby) != 0) {
            moby_set_controller_speed_limits(moby, PAL_ACCEL(PER_SEC_SQ(8)), PAL_SPEED(PER_SEC(4)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
            if (vars->target_effect_size < 0.2f)
                barlow_creature_start_paired_anims(moby, 4, 3, 0, 0xA);
            if (vars->previous_path != link_index && vars->path == link_index) {
                barlow_creature_start_paired_anims(moby, 5, 4, 0, 0xA);
                moby_set_state(moby, BARLOW_CREATURE_FOLLOWS_START_PATH, -1);
            }
        }
        if (vars->sees_near == 1 && g_hero.state.current != HERO_STATE_STAND_STILL) {
            if (vars->path != -1) {
                barlow_creature_start_paired_anims(moby, 6, 5, 0, 8);
                moby_set_controller_speed_limits(moby, 0.024f, PAL_SPEED(0.5f), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
                vars->move.braking = 0.008f;
                moby_set_state(moby, BARLOW_CREATURE_FOLLOWS_ENTER_PATH, BARLOW_CREATURE_FIGHTS);
            } else if (vars->target_moby != 0) {
                moby_set_state(moby, BARLOW_CREATURE_NOTICES, BARLOW_CREATURE_FIGHTS);
            } else {
                barlow_creature_start_paired_anims(moby, 0, 2, 0, 8);
                moby_set_state(moby, BARLOW_CREATURE_NOTICES, BARLOW_CREATURE_FIGHTS);
            }
        } else if (vars->was_hit != 0) {
            moby_set_state(moby, BARLOW_CREATURE_ROAMS, BARLOW_CREATURE_IS_ALERT);
            vars->was_hit = 0;
            if (vars->attack_delay < 0xFA)
                vars->attack_delay = PAL_FRAMES(math_random_int_range(0x1E0, 0x258));
            if (vars->previous_path != -1) {
                moby_set_state(moby, BARLOW_CREATURE_ROAMS, BARLOW_CREATURE_IS_ALERT);
                barlow_creature_start_paired_anims(moby, 4, 3, 0, 0xA);
            }
        } else if (vars->attack_area != -1 &&
                   point_in_path_xy(vars->aim.position, g_paths_l04[vars->attack_area]->points,
                                 g_paths_l04[vars->attack_area]->count) != 0) {
            barlow_creature_start_paired_anims(moby, 6, 5, 0, 8);
            moby_set_controller_speed_limits(moby, 0.024f, PAL_SPEED(0.5f), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
            vars->move.braking = 0.008f;
            moby_set_state(moby, BARLOW_CREATURE_FOLLOWS_ENTER_PATH, BARLOW_CREATURE_FIGHTS);
        }
        break;
    }
    case BARLOW_CREATURE_IS_ALERT:
        if (flag_set_second_pending(moby) != 0)
            moby_set_controller_speed_limits(moby, PAL_ACCEL(0.0033333334f), 0.120000005f, PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
        if (vars->sees_near == 1 || vars->sees_far == 1) {
            if (vars->target_moby != 0) {
                moby_set_state(moby, BARLOW_CREATURE_NOTICES, BARLOW_CREATURE_FIGHTS);
            } else {
                barlow_creature_start_paired_anims(moby, 0, 2, 0, 8);
                moby_set_state(moby, BARLOW_CREATURE_NOTICES, BARLOW_CREATURE_FIGHTS);
            }
        } else if (vars->attack_delay == 0 && vars->unk_30C == 0) {
            moby_set_state(moby, BARLOW_CREATURE_STANDS, BARLOW_CREATURE_IS_CALM);
            barlow_creature_start_paired_anims(moby, 5, 4, 0, 0xA);
        }
        break;
    case BARLOW_CREATURE_FIGHTS:
        if (flag_set_second_pending(moby) != 0)
            moby_set_controller_speed_limits(moby, PAL_ACCEL(0.0033333334f), 0.120000005f, PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
        if ((vars->attack_area == -1 ||
             point_in_path_xy(vars->aim.position, g_paths_l04[vars->attack_area]->points,
                           g_paths_l04[vars->attack_area]->count) == 0) &&
            vars->sees_near != 1 && vars->sees_far != 1) {
            if (moby->state == BARLOW_CREATURE_FOLLOWS_ENTER_PATH || moby->state == BARLOW_CREATURE_POUNCES || moby->state == BARLOW_CREATURE_RECOVERS) {
            } else if (moby->state == BARLOW_CREATURE_RUSHES) {
                barlow_creature_start_paired_anims(moby, 8, 0, 1, 2);
                moby_set_state(moby, BARLOW_CREATURE_POUNCES, -1);
            } else if (vars->previous_path != -1 && vars->path == -1) {
                barlow_creature_start_paired_anims(moby, 5, 4, 0, 0xA);
                moby_set_state(moby, BARLOW_CREATURE_FOLLOWS_START_PATH, BARLOW_CREATURE_IS_ALERT);
            } else {
                vars->frames = 0;
                barlow_creature_start_paired_anims(moby, 3, 1, 0, 0xA);
                moby_set_state(moby, BARLOW_CREATURE_ROAMS, BARLOW_CREATURE_IS_ALERT);
                if (vars->home_cuboid != -1) {
                    qcopy(vars->home, g_cuboids_l04[0] + (vars->home_cuboid << 7) + 0x30);
                    if (vars->effect_size == 0.0f)
                        vars->effect_size = 4.0f;
                }
                vars->attack_delay = PAL_FRAMES(math_random_int_range(0x4B0, 0x514));
            }
        }
        break;
    case BARLOW_CREATURE_WAS_HIT: {
        s32 move_flags;
        s32 link_index;

        move_flags = moby_dispatch_action_by_kind(moby, &vars->reaction.fade.timer);
        if (move_flags & 1) {
            SetDeathBits_pal(moby, 0, 3);
            part_queue_moby_for_glow(moby, 0, 0);
            return;
        }
        if (move_flags & 2) {
            link_index = vars->home_slot;
            if (link_index != -1) {
                barlow_creature_start_paired_anims(moby, 6, 5, 0, 8);
                moby_set_state(moby, BARLOW_CREATURE_IS_PUSHED_TO_SLOT, BARLOW_CREATURE_IS_CALM);
                vars->unk_307 = 0x64;
            } else if (vars->sees_near == 1 || vars->sees_far == 1) {
                barlow_creature_start_paired_anims(moby, 6, 5, 0, 8);
                moby_set_state(moby, BARLOW_CREATURE_CHASES, BARLOW_CREATURE_FIGHTS);
            } else {
                moby_set_state(moby, BARLOW_CREATURE_ROAMS, BARLOW_CREATURE_IS_ALERT);
                barlow_creature_start_paired_anims(moby, 1, 1, 0, 8);
                vars->attack_delay = PAL_FRAMES(math_random_int_range(0x244, 0x258));
                if (vars->previous_path != -1) {
                    moby_set_state(moby, BARLOW_CREATURE_ROAMS, BARLOW_CREATURE_IS_ALERT);
                    barlow_creature_start_paired_anims(moby, 4, 3, 0, 0xA);
                }
            }
        }
        break;
    }
    }

    switch (moby->state) {
    case BARLOW_CREATURE_STANDS:
        if (vars->target_effect_size > 0.2f) {
            fast_dec_word_timer(&vars->timer_2BC);
            if (vars->timer_2BC >= 0x12)
                vars->speed = PAL_SPEED(PER_SEC(4));
            else
                ApproachValue(&vars->speed, 0.0f, PAL_ACCEL(PER_SEC_SQ(4)));
            if (moby->next_seq == 5) {
                if (vars->timer_2BC == 0) {
                    barlow_creature_start_paired_anims(moby, 1, 1, 0, 0xA);
                    if (math_random_int_below(2) == 1)
                        barlow_creature_start_paired_anims(moby, 0, 0, 0, 0xA);
                }
                moby_wander_around_home_point_pal(moby, vars->home, 0.35f, 0.25f);
            } else if (moby->next_seq < 2 && (moby->anim_flags & MOBY_ANIM_ENDED)) {
                vars->timer_2BC = math_random_int_range(0x64, 0x247);
                barlow_creature_start_paired_anims(moby, 5, 4, 0, 0xA);
            }
        } else if (vars->target_moby != 0 && (((u8 *)vars->target_moby))[0x43] != 3) {
            barlow_creature_start_paired_anims(moby, 4, 3, 0, 0xA);
        }
        break;
    case BARLOW_CREATURE_FOLLOWS_START_PATH:
        if (path_follow_nodes_pal(moby, g_paths_l04[vars->previous_path]) != 0) {
            moby_set_state(moby, BARLOW_CREATURE_ENDS_PATH, -1);
            barlow_creature_start_paired_anims(moby, 4, 3, 0, 8);
            path_set_follower_nodes(moby, g_paths_l04[vars->previous_path], 0, 1);
            vars->is_beam_on = 1;
        }
        break;
    case BARLOW_CREATURE_FOLLOWS_START_PATH_WITH_BEAM:
        if (path_follow_nodes_pal(moby, g_paths_l04[vars->previous_path]) != 0) {
            moby_set_state(moby, BARLOW_CREATURE_ENDS_PATH, -1);
            barlow_creature_start_paired_anims(moby, 4, 3, 0, 8);
            path_set_follower_nodes(moby, g_paths_l04[vars->previous_path], 1, 0);
            vars->is_beam_on = 0;
        }
        break;
    case BARLOW_CREATURE_ENDS_PATH:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            barlow_creature_start_paired_anims(moby, 0xF, 0x17, 0, 6);
            moby_set_state(moby, BARLOW_CREATURE_JUMPS_DOWN, -1);
        }
        break;
    case BARLOW_CREATURE_WAITS_IN_SLOT:
        if (FastDecTimer(&vars->timer_300) != 0) {
            barlow_creature_start_paired_anims(moby, 5, 4, 0, 8);
            SelectRandomOtherLiveSlot(moby);
            moby_set_state(moby, BARLOW_CREATURE_MOVES_TO_SLOT, BARLOW_CREATURE_IS_CALM);
        }
        break;
    case BARLOW_CREATURE_MOVES_TO_SLOT: {
        {
        f32 home_point[4] __attribute__((aligned(16)));

        vec_copy(home_point, vars->aim_direction);
        moby_set_controller_speed_limits(moby, PAL_ACCEL(PER_SEC_SQ(1.6f)), 0.032f, PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
        moby_turn_toward_target_l01_pal(moby, home_point);
        if (vec_distance_xy(moby->position, home_point) < 1.0f) {
            barlow_creature_start_paired_anims(moby, 1, 1, 0, 8);
            vars->timer_300 = PAL_FRAMES(math_random_int_range(0x4B0, 0xBB8));
            moby_set_state(moby, BARLOW_CREATURE_WAITS_IN_SLOT, -1);
        }
        }
        break;
    }
    case BARLOW_CREATURE_IS_PUSHED_TO_SLOT: {
        {
        f32 home_point[4] __attribute__((aligned(16)));
        f32 max_speed;

        vec_copy(home_point, vars->aim_direction);
        moby_set_controller_speed_limits(moby, PAL_ACCEL(0.0006666667f), PAL_SPEED(PER_SEC(2.4f)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
        object_move_along_anim_sparks_pal(moby, home_point);
        max_speed = (vars->move.gravity * 150.0f + 2.0f) * PAL_TO_USA_SPEED(PER_SEC(12));
        if (max_speed < vars->move.velocity[2])
            vars->move.velocity[2] = max_speed;
        if (vec_distance_xy(moby->position, home_point) < 1.0f || vars->move.blocked_frames >= 0x33) {
            barlow_creature_start_paired_anims(moby, 1, 1, 0, 8);
            vars->timer_300 = PAL_FRAMES(math_random_int_range(0x4B0, 0xBB8));
            moby_set_state(moby, BARLOW_CREATURE_WAITS_IN_SLOT, -1);
        }
        }
        break;
    }
    case BARLOW_CREATURE_ROAMS:
        fast_dec_word_timer(&vars->timer_2BC);
        if (vars->timer_2BC >= 0x12)
            ApproachValue(&vars->speed, PAL_SPEED(PER_SEC(4)), PAL_ACCEL(PER_SEC_SQ(7)));
        else
            ApproachValue(&vars->speed, 0.0f, PAL_ACCEL(PER_SEC_SQ(7)));
        if (moby->next_seq == 6) {
            if (vars->timer_2BC == 0) {
                barlow_creature_start_paired_anims(moby, 3, 2, 0, 0xA);
                if (math_random_int_below(2) == 1)
                    barlow_creature_start_paired_anims(moby, 4, 3, 0, 0xA);
            }
            moby_wander_around_home_point_pal(moby, vars->home, 0.35f, 0.25f);
        } else if ((u8)(moby->next_seq - 3) < 2 && (moby->anim_flags & MOBY_ANIM_ENDED)) {
            vars->timer_2BC = math_random_int_range(0x64, 0x247);
            barlow_creature_start_paired_anims(moby, 6, 5, 0, 0xA);
        }
        break;
    case BARLOW_CREATURE_STARTS_PATH:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            barlow_creature_start_paired_anims(moby, 5, 4, 0, 0xA);
            moby_set_state(moby, BARLOW_CREATURE_FOLLOWS_START_PATH, -1);
        }
        break;
    case BARLOW_CREATURE_NOTICES:
        moby_turn_toward_position(moby, vars->aim.moby, &vars->turn_velocity, 0.001f, 0.01f, 0.1f);
        if (vars->target_moby != 0) {
            moby_set_state(moby, BARLOW_CREATURE_TURNS, -1);
            barlow_creature_start_paired_anims(moby, 0x10, 4, 0, 8);
        } else if (vars->unk_2D8 != 0) {
            moby_set_state(moby, BARLOW_CREATURE_RUSHES, -1);
            barlow_creature_start_paired_anims(moby, 7, 5, 0, 8);
        } else {
            moby_set_state(moby, BARLOW_CREATURE_CHASES, -1);
            barlow_creature_start_paired_anims(moby, 6, 5, 0, 8);
        }
        break;
    case BARLOW_CREATURE_CHASES:
        object_move_along_anim_sparks_pal(moby, vars->aim.position);
        vars->idle_count = vars->idle_count + 1;
        if (vars->target_moby != 0) {
            if (vec_distance_xy(moby->position, vars->aim.moby->position) < 20.0f &&
                FastDiffRots(moby->rot[2], fast_arc_tan(vars->aim.position[0] - moby->position[0],
                                                                 vars->aim.position[1] - moby->position[1])) < DEG(10)) {
                barlow_creature_start_paired_anims(moby, 9, 6, 0, 8);
                moby_set_state(moby, BARLOW_CREATURE_CHARGES_SHOT, -1);
            }
        } else {
            if (vec_distance_xy(moby->position, vars->aim.moby->position) < 2.7f &&
                FastDiffRots(moby->rot[2], fast_arc_tan(vars->aim.position[0] - moby->position[0],
                                                                 vars->aim.position[1] - moby->position[1])) < DEG(20)) {
                barlow_creature_start_paired_anims(moby, 0xC, 0, 0, 4);
                moby_set_state(moby, BARLOW_CREATURE_CLAWS, -1);
            }
            if (vec_distance_xy(moby->position, vars->aim.moby->position) > 2.7f && (moby->seq == 5 || moby->seq == 0x10)) {
                barlow_creature_start_paired_anims(moby, 6, 5, 0, 3);
                moby_set_controller_speed_limits(moby, PAL_ACCEL(0.0033333334f), 0.120000005f, PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
            }
        }
        break;
    case BARLOW_CREATURE_RUSHES: {
        vars->move.braking = PAL_ACCEL(PER_SEC_SQ(25));
        moby_set_controller_speed_limits(moby, PAL_ACCEL(0.006666667f), 0.24000001f, PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
        moby_turn_toward_target_l01_pal(moby, vars->aim.position);
        moby_turn_toward_position(moby, vars->aim.moby, &vars->turn_velocity, 0.001f, 0.01f, 0.1f);
        vars->idle_count = vars->idle_count + 1;
        if (vec_distance_xy(moby->position, vars->aim.moby->position) < 3.5f) {
            barlow_creature_start_paired_anims(moby, 8, 0, 1, 2);
            moby->anim_speed = 1.0f;
            moby_set_state(moby, BARLOW_CREATURE_POUNCES, -1);
        }
        {
        f32 pos[4] __attribute__((aligned(16)));
        f32 scaled[4] __attribute__((aligned(16)));
        f32 dir[4] __attribute__((aligned(16)));
        u8 hit[0x30] __attribute__((aligned(16)));
        f32 z;

        moby_transform_joint_to_world(moby, 1, pos);
        dir[0] = FastCos(moby->rot[2]);
        dir[1] = FastSin(moby->rot[2]);
        dir[2] = 0.0f;
        z = dir[2];
        dir[2] = 2.0f;
        qcopy(scaled, dir);
        FastVecScale(scaled, scaled, 2.5f);
        scaled[3] = HIT_PUSH_MARK;
        make_hit_descriptor(hit, moby, 1, vars->beam_damage, scaled);
        hit[0x19] = 1;
        *(u16 *)(hit + 0x1A) = (u16)moby->oclass;
        hit[0x18] = 0;
        coll_process_hit(pos, 1.1f, 0, moby, hit);
        coll_sweep_from_object(moby, pos, 0x10000, 1.1f, vars->beam_damage * 4.0f, z, 0, 1, 0);
        }
        break;
    }
    case BARLOW_CREATURE_POUNCES: {
        u8 *position;

        position = moby->position;
        {
        f32 off[4] __attribute__((aligned(16)));
        moby_set_controller_speed_limits(moby, 0.006f, PAL_SPEED(PER_SEC(2)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
        off[0] = FastCos(moby->rot[2]) * 4.0f;
        off[1] = FastSin(moby->rot[2]) * 4.0f;
        off[2] = 0.0f;
        FastVecAdd(off, position, off);
        moby_turn_toward_target_l01_pal(moby, vars->aim.position);
        vars->idle_count = vars->idle_count + 1;
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            barlow_creature_start_paired_anims(moby, 2, 2, 0, 8);
            moby_set_state(moby, BARLOW_CREATURE_RECOVERS, -1);
            if (vec_distance_xy(position, g_hero.motion.pos) < 3.0f) {
                moby_set_controller_speed_limits(moby, PAL_ACCEL(PER_SEC_SQ(8)), PAL_SPEED(PER_SEC(4)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
                if (moby->next_seq != 0x11)
                    anim_start_blended_pal(moby, 0x11, 0, 8);
                moby_set_state(moby, BARLOW_CREATURE_BACKS_OFF, -1);
            }
        }
        }
        {
        f32 pos[4] __attribute__((aligned(16)));
        f32 scaled[4] __attribute__((aligned(16)));
        f32 dir[4] __attribute__((aligned(16)));
        u8 hit[0x30] __attribute__((aligned(16)));

        moby_transform_joint_to_world(moby, 1, pos);
        dir[0] = FastCos(moby->rot[2]);
        dir[1] = FastSin(moby->rot[2]);
        dir[2] = 2.0f;
        qcopy(scaled, dir);
        FastVecScale(scaled, scaled, 2.5f);
        scaled[3] = HIT_PUSH_MARK;
        make_hit_descriptor(hit, moby, 0x04000001, vars->beam_damage, scaled);
        hit[0x19] = 1;
        *(u16 *)(hit + 0x1A) = (u16)moby->oclass;
        hit[0x18] = 0;
        coll_process_hit(pos, 1.3f, 0, moby, hit);
        }
        break;
    }
    case BARLOW_CREATURE_BACKS_OFF: {
        moby_set_controller_speed_limits(moby, PAL_ACCEL(PER_SEC_SQ(4)), PAL_SPEED(PER_SEC(2)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
        {
        f32 home_point[4] __attribute__((aligned(16)));

        vec_scale_to_length(home_point, moby->rot_rows, -5.5f);
        FastVecAdd(home_point, home_point, moby->position);
        moby_move_to_target_temp_limits_pal(moby, home_point, fast_arc_tan(home_point[0] - moby->position[0], home_point[1] - moby->position[1]), 0x10, -1.0f, -1.0f);
        }
        if (moby->state_time >= 0x65) {
            vars->move.braking = 0.0012f;
            if (vars->target_moby != 0) {
                moby_set_controller_speed_limits(moby, PAL_ACCEL(PER_SEC_SQ(8)), PAL_SPEED(PER_SEC(4)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
                barlow_creature_start_paired_anims(moby, 9, 6, 0, 8);
                moby_set_state(moby, BARLOW_CREATURE_CHARGES_SHOT, -1);
            } else {
                moby_set_controller_speed_limits(moby, PAL_ACCEL(0.0033333334f), 0.120000005f, PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
                barlow_creature_start_paired_anims(moby, 6, 5, 0, 8);
                moby_set_state(moby, BARLOW_CREATURE_CHASES, -1);
            }
        }
        break;
    }
    case BARLOW_CREATURE_RECOVERS:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            vars->move.braking = 0.0012f;
            if (vars->target_moby != 0) {
                moby_set_controller_speed_limits(moby, PAL_ACCEL(PER_SEC_SQ(8)), PAL_SPEED(PER_SEC(4)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
                barlow_creature_start_paired_anims(moby, 9, 6, 0, 8);
                moby_set_state(moby, BARLOW_CREATURE_CHARGES_SHOT, -1);
            } else {
                moby_set_controller_speed_limits(moby, PAL_ACCEL(0.0033333334f), 0.120000005f, PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
                barlow_creature_start_paired_anims(moby, 6, 5, 0, 8);
                moby_set_state(moby, BARLOW_CREATURE_CHASES, -1);
            }
        }
        break;
    case BARLOW_CREATURE_FOLLOWS_ENTER_PATH:
        moby_set_controller_speed_limits(moby, PAL_ACCEL(0.0033333334f), 0.120000005f, PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
        if (path_follow_nodes_pal(moby, g_paths_l04[vars->path]) != 0) {
            moby_set_state(moby, BARLOW_CREATURE_TURNS, -1);
            barlow_creature_start_paired_anims(moby, 0x10, 4, 0, 8);
            moby_set_controller_speed_limits(moby, PAL_ACCEL(0.0033333334f), 0.120000005f, PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
            vars->path = -1;
            vars->move.braking = 0.0012f;
            vars->attack_area = -1;
        }
        break;
    case BARLOW_CREATURE_CHARGES_SHOT: {
        f32 muzzle_pos[4] __attribute__((aligned(16)));
        f32 offset[4] __attribute__((aligned(16)));
        f32 f, anim_value;
        s32 spin;

        if (vars->target_moby != 0 && moby->seq == 9) {
            moby_transform_joint_to_world(*(u32 *)(vars->target_moby->pvars + 0x288), 0, muzzle_pos);
            offset[0] = FastCos(moby->rot[2]) * 0.1f;
            offset[1] = FastSin(moby->rot[2]) * 0.1f;
            offset[2] = 0.0f;
            FastVecAdd(muzzle_pos, muzzle_pos, offset);
            muzzle_pos[2] -= 0.05f;
            anim_value = moby_get_anim_value(moby);
            f = math_random_float_range(0.2f, 0.9f) * 0.2f * anim_value;
            spin = math_random_int_below(2);
            if (spin == 0)
                spin = spin - 1;
            part_spawn_ground_effect(muzzle_pos, 2, f * 0.3f, f, 0x804020FF, 0, spin, &g_zero_vector_l04, 0.0f, 0);
            part_spawn_ground_effect(muzzle_pos, 2, f * 0.04f, f * 0.4f, 0x7F6F6FFF, 1, -spin, &g_zero_vector_l04, 0.0f, 0);
            vars->anim = anim_value;
        }
        if (moby->state_time >= 0x2E) {
            barlow_creature_start_paired_anims(moby, 0xA, 7, 0, 8);
            moby_set_state(moby, BARLOW_CREATURE_SHOOTS, -1);
        }
        break;
    }
    case BARLOW_CREATURE_CLAWS: {
        f32 f;

        f = moby_get_anim_value(moby);
        if (moby->seq == 0xC && f >= 10.0f && f <= 15.0f)
            coll_test_hit_at_bone(moby, 1.0f, vars->bite_damage, 1, 0x04000001, 1.0f, 0, 1, 0);
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (vec_distance_xy(moby->position, vars->aim.moby->position) < 2.7f &&
                FastDiffRots(moby->rot[2], fast_arc_tan(vars->aim.position[0] - moby->position[0],
                                                                 vars->aim.position[1] - moby->position[1])) < DEG(20)) {
                barlow_creature_start_paired_anims(moby, 0xC, 0, 0, 8);
                moby_set_state(moby, BARLOW_CREATURE_CLAWS, -1);
            } else {
                moby_set_state(moby, BARLOW_CREATURE_CHASES, -1);
                barlow_creature_start_paired_anims(moby, 6, 5, 0, 8);
                moby_set_controller_speed_limits(moby, PAL_ACCEL(0.0033333334f), 0.120000005f, PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
            }
        }
        break;
    }
    case BARLOW_CREATURE_SHOOTS: {
        f32 anim_frame;
        f32 hit_power;

        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (vec_distance_xy(moby->position, vars->aim.moby->position) < 25.0f && vars->target_moby != 0 &&
                vars->frames < 3) {
                if (FastDiffRots(moby->rot[2], fast_arc_tan(vars->aim.position[0] - moby->position[0],
                                                                     vars->aim.position[1] - moby->position[1])) > PAL_TO_USA_SPEED(PER_SEC(DEG(360)))) {
                    moby_set_state(moby, BARLOW_CREATURE_TURNS, -1);
                    barlow_creature_start_paired_anims(moby, 0x10, 4, 0, 8);
                } else {
                    barlow_creature_start_paired_anims(moby, 9, 6, 0, 8);
                    moby_set_state(moby, BARLOW_CREATURE_CHARGES_SHOT, -1);
                }
            } else if (vec_distance_xy(moby->position, vars->aim.moby->position) > 10.0f && vars->target_moby != 0 &&
                       vars->frames >= 3) {
                barlow_creature_start_paired_anims(moby, 3, 2, 0, 8);
                moby_set_state(moby, BARLOW_CREATURE_PAUSES, -1);
                vars->frames = 0;
            } else {
                moby_set_state(moby, BARLOW_CREATURE_TURNS, -1);
                barlow_creature_start_paired_anims(moby, 0x10, 4, 0, 8);
            }
            if (vars->target_moby != 0) {
                vars->frames = vars->frames + 1;
            } else {
                moby_set_state(moby, BARLOW_CREATURE_CHASES, -1);
                barlow_creature_start_paired_anims(moby, 6, 5, 0, 8);
                break;
            }
        } else if (moby_get_anim_value(moby) >= 2.8333335f && moby_get_anim_value(moby) < 3.25f && vars->target_moby != 0) {
            f32 muzzle_pos[4] __attribute__((aligned(16)));
            f32 offset[4] __attribute__((aligned(16)));

            if (FastDiffRots(moby->rot[2], fast_arc_tan(vars->aim.position[0] - moby->position[0],
                                                                 vars->aim.position[1] - moby->position[1])) < DEG(45)) {
                s32 light_id;
                PointLight *light;

                moby_transform_joint_to_world(*(u32 *)(vars->target_moby->pvars + 0x288), 0, muzzle_pos);
                offset[0] = FastCos(moby->rot[2]) * 0.1f;
                offset[1] = FastSin(moby->rot[2]) * 0.1f;
                offset[2] = 0.0f;
                FastVecAdd(muzzle_pos, muzzle_pos, offset);
                muzzle_pos[2] -= 0.05f;
                vec_copy(vars->end_size, muzzle_pos);
                FastVecSub(vars->aim_direction, vars->aim.position, muzzle_pos);
                vars->beam_length = 0.0f;
                moby_set_flag_bit(moby, 0);
                light_id = part_alloc_effect_slot_2_l00(moby->position, 5.0f, 0.0f, 1.0f, 0.0f, 0.0f);
                vars->light_slot = light_id;
                if (light_id >= 0) {
                    light = &g_point_lights_l04[light_id];
                    qcopy(light->position, vars->end_size);
                    light->radius = 5.0f;
                    light->red = 1.0f;
                    light->green = 0.0f;
                    light->position[2] = light->position[2] + 1.0f;
                    light->blue = 0.0f;
                    light->pad_0C = 0.0f;
                }
            } else {
                s32 light_id;
                PointLight *light;

                moby_transform_joint_to_world(*(u32 *)(vars->target_moby->pvars + 0x288), 0, muzzle_pos);
                offset[0] = FastCos(moby->rot[2]) * 0.1f;
                offset[1] = FastSin(moby->rot[2]) * 0.1f;
                offset[2] = 0.0f;
                FastVecAdd(muzzle_pos, muzzle_pos, offset);
                muzzle_pos[2] -= 0.05f;
                vec_copy(vars->end_size, muzzle_pos);
                offset[0] = FastCos(moby->rot[2]) * 25.0f;
                offset[1] = FastSin(moby->rot[2]) * 25.0f;
                offset[2] = 0.0f;
                FastVecAdd(offset, offset, moby->position);
                FastVecSub(vars->aim_direction, offset, muzzle_pos);
                vars->beam_length = 0.0f;
                moby_set_flag_bit(moby, 0);
                light_id = part_alloc_effect_slot_2_l00(moby->position, 5.0f, 0.0f, 1.0f, 0.0f, 0.0f);
                vars->light_slot = light_id;
                if (light_id >= 0) {
                    light = &g_point_lights_l04[light_id];
                    qcopy(light->position, vars->end_size);
                    light->radius = 5.0f;
                    light->red = 1.0f;
                    light->green = 0.0f;
                    light->position[2] = light->position[2] + 1.0f;
                    light->blue = 0.0f;
                    light->pad_0C = 0.0f;
                }
            }
        }
        anim_frame = moby_get_anim_value(moby);
        if (anim_frame < 2.8333335f || moby->seq != 0xA) {
            if (vars->target_moby != 0) {
                f32 muzzle_pos[4] __attribute__((aligned(16)));
                f32 offset[4] __attribute__((aligned(16)));
                f32 f;
                s32 spin;

                moby_transform_joint_to_world(*(u32 *)(vars->target_moby->pvars + 0x288), 0, muzzle_pos);
                offset[0] = FastCos(moby->rot[2]) * 0.1f;
                offset[1] = FastSin(moby->rot[2]) * 0.1f;
                offset[2] = 0.0f;
                FastVecAdd(muzzle_pos, muzzle_pos, offset);
                muzzle_pos[2] -= 0.05f;
                f = math_random_float_range(0.2f, 0.9f) * 0.2f * vars->anim;
                spin = math_random_int_below(2);
                if (spin == 0)
                    spin = spin - 1;
                part_spawn_ground_effect(muzzle_pos, 2, f * 0.3f, f, 0x804020FF, 0, spin, &g_zero_vector_l04, 0.0f, 0);
                part_spawn_ground_effect(muzzle_pos, 2, f * 0.04f, f * 0.4f, 0x7F6F6FFF, 1, -spin, &g_zero_vector_l04, 0.0f, 0);
                vars->anim = vars->anim + 1.0f;
            }
        }
        hit_power = (f32)vars->info.attack_damage[0];
        if (anim_frame >= 2.8333335f) {
            if (anim_frame < 7.8333335f) {
                if (moby->seq == 0xA) {
            u8 hit[0x30] __attribute__((aligned(16)));
            f32 temp_vec[4] __attribute__((aligned(16)));
                                    PointLight *light;
            f32 f, size_30pct, size_4pct, size_40pct;
            s32 spin;

            vars->beam_length = vars->beam_length + 1.2f;
            vec_scale_to_length(vars->beam_end, vars->aim_direction, vars->beam_length);
            make_hit_descriptor(hit, moby, 0x04000001, hit_power, vars->beam_end);
            *(u16 *)(hit + 0x1A) = (u16)moby->oclass;
            FastVecAdd(vars->beam_end, vars->end_size, vars->beam_end);
            if (CollLine(vars->end_size, vars->beam_end, 0, moby, hit) != 0) {
                vec_copy(vars->beam_end, ((u8 *)&g_collision_hit_l04 + 0x20));
                if (flag_is_third_pending_set(moby) == 0) {
                    part_spawn_paired_sparks_l04_pal(&g_collision_hit_l04.point.q, 0x1E);
                    moby_set_flag_bit(moby, 1);
                }
            }
            f = math_random_float_range(1.0f, 6.0f);
            spin = math_random_int_range(0x19, 0x23);
            if (spin == 0)
                spin = spin - 1;
            qcopy(temp_vec, vars->beam_end);
            temp_vec[2] -= 0.1f;
            size_30pct = f * 0.3f;
            part_spawn_ground_effect(temp_vec, 0x15, size_30pct, f, 0xFF000080, 0, spin, &g_zero_vector_l04, 0.0f, 0);
            spin = -spin;
            size_4pct = f * 0.04f;
            size_40pct = f * 0.4f;
            part_spawn_ground_effect(temp_vec, 4, size_4pct, size_40pct, 0x7F6F6FFF, 1, spin, &g_zero_vector_l04, 0.0f, 0);
            part_spawn_ground_effect(temp_vec, 0x11, size_40pct, f * 0.2f, 0xFF4080FF, 1, spin, &g_zero_vector_l04, 0.0f, 0);
            part_spawn_ground_effect(vars->end_size, 8, size_30pct, f, 0x80CA00CB, 0, spin, &g_zero_vector_l04, 0.0f, 0);
            part_spawn_ground_effect(vars->end_size, 8, size_4pct, size_40pct, 0x7F6F6FFF, 1, -spin, &g_zero_vector_l04, 0.0f, 0);
            gfx_add_draw_callback_third(object_draw_linked_beam, moby);
            if (vars->light_slot >= 0) {
                light = &g_point_lights_l04[vars->light_slot];
                qcopy(light->position, vars->beam_end);
                light->radius = 5.0f;
                light->red = 1.0f;
                light->green = 0.0f;
                light->position[2] = light->position[2] + 1.0f;
                light->blue = 0.0f;
                light->pad_0C = 0.0f;
            }
                }
            }
        }
        if (anim_frame >= 7.8333335f && anim_frame < 12.833334f && moby->seq == 0xA) {
                        
            if (vec_distance_xy(vars->end_size, vars->beam_end) > 0.5f) {
                u8 hit[0x30] __attribute__((aligned(16)));
                f32 temp_vec[4] __attribute__((aligned(16)));
                f32 spark_pos[4] __attribute__((aligned(16)));
                PointLight *light;
                f32 f, size_40pct;
                s32 spin;

                vars->beam_length = vars->beam_length + 1.2f;
                vec_scale_to_length(vars->beam_end, vars->aim_direction, vars->beam_length);
                make_hit_descriptor(hit, moby, 0x04000001, hit_power, vars->beam_end);
                *(u16 *)(hit + 0x1A) = (u16)moby->oclass;
                FastVecAdd(vars->beam_end, vars->end_size, vars->beam_end);
                if (CollLine(vars->end_size, vars->beam_end, 0, moby, hit) != 0) {
                    vec_copy(vars->beam_end, ((u8 *)&g_collision_hit_l04 + 0x20));
                    if (flag_is_third_pending_set(moby) == 0) {
                        part_spawn_paired_sparks_l04_pal(&g_collision_hit_l04.point.q, 0x1E);
                        moby_set_flag_bit(moby, 1);
                    }
                }
                vec_scale_to_length(temp_vec, vars->aim_direction, PAL_SPEED(PER_SEC(100)));
                FastVecAdd(vars->end_size, vars->end_size, temp_vec);
                f = math_random_float_range(1.0f, 6.0f);
                spin = math_random_int_range(0x19, 0x23);
                if (spin == 0)
                    spin = spin - 1;
                qcopy(spark_pos, vars->beam_end);
                spark_pos[2] -= 0.1f;
                part_spawn_ground_effect(spark_pos, 0x15, f * 0.3f, f, 0xFF000080, 0, spin, &g_zero_vector_l04, 0.0f, 0);
                spin = -spin;
                size_40pct = f * 0.4f;
                part_spawn_ground_effect(spark_pos, 4, f * 0.04f, size_40pct, 0x7F6F6FFF, 1, spin, &g_zero_vector_l04, 0.0f, 0);
                part_spawn_ground_effect(spark_pos, 0x11, size_40pct, f * 0.2f, 0xFF4080FF, 1, spin, &g_zero_vector_l04, 0.0f, 0);
                gfx_add_draw_callback_third(object_draw_linked_beam, moby);
                if (vars->light_slot >= 0) {
                    light = &g_point_lights_l04[vars->light_slot];
                    qcopy(light->position, vars->beam_end);
                    light->radius = 5.0f;
                    light->red = 1.0f;
                    light->green = 0.0f;
                    light->position[2] = light->position[2] + 1.0f;
                    light->blue = 0.0f;
                    light->pad_0C = 0.0f;
                }
            } else if (vars->light_slot >= 0) {
                gfx_free_point_light(vars->light_slot);
                vars->light_slot = -1;
            }
        } else if (anim_frame > 15.0f && moby->seq == 0xA) {
            if (vars->light_slot >= 0) {
                gfx_free_point_light(vars->light_slot);
                vars->light_slot = -1;
            }
        }
        break;
    }
    case BARLOW_CREATURE_PAUSES: {
        u8 *position = moby->position;

        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (vec_distance_xy(position, vars->aim.moby->position) < 25.0f && vars->target_moby != 0) {
                moby_set_state(moby, BARLOW_CREATURE_TURNS, -1);
                barlow_creature_start_paired_anims(moby, 5, 4, 0, 8);
            } else {
                moby_set_state(moby, BARLOW_CREATURE_CHASES, -1);
                barlow_creature_start_paired_anims(moby, 6, 5, 0, 8);
            }
        } else if (vec_distance_xy(position, vars->aim.moby->position) < 6.0f) {
            barlow_creature_start_paired_anims(moby, 9, 6, 0, 8);
            moby_set_state(moby, BARLOW_CREATURE_CHARGES_SHOT, -1);
        }
        break;
    }
    case BARLOW_CREATURE_TURNS:
        if (FastDiffRots(moby->rot[2], fast_arc_tan(vars->aim.position[0] - moby->position[0],
                                                             vars->aim.position[1] - moby->position[1])) <= PAL_TO_USA_SPEED(PER_SEC(DEG(360)))) {
            barlow_creature_start_paired_anims(moby, 9, 6, 0, 8);
            moby_set_state(moby, BARLOW_CREATURE_CHARGES_SHOT, -1);
        } else {
            moby_step_controller_pal(moby, moby->position, fast_arc_tan(vars->aim.moby->position[0] - moby->position[0],
                                                           vars->aim.moby->position[1] - moby->position[1]));
        }
        break;
    case BARLOW_CREATURE_JUMPS_DOWN:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (vars->is_beam_on == 0) {
                barlow_creature_start_paired_anims(moby, 5, 4, 0, 0);
                moby_set_state(moby, BARLOW_CREATURE_FOLLOWS_START_PATH, -1);
            } else {
                barlow_creature_start_paired_anims(moby, 5, 4, 0, 0);
                moby_set_state(moby, BARLOW_CREATURE_FOLLOWS_START_PATH_WITH_BEAM, -1);
            }
        } else if (moby->next_seq == 0xF) {
            moby_set_controller_speed_limits(moby, PAL_SPEED(PER_SEC(8)), PAL_SPEED(PER_SEC(4)), PAL_ACCEL(DEG_PER_SEC_SQ(2000)), PAL_SPEED(DEG(40)));
            path_follow_nodes_pal(moby, g_paths_l04[vars->previous_path]);
        }
        break;
    }
    barlow_creature_tick_timers(moby);
    if (moby->position[2] < 40.0f) {
        SetDeathBits_pal(moby, 0, 3);
        DeleteMoby(moby);
    }
}

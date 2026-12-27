#include "common.h"
#include "structs/path.h"
#include "structs/collision.h"
#include "structs/level_chunks.h"
#include "units.h"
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
#include "game/animation.h"
#include "game/gameplay.h"
#include "game/particles.h"
#include "game/render.h"
#include "game/moby.h"

/* barlow_creature_update: the level's state-machine update (switch on 0x95), twin of saur_beast_update.
   Its own -G8 unit with -frac2-hazard-labels (retail keeps the branch label on the mtc1 hazard
   nop before the 9.0f compare). What it took:
   - the hero block through the HeroView union view; switch bodies in retail address order;
     addressed block locals scoped so their stack slots are reused as retail does;
   - part_spawn_ground_effect declared with its float parameters interleaved
     (pos, size, f, f, color, mode, flag, vector, f, counter) and coll_process_hit as
     (pos, f, flag, obj, req): EABI passes floats in their own registers, so only the
     parameter order of the argument moves changes, and retail's order of those moves
     follows this prototype;
   - arg0 + 0x10 written out at each use in the 0x60 & 2 / 0x2AC|0x27C block instead of a
     local, so gcse gives the expression one reaching register with several sets; with a
     single set sched1's birthing-insn priority boost puts the reaching copy before the
     argument move and local-alloc ties the value to $a0 (retail: $v0, copied to $a0 and $s0). */

extern LevelChunks g_level_chunks_l04;
extern s32 g_current_game_mode_l04;
extern LevelPath *g_paths_l04[];
extern u8 *g_cuboids_l04[] __attribute__((sda));
extern Vec4 g_zero_vector_l04 __attribute__((sda));
extern PointLight g_point_lights_l04[];
extern CollisionHit g_collision_hit_l04;

extern s32 barlow_enemy_update_core(u8 *);
extern void barlow_creature_tick_timers(u8 *);
extern void object_draw_linked_beam(u8 *);
extern void object_move_along_anim_sparks(u8 *, void *);
extern void SelectRandomOtherLiveSlot(u8 *);
extern void SetDeathBits_us2(u8 *, s32, s32);
extern void DeleteMoby(void *);
extern int coll_sweep_from_object(void *, void *, s32, f32, f32, f32, s32, s32, s32);
extern s32 coll_process_hit(void *, f32, s32, void *, void *);
extern void *part_spawn_ground_effect(void *, u32, f32, f32, u32, u32, s32, void *, f32, s32);
extern s32 coll_test_hit_at_bone(void *, f32, f32, s32, s32, f32, s32, s32, s32);
extern s32 math_is_value_within_step_us2(u8 *, f32);
extern void barlow_creature_start_paired_anims(u8 *arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4);

/* Updates the main creature on this level. It picks its next action (idle, walk, chase, attack) based on the player and plays the matching animations and sounds. */
void barlow_creature_update_us2(Moby *moby) {
    BarlowCreatureVars *pvars;

    pvars = moby->pvars;
    if (g_level_chunks_l04.current == 1) {
        if (g_current_game_mode_l04 == GAME_MODE_CUTSCENE) {
            moby->collision = 0;
            moby->flags = (moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
        } else {
            moby->flags = (moby->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
            moby->collision = moby->pclass->collision;
        }
    }
    if (barlow_enemy_update_core(moby) != 0) {
        DeleteMoby(moby);
        return;
    }

    /* First pass, on the byte at 0x95 (probably the behavior mode): reactions to being hit and
       to noticing the player, which can change the state. */
    switch (moby->behavior) {
    case BARLOW_CREATURE_IS_CALM: {
        s32 home_slot;

        home_slot = pvars->home_slot;
        if (home_slot != -1)
            break;
        if (flag_set_second_pending(moby) != 0) {
            moby_set_controller_speed_limits(moby, PER_SEC_SQ(8), PER_SEC(4), DEG_PER_SEC(4), PER_SEC(DEG(360)));
            if (pvars->target_effect_size < 0.2f)
                barlow_creature_start_paired_anims(moby, 4, 3, 0, 0xC);
            if (pvars->previous_path != home_slot && pvars->path == home_slot) {
                barlow_creature_start_paired_anims(moby, 5, 4, 0, 0xC);
                moby_set_state(moby, BARLOW_CREATURE_FOLLOWS_START_PATH, -1);
            }
        }
        if (pvars->sees_near == 1 && g_hero.state.current != HERO_STATE_STAND_STILL) {
            if (pvars->path != -1) {
                barlow_creature_start_paired_anims(moby, 6, 5, 0, 0xA);
                moby_set_controller_speed_limits(moby, PER_SEC(1), 0.5f, DEG_PER_SEC(4), PER_SEC(DEG(360)));
                pvars->move.braking = PER_SEC_SQ(20);
                moby_set_state(moby, BARLOW_CREATURE_FOLLOWS_ENTER_PATH, BARLOW_CREATURE_FIGHTS);
            } else if (pvars->target_moby != 0) {
                moby_set_state(moby, BARLOW_CREATURE_NOTICES, BARLOW_CREATURE_FIGHTS);
            } else {
                barlow_creature_start_paired_anims(moby, 0, 2, 0, 0xA);
                moby_set_state(moby, BARLOW_CREATURE_NOTICES, BARLOW_CREATURE_FIGHTS);
            }
        } else if (pvars->was_hit != 0) {
            moby_set_state(moby, BARLOW_CREATURE_ROAMS, BARLOW_CREATURE_IS_ALERT);
            pvars->was_hit = 0;
            if (pvars->attack_delay < 0x12C)
                pvars->attack_delay = math_random_int_range(0x1E0, 0x258);
            if (pvars->previous_path != -1) {
                moby_set_state(moby, BARLOW_CREATURE_ROAMS, BARLOW_CREATURE_IS_ALERT);
                barlow_creature_start_paired_anims(moby, 4, 3, 0, 0xC);
            }
        } else if (pvars->attack_area != -1 &&
                   point_in_path_xy(pvars->aim.position, g_paths_l04[pvars->attack_area]->points,
                                 g_paths_l04[pvars->attack_area]->count) != 0) {
            barlow_creature_start_paired_anims(moby, 6, 5, 0, 0xA);
            moby_set_controller_speed_limits(moby, PER_SEC(1), 0.5f, DEG_PER_SEC(4), PER_SEC(DEG(360)));
            pvars->move.braking = PER_SEC_SQ(20);
            moby_set_state(moby, BARLOW_CREATURE_FOLLOWS_ENTER_PATH, BARLOW_CREATURE_FIGHTS);
        }
        break;
    }
    case BARLOW_CREATURE_IS_ALERT:
        if (flag_set_second_pending(moby) != 0)
            moby_set_controller_speed_limits(moby, 0.0033333334f, PER_SEC(6), DEG_PER_SEC(4), PER_SEC(DEG(360)));
        if (pvars->sees_near == 1 || pvars->sees_far == 1) {
            if (pvars->target_moby != 0) {
                moby_set_state(moby, BARLOW_CREATURE_NOTICES, BARLOW_CREATURE_FIGHTS);
            } else {
                barlow_creature_start_paired_anims(moby, 0, 2, 0, 0xA);
                moby_set_state(moby, BARLOW_CREATURE_NOTICES, BARLOW_CREATURE_FIGHTS);
            }
        } else if (pvars->attack_delay == 0 && pvars->unk_30C == 0) {
            moby_set_state(moby, BARLOW_CREATURE_STANDS, BARLOW_CREATURE_IS_CALM);
            barlow_creature_start_paired_anims(moby, 5, 4, 0, 0xC);
        }
        break;
    case BARLOW_CREATURE_FIGHTS:
        if (flag_set_second_pending(moby) != 0)
            moby_set_controller_speed_limits(moby, 0.0033333334f, PER_SEC(6), DEG_PER_SEC(4), PER_SEC(DEG(360)));
        if ((pvars->attack_area == -1 ||
             point_in_path_xy(pvars->aim.position, g_paths_l04[pvars->attack_area]->points,
                           g_paths_l04[pvars->attack_area]->count) == 0) &&
            pvars->sees_near != 1 && pvars->sees_far != 1) {
            if (moby->state == BARLOW_CREATURE_FOLLOWS_ENTER_PATH || moby->state == BARLOW_CREATURE_POUNCES || moby->state == BARLOW_CREATURE_RECOVERS) {
            } else if (moby->state == BARLOW_CREATURE_RUSHES) {
                barlow_creature_start_paired_anims(moby, 8, 0, 1, 3);
                moby_set_state(moby, BARLOW_CREATURE_POUNCES, -1);
            } else if (pvars->previous_path != -1 && pvars->path == -1) {
                barlow_creature_start_paired_anims(moby, 5, 4, 0, 0xC);
                moby_set_state(moby, BARLOW_CREATURE_FOLLOWS_START_PATH, BARLOW_CREATURE_IS_ALERT);
            } else {
                pvars->frames = 0;
                barlow_creature_start_paired_anims(moby, 3, 1, 0, 0xC);
                moby_set_state(moby, BARLOW_CREATURE_ROAMS, BARLOW_CREATURE_IS_ALERT);
                if (pvars->home_cuboid != -1) {
                    qcopy(pvars->home, g_cuboids_l04[0] + (pvars->home_cuboid << 7) + 0x30);
                    if (pvars->effect_size == 0.0f)
                        pvars->effect_size = 4.0f;
                }
                pvars->attack_delay = math_random_int_range(0x4B0, 0x514);
            }
        }
        break;
    case BARLOW_CREATURE_WAS_HIT: {
        s32 move_flags;
        s32 home_slot;

        move_flags = moby_dispatch_action_by_kind(moby, &pvars->reaction.fade.timer);
        if (move_flags & 1) {
            SetDeathBits_us2(moby, 0, 3);
            part_queue_moby_for_glow(moby, 0, 0);
            return;
        }
        if (move_flags & 2) {
            home_slot = pvars->home_slot;
            if (home_slot != -1) {
                barlow_creature_start_paired_anims(moby, 6, 5, 0, 0xA);
                moby_set_state(moby, BARLOW_CREATURE_IS_PUSHED_TO_SLOT, BARLOW_CREATURE_IS_CALM);
                pvars->unk_307 = 0x78;
            } else if (pvars->sees_near == 1 || pvars->sees_far == 1) {
                barlow_creature_start_paired_anims(moby, 6, 5, 0, 0xA);
                moby_set_state(moby, BARLOW_CREATURE_CHASES, BARLOW_CREATURE_FIGHTS);
            } else {
                moby_set_state(moby, BARLOW_CREATURE_ROAMS, BARLOW_CREATURE_IS_ALERT);
                barlow_creature_start_paired_anims(moby, 1, 1, 0, 0xA);
                pvars->attack_delay = math_random_int_range(0x244, 0x258);
                if (pvars->previous_path != -1) {
                    moby_set_state(moby, BARLOW_CREATURE_ROAMS, BARLOW_CREATURE_IS_ALERT);
                    barlow_creature_start_paired_anims(moby, 4, 3, 0, 0xC);
                }
            }
        }
        break;
    }
    }

    /* Second pass runs the current state (the one moby_set_state sets). */
    switch (moby->state) {
    case BARLOW_CREATURE_STANDS:
        if (pvars->target_effect_size > 0.2f) {
            fast_dec_word_timer(&pvars->timer_2BC);
            if (pvars->timer_2BC >= 0x15)
                pvars->speed = PER_SEC(4);
            else
                ApproachValue(&pvars->speed, 0.0f, PER_SEC_SQ(4));
            if (moby->next_seq == 5) {
                if (pvars->timer_2BC == 0) {
                    barlow_creature_start_paired_anims(moby, 1, 1, 0, 0xC);
                    if (math_random_int_below(2) == 1)
                        barlow_creature_start_paired_anims(moby, 0, 0, 0, 0xC);
                }
                moby_wander_around_home_point(moby, pvars->home, 0.35f, 0.25f);
            } else if (moby->next_seq < 2 && (moby->anim_flags & MOBY_ANIM_ENDED)) {
                pvars->timer_2BC = math_random_int_range(0x78, 0x2BC);
                barlow_creature_start_paired_anims(moby, 5, 4, 0, 0xC);
            }
        } else if (pvars->target_moby != 0 && (((u8 *)pvars->target_moby))[0x43] != 3) {
            barlow_creature_start_paired_anims(moby, 4, 3, 0, 0xC);
        }
        break;
    case BARLOW_CREATURE_FOLLOWS_START_PATH:
        if (path_follow_nodes(moby, g_paths_l04[pvars->previous_path]) != 0) {
            moby_set_state(moby, BARLOW_CREATURE_ENDS_PATH, -1);
            barlow_creature_start_paired_anims(moby, 4, 3, 0, 0xA);
            path_set_follower_nodes(moby, g_paths_l04[pvars->previous_path], 0, 1);
            pvars->is_beam_on = 1;
        }
        break;
    case BARLOW_CREATURE_FOLLOWS_START_PATH_WITH_BEAM:
        if (path_follow_nodes(moby, g_paths_l04[pvars->previous_path]) != 0) {
            moby_set_state(moby, BARLOW_CREATURE_ENDS_PATH, -1);
            barlow_creature_start_paired_anims(moby, 4, 3, 0, 0xA);
            path_set_follower_nodes(moby, g_paths_l04[pvars->previous_path], 1, 0);
            pvars->is_beam_on = 0;
        }
        break;
    case BARLOW_CREATURE_ENDS_PATH:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            barlow_creature_start_paired_anims(moby, 0xF, 0x17, 0, 7);
            moby_set_state(moby, BARLOW_CREATURE_JUMPS_DOWN, -1);
        }
        break;
    case BARLOW_CREATURE_WAITS_IN_SLOT:
        if (FastDecTimer(&pvars->timer_300) != 0) {
            barlow_creature_start_paired_anims(moby, 5, 4, 0, 0xA);
            SelectRandomOtherLiveSlot(moby);
            moby_set_state(moby, BARLOW_CREATURE_MOVES_TO_SLOT, BARLOW_CREATURE_IS_CALM);
        }
        break;
    case BARLOW_CREATURE_MOVES_TO_SLOT: {
        {
        f32 home_point[4] __attribute__((aligned(16)));

        vec_copy(home_point, pvars->aim_direction);
        moby_set_controller_speed_limits(moby, PER_SEC_SQ(1.6f), 0.02666667f, DEG_PER_SEC(4), PER_SEC(DEG(360)));
        moby_turn_toward_target_l01(moby, home_point);
        if (vec_distance_xy(moby->position, home_point) < 1.0f) {
            barlow_creature_start_paired_anims(moby, 1, 1, 0, 0xA);
            pvars->timer_300 = math_random_int_range(0x4B0, 0xBB8);
            moby_set_state(moby, BARLOW_CREATURE_WAITS_IN_SLOT, -1);
        }
        }
        break;
    }
    case BARLOW_CREATURE_IS_PUSHED_TO_SLOT: {
        {
        f32 home_point[4] __attribute__((aligned(16)));
        f32 max_speed;

        vec_copy(home_point, pvars->aim_direction);
        moby_set_controller_speed_limits(moby, 0.0006666667f, PER_SEC(2.4f), DEG_PER_SEC(4), PER_SEC(DEG(360)));
        object_move_along_anim_sparks(moby, home_point);
        max_speed = pvars->move.gravity * 30.0f;
        if (max_speed < pvars->move.velocity[2])
            pvars->move.velocity[2] = max_speed;
        if (vec_distance_xy(moby->position, home_point) < 1.0f || pvars->move.blocked_frames >= 0x3D) {
            barlow_creature_start_paired_anims(moby, 1, 1, 0, 0xA);
            pvars->timer_300 = math_random_int_range(0x4B0, 0xBB8);
            moby_set_state(moby, BARLOW_CREATURE_WAITS_IN_SLOT, -1);
        }
        }
        break;
    }
    case BARLOW_CREATURE_ROAMS:
        fast_dec_word_timer(&pvars->timer_2BC);
        if (pvars->timer_2BC >= 0x15)
            ApproachValue(&pvars->speed, PER_SEC(4), PER_SEC_SQ(7));
        else
            ApproachValue(&pvars->speed, 0.0f, PER_SEC_SQ(7));
        if (moby->next_seq == 6) {
            if (pvars->timer_2BC == 0) {
                barlow_creature_start_paired_anims(moby, 3, 2, 0, 0xC);
                if (math_random_int_below(2) == 1)
                    barlow_creature_start_paired_anims(moby, 4, 3, 0, 0xC);
            }
            moby_wander_around_home_point(moby, pvars->home, 0.35f, 0.25f);
        } else if ((u8)(moby->next_seq - 3) < 2 && (moby->anim_flags & MOBY_ANIM_ENDED)) {
            pvars->timer_2BC = math_random_int_range(0x78, 0x2BC);
            barlow_creature_start_paired_anims(moby, 6, 5, 0, 0xC);
        }
        break;
    case BARLOW_CREATURE_STARTS_PATH:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            barlow_creature_start_paired_anims(moby, 5, 4, 0, 0xC);
            moby_set_state(moby, BARLOW_CREATURE_FOLLOWS_START_PATH, -1);
        }
        break;
    case BARLOW_CREATURE_NOTICES:
        moby_turn_toward_position(moby, pvars->aim.moby, &pvars->turn_velocity, 0.001f, 0.01f, 0.1f);
        if (pvars->target_moby != 0) {
            moby_set_state(moby, BARLOW_CREATURE_TURNS, -1);
            barlow_creature_start_paired_anims(moby, 0x10, 4, 0, 0xA);
        } else if (pvars->unk_2D8 != 0) {
            moby_set_state(moby, BARLOW_CREATURE_RUSHES, -1);
            barlow_creature_start_paired_anims(moby, 7, 5, 0, 0xA);
        } else {
            moby_set_state(moby, BARLOW_CREATURE_CHASES, -1);
            barlow_creature_start_paired_anims(moby, 6, 5, 0, 0xA);
        }
        break;
    case BARLOW_CREATURE_CHASES:
        object_move_along_anim_sparks(moby, pvars->aim.position);
        pvars->idle_count = pvars->idle_count + 1;
        if (pvars->target_moby != 0) {
            if (vec_distance_xy(moby->position, pvars->aim.moby->position) < 20.0f &&
                FastDiffRots(moby->rot[2], fast_arc_tan(pvars->aim.position[0] - moby->position[0],
                                                                 pvars->aim.position[1] - moby->position[1])) < DEG(10)) {
                barlow_creature_start_paired_anims(moby, 9, 6, 0, 0xA);
                moby_set_state(moby, BARLOW_CREATURE_CHARGES_SHOT, -1);
            }
        } else {
            if (vec_distance_xy(moby->position, pvars->aim.moby->position) < 2.7f &&
                FastDiffRots(moby->rot[2], fast_arc_tan(pvars->aim.position[0] - moby->position[0],
                                                                 pvars->aim.position[1] - moby->position[1])) < DEG(20)) {
                barlow_creature_start_paired_anims(moby, 0xC, 0, 0, 5);
                moby_set_state(moby, BARLOW_CREATURE_CLAWS, -1);
            }
            if (vec_distance_xy(moby->position, pvars->aim.moby->position) > 2.7f && (moby->seq == 5 || moby->seq == 0x10)) {
                barlow_creature_start_paired_anims(moby, 6, 5, 0, 4);
                moby_set_controller_speed_limits(moby, 0.0033333334f, PER_SEC(6), DEG_PER_SEC(4), PER_SEC(DEG(360)));
            }
        }
        break;
    case BARLOW_CREATURE_RUSHES: {
        pvars->move.braking = PER_SEC_SQ(25);
        moby_set_controller_speed_limits(moby, 0.006666667f, PER_SEC(12), DEG_PER_SEC(4), PER_SEC(DEG(360)));
        moby_turn_toward_target_l01(moby, pvars->aim.position);
        moby_turn_toward_position(moby, pvars->aim.moby, &pvars->turn_velocity, 0.001f, 0.01f, 0.1f);
        pvars->idle_count = pvars->idle_count + 1;
        if (vec_distance_xy(moby->position, pvars->aim.moby->position) < 3.5f) {
            barlow_creature_start_paired_anims(moby, 8, 0, 1, 3);
            moby->anim_speed = 1.0f;
            moby_set_state(moby, BARLOW_CREATURE_POUNCES, -1);
        }
        {
        f32 pos[4] __attribute__((aligned(16)));
        f32 scaled[4] __attribute__((aligned(16)));
        f32 dir[4] __attribute__((aligned(16)));
        HitInfo hit __attribute__((aligned(16)));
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
        make_hit_descriptor(&hit, moby, 1, scaled, pvars->beam_damage);
        hit.strength = 1;
        hit.source_class = (u16)moby->oclass;
        hit.kind = 0;
        coll_process_hit(pos, 1.1f, 0, moby, &hit);
        coll_sweep_from_object(moby, pos, 0x10000, 1.1f, pvars->beam_damage * 4.0f, z, 0, 1, 0);
        }
        break;
    }
    case BARLOW_CREATURE_POUNCES: {
        u8 *position;

        position = moby->position;
        {
        f32 off[4] __attribute__((aligned(16)));
        moby_set_controller_speed_limits(moby, PER_SEC_SQ(15), PER_SEC(2), DEG_PER_SEC(4), PER_SEC(DEG(360)));
        off[0] = FastCos(moby->rot[2]) * 4.0f;
        off[1] = FastSin(moby->rot[2]) * 4.0f;
        off[2] = 0.0f;
        FastVecAdd(off, position, off);
        moby_turn_toward_target_l01(moby, pvars->aim.position);
        pvars->idle_count = pvars->idle_count + 1;
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            barlow_creature_start_paired_anims(moby, 2, 2, 0, 0xA);
            moby_set_state(moby, BARLOW_CREATURE_RECOVERS, -1);
            if (vec_distance_xy(position, g_hero.motion.pos) < 3.0f) {
                moby_set_controller_speed_limits(moby, PER_SEC_SQ(8), PER_SEC(4), DEG_PER_SEC(4), PER_SEC(DEG(360)));
                if (moby->next_seq != 0x11)
                    anim_start_blended(moby, 0x11, 0, 0xA);
                moby_set_state(moby, BARLOW_CREATURE_BACKS_OFF, -1);
            }
        }
        }
        {
        f32 pos[4] __attribute__((aligned(16)));
        f32 scaled[4] __attribute__((aligned(16)));
        f32 dir[4] __attribute__((aligned(16)));
        HitInfo hit __attribute__((aligned(16)));

        moby_transform_joint_to_world(moby, 1, pos);
        dir[0] = FastCos(moby->rot[2]);
        dir[1] = FastSin(moby->rot[2]);
        dir[2] = 2.0f;
        qcopy(scaled, dir);
        FastVecScale(scaled, scaled, 2.5f);
        scaled[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&hit, moby, 0x04000001, scaled, pvars->beam_damage);
        hit.strength = 1;
        hit.source_class = (u16)moby->oclass;
        hit.kind = 0;
        coll_process_hit(pos, 1.3f, 0, moby, &hit);
        }
        break;
    }
    case BARLOW_CREATURE_BACKS_OFF: {
        moby_set_controller_speed_limits(moby, PER_SEC_SQ(4), PER_SEC(2), DEG_PER_SEC(4), PER_SEC(DEG(360)));
        {
        f32 home_point[4] __attribute__((aligned(16)));

        vec_scale_to_length(home_point, moby->rot_rows, -5.5f);
        FastVecAdd(home_point, home_point, moby->position);
        moby_move_to_target_temp_limits(moby, home_point, 0x10, fast_arc_tan(home_point[0] - moby->position[0], home_point[1] - moby->position[1]), -1.0f, -1.0f);
        }
        if (moby->state_time >= 0x79) {
            pvars->move.braking = PER_SEC_SQ(3);
            if (pvars->target_moby != 0) {
                moby_set_controller_speed_limits(moby, PER_SEC_SQ(8), PER_SEC(4), DEG_PER_SEC(4), PER_SEC(DEG(360)));
                barlow_creature_start_paired_anims(moby, 9, 6, 0, 0xA);
                moby_set_state(moby, BARLOW_CREATURE_CHARGES_SHOT, -1);
            } else {
                moby_set_controller_speed_limits(moby, 0.0033333334f, PER_SEC(6), DEG_PER_SEC(4), PER_SEC(DEG(360)));
                barlow_creature_start_paired_anims(moby, 6, 5, 0, 0xA);
                moby_set_state(moby, BARLOW_CREATURE_CHASES, -1);
            }
        }
        break;
    }
    case BARLOW_CREATURE_RECOVERS:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            pvars->move.braking = PER_SEC_SQ(3);
            if (pvars->target_moby != 0) {
                moby_set_controller_speed_limits(moby, PER_SEC_SQ(8), PER_SEC(4), DEG_PER_SEC(4), PER_SEC(DEG(360)));
                barlow_creature_start_paired_anims(moby, 9, 6, 0, 0xA);
                moby_set_state(moby, BARLOW_CREATURE_CHARGES_SHOT, -1);
            } else {
                moby_set_controller_speed_limits(moby, 0.0033333334f, PER_SEC(6), DEG_PER_SEC(4), PER_SEC(DEG(360)));
                barlow_creature_start_paired_anims(moby, 6, 5, 0, 0xA);
                moby_set_state(moby, BARLOW_CREATURE_CHASES, -1);
            }
        }
        break;
    case BARLOW_CREATURE_FOLLOWS_ENTER_PATH:
        moby_set_controller_speed_limits(moby, 0.0033333334f, PER_SEC(6), DEG_PER_SEC(4), PER_SEC(DEG(360)));
        if (path_follow_nodes(moby, g_paths_l04[pvars->path]) != 0) {
            moby_set_state(moby, BARLOW_CREATURE_TURNS, -1);
            barlow_creature_start_paired_anims(moby, 0x10, 4, 0, 0xA);
            moby_set_controller_speed_limits(moby, 0.0033333334f, PER_SEC(6), DEG_PER_SEC(4), PER_SEC(DEG(360)));
            pvars->path = -1;
            pvars->move.braking = PER_SEC_SQ(3);
            pvars->attack_area = -1;
        }
        break;
    case BARLOW_CREATURE_CHARGES_SHOT: {
        f32 muzzle_pos[4] __attribute__((aligned(16)));
        f32 offset[4] __attribute__((aligned(16)));
        f32 f, anim_value;
        s32 spin;

        if (pvars->target_moby != 0 && moby->seq == 9) {
            moby_transform_joint_to_world(*(u32 *)(pvars->target_moby->pvars + 0x288), 0, muzzle_pos);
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
            pvars->anim = anim_value;
        }
        if (moby->state_time >= 0x2E) {
            barlow_creature_start_paired_anims(moby, 0xA, 7, 0, 0xA);
            moby_set_state(moby, BARLOW_CREATURE_SHOOTS, -1);
        }
        break;
    }
    case BARLOW_CREATURE_CLAWS: {
        f32 f;

        f = moby_get_anim_value(moby);
        if (moby->seq == 0xC && f >= 10.0f && f <= 15.0f)
            coll_test_hit_at_bone(moby, 1.0f, pvars->bite_damage, 1, 0x04000001, 1.0f, 0, 1, 0);
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (vec_distance_xy(moby->position, pvars->aim.moby->position) < 2.7f &&
                FastDiffRots(moby->rot[2], fast_arc_tan(pvars->aim.position[0] - moby->position[0],
                                                                 pvars->aim.position[1] - moby->position[1])) < DEG(20)) {
                barlow_creature_start_paired_anims(moby, 0xC, 0, 0, 0xA);
                moby_set_state(moby, BARLOW_CREATURE_CLAWS, -1);
            } else {
                moby_set_state(moby, BARLOW_CREATURE_CHASES, -1);
                barlow_creature_start_paired_anims(moby, 6, 5, 0, 0xA);
                moby_set_controller_speed_limits(moby, 0.0033333334f, PER_SEC(6), DEG_PER_SEC(4), PER_SEC(DEG(360)));
            }
        }
        break;
    }
    /* Beam attack: charge at the muzzle joint, then extend a beam with a moving point light
       during part of the animation. */
    case BARLOW_CREATURE_SHOOTS: {
        f32 anim_frame;
        f32 damage;

        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (vec_distance_xy(moby->position, pvars->aim.moby->position) < 25.0f && pvars->target_moby != 0 &&
                pvars->frames < 3) {
                if (FastDiffRots(moby->rot[2], fast_arc_tan(pvars->aim.position[0] - moby->position[0],
                                                                     pvars->aim.position[1] - moby->position[1])) > DEG(5)) {
                    moby_set_state(moby, BARLOW_CREATURE_TURNS, -1);
                    barlow_creature_start_paired_anims(moby, 0x10, 4, 0, 0xA);
                } else {
                    barlow_creature_start_paired_anims(moby, 9, 6, 0, 0xA);
                    moby_set_state(moby, BARLOW_CREATURE_CHARGES_SHOT, -1);
                }
            } else if (vec_distance_xy(moby->position, pvars->aim.moby->position) > 10.0f && pvars->target_moby != 0 &&
                       pvars->frames >= 3) {
                barlow_creature_start_paired_anims(moby, 3, 2, 0, 0xA);
                moby_set_state(moby, BARLOW_CREATURE_PAUSES, -1);
                pvars->frames = 0;
            } else {
                moby_set_state(moby, BARLOW_CREATURE_TURNS, -1);
                barlow_creature_start_paired_anims(moby, 0x10, 4, 0, 0xA);
            }
            if (pvars->target_moby != 0) {
                pvars->frames = pvars->frames + 1;
            } else {
                moby_set_state(moby, BARLOW_CREATURE_CHASES, -1);
                barlow_creature_start_paired_anims(moby, 6, 5, 0, 0xA);
                break;
            }
        } else if (math_is_value_within_step_us2(moby, 3.0f) != 0 && pvars->target_moby != 0) {
            f32 muzzle_pos[4] __attribute__((aligned(16)));
            f32 offset[4] __attribute__((aligned(16)));

            if (FastDiffRots(moby->rot[2], fast_arc_tan(pvars->aim.position[0] - moby->position[0],
                                                                 pvars->aim.position[1] - moby->position[1])) < DEG(45)) {
                s32 light_slot;
                PointLight *light;

                moby_transform_joint_to_world(*(u32 *)(pvars->target_moby->pvars + 0x288), 0, muzzle_pos);
                offset[0] = FastCos(moby->rot[2]) * 0.1f;
                offset[1] = FastSin(moby->rot[2]) * 0.1f;
                offset[2] = 0.0f;
                FastVecAdd(muzzle_pos, muzzle_pos, offset);
                muzzle_pos[2] -= 0.05f;
                vec_copy(pvars->end_size, muzzle_pos);
                FastVecSub(pvars->aim_direction, pvars->aim.position, muzzle_pos);
                pvars->beam_length = 0.0f;
                moby_set_flag_bit(moby, 0);
                light_slot = part_alloc_effect_slot_2_l00(moby->position, 5.0f, 0.0f, 1.0f, 0.0f, 0.0f);
                pvars->light_slot = light_slot;
                if (light_slot >= 0) {
                    light = &g_point_lights_l04[light_slot];
                    qcopy(light->position, pvars->end_size);
                    light->radius = 5.0f;
                    light->red = 1.0f;
                    light->green = 0.0f;
                    light->position[2] = light->position[2] + 1.0f;
                    light->blue = 0.0f;
                    light->pad_0C = 0.0f;
                }
            } else {
                s32 light_slot;
                PointLight *light;

                moby_transform_joint_to_world(*(u32 *)(pvars->target_moby->pvars + 0x288), 0, muzzle_pos);
                offset[0] = FastCos(moby->rot[2]) * 0.1f;
                offset[1] = FastSin(moby->rot[2]) * 0.1f;
                offset[2] = 0.0f;
                FastVecAdd(muzzle_pos, muzzle_pos, offset);
                muzzle_pos[2] -= 0.05f;
                vec_copy(pvars->end_size, muzzle_pos);
                offset[0] = FastCos(moby->rot[2]) * 25.0f;
                offset[1] = FastSin(moby->rot[2]) * 25.0f;
                offset[2] = 0.0f;
                FastVecAdd(offset, offset, moby->position);
                FastVecSub(pvars->aim_direction, offset, muzzle_pos);
                pvars->beam_length = 0.0f;
                moby_set_flag_bit(moby, 0);
                light_slot = part_alloc_effect_slot_2_l00(moby->position, 5.0f, 0.0f, 1.0f, 0.0f, 0.0f);
                pvars->light_slot = light_slot;
                if (light_slot >= 0) {
                    light = &g_point_lights_l04[light_slot];
                    qcopy(light->position, pvars->end_size);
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
        if (anim_frame < 3.0f || moby->seq != 0xA) {
            if (pvars->target_moby != 0) {
                f32 muzzle_pos[4] __attribute__((aligned(16)));
                f32 offset[4] __attribute__((aligned(16)));
                f32 f;
                s32 spin;

                moby_transform_joint_to_world(*(u32 *)(pvars->target_moby->pvars + 0x288), 0, muzzle_pos);
                offset[0] = FastCos(moby->rot[2]) * 0.1f;
                offset[1] = FastSin(moby->rot[2]) * 0.1f;
                offset[2] = 0.0f;
                FastVecAdd(muzzle_pos, muzzle_pos, offset);
                muzzle_pos[2] -= 0.05f;
                f = math_random_float_range(0.2f, 0.9f) * 0.2f * pvars->anim;
                spin = math_random_int_below(2);
                if (spin == 0)
                    spin = spin - 1;
                part_spawn_ground_effect(muzzle_pos, 2, f * 0.3f, f, 0x804020FF, 0, spin, &g_zero_vector_l04, 0.0f, 0);
                part_spawn_ground_effect(muzzle_pos, 2, f * 0.04f, f * 0.4f, 0x7F6F6FFF, 1, -spin, &g_zero_vector_l04, 0.0f, 0);
                pvars->anim = pvars->anim + 1.0f;
            }
        }
        damage = (f32)pvars->info.attack_damage[0];
        if (anim_frame >= 3.0f) {
            if (anim_frame < 9.0f) {
                if (moby->seq == 0xA) {
            HitInfo hit __attribute__((aligned(16)));
            f32 temp_vec[4] __attribute__((aligned(16)));
                                    PointLight *light;
            f32 f, size_30pct, size_4pct, size_40pct;
            s32 spin;

            pvars->beam_length = pvars->beam_length + 1.0f;
            vec_scale_to_length(pvars->beam_end, pvars->aim_direction, pvars->beam_length);
            make_hit_descriptor(&hit, moby, 0x04000001, pvars->beam_end, damage);
            hit.source_class = (u16)moby->oclass;
            FastVecAdd(pvars->beam_end, pvars->end_size, pvars->beam_end);
            if (CollLine(pvars->end_size, pvars->beam_end, 0, moby, &hit) != 0) {
                vec_copy(pvars->beam_end, ((u8 *)&g_collision_hit_l04 + 0x20));
                if (flag_is_third_pending_set(moby) == 0) {
                    part_spawn_paired_sparks_l04(&g_collision_hit_l04.point.q, 0x1E);
                    moby_set_flag_bit(moby, 1);
                }
            }
            f = math_random_float_range(1.0f, 6.0f);
            spin = math_random_int_range(0x19, 0x23);
            if (spin == 0)
                spin = spin - 1;
            qcopy(temp_vec, pvars->beam_end);
            temp_vec[2] -= 0.1f;
            size_30pct = f * 0.3f;
            part_spawn_ground_effect(temp_vec, 0x19, size_30pct, f, 0xFF000080, 0, spin, &g_zero_vector_l04, 0.0f, 0);
            spin = -spin;
            size_4pct = f * 0.04f;
            size_40pct = f * 0.4f;
            part_spawn_ground_effect(temp_vec, 5, size_4pct, size_40pct, 0x7F6F6FFF, 1, spin, &g_zero_vector_l04, 0.0f, 0);
            part_spawn_ground_effect(temp_vec, 0x14, size_40pct, f * 0.2f, 0xFF4080FF, 1, spin, &g_zero_vector_l04, 0.0f, 0);
            part_spawn_ground_effect(pvars->end_size, 0xA, size_30pct, f, 0x80CA00CB, 0, spin, &g_zero_vector_l04, 0.0f, 0);
            part_spawn_ground_effect(pvars->end_size, 0xA, size_4pct, size_40pct, 0x7F6F6FFF, 1, -spin, &g_zero_vector_l04, 0.0f, 0);
            gfx_add_draw_callback_third(object_draw_linked_beam, moby);
            if (pvars->light_slot >= 0) {
                light = &g_point_lights_l04[pvars->light_slot];
                qcopy(light->position, pvars->beam_end);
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
        if (anim_frame >= 9.0f && anim_frame < 15.0f && moby->seq == 0xA) {
                        
            if (vec_distance_xy(pvars->end_size, pvars->beam_end) > 0.5f) {
                HitInfo hit __attribute__((aligned(16)));
                f32 temp_vec[4] __attribute__((aligned(16)));
                f32 spark_pos[4] __attribute__((aligned(16)));
                PointLight *light;
                f32 f, size_40pct;
                s32 spin;

                pvars->beam_length = pvars->beam_length + 1.0f;
                vec_scale_to_length(pvars->beam_end, pvars->aim_direction, pvars->beam_length);
                make_hit_descriptor(&hit, moby, 0x04000001, pvars->beam_end, damage);
                hit.source_class = (u16)moby->oclass;
                FastVecAdd(pvars->beam_end, pvars->end_size, pvars->beam_end);
                if (CollLine(pvars->end_size, pvars->beam_end, 0, moby, &hit) != 0) {
                    vec_copy(pvars->beam_end, ((u8 *)&g_collision_hit_l04 + 0x20));
                    if (flag_is_third_pending_set(moby) == 0) {
                        part_spawn_paired_sparks_l04(&g_collision_hit_l04.point.q, 0x1E);
                        moby_set_flag_bit(moby, 1);
                    }
                }
                vec_scale_to_length(temp_vec, pvars->aim_direction, PER_SEC(100));
                FastVecAdd(pvars->end_size, pvars->end_size, temp_vec);
                f = math_random_float_range(1.0f, 6.0f);
                spin = math_random_int_range(0x19, 0x23);
                if (spin == 0)
                    spin = spin - 1;
                qcopy(spark_pos, pvars->beam_end);
                spark_pos[2] -= 0.1f;
                part_spawn_ground_effect(spark_pos, 0x19, f * 0.3f, f, 0xFF000080, 0, spin, &g_zero_vector_l04, 0.0f, 0);
                spin = -spin;
                size_40pct = f * 0.4f;
                part_spawn_ground_effect(spark_pos, 5, f * 0.04f, size_40pct, 0x7F6F6FFF, 1, spin, &g_zero_vector_l04, 0.0f, 0);
                part_spawn_ground_effect(spark_pos, 0x14, size_40pct, f * 0.2f, 0xFF4080FF, 1, spin, &g_zero_vector_l04, 0.0f, 0);
                gfx_add_draw_callback_third(object_draw_linked_beam, moby);
                if (pvars->light_slot >= 0) {
                    light = &g_point_lights_l04[pvars->light_slot];
                    qcopy(light->position, pvars->beam_end);
                    light->radius = 5.0f;
                    light->red = 1.0f;
                    light->green = 0.0f;
                    light->position[2] = light->position[2] + 1.0f;
                    light->blue = 0.0f;
                    light->pad_0C = 0.0f;
                }
            } else if (pvars->light_slot >= 0) {
                gfx_free_point_light(pvars->light_slot);
                pvars->light_slot = -1;
            }
        } else if (anim_frame > 15.0f && moby->seq == 0xA) {
            if (pvars->light_slot >= 0) {
                gfx_free_point_light(pvars->light_slot);
                pvars->light_slot = -1;
            }
        }
        break;
    }
    case BARLOW_CREATURE_PAUSES: {
        u8 *position = moby->position;

        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (vec_distance_xy(position, pvars->aim.moby->position) < 25.0f && pvars->target_moby != 0) {
                moby_set_state(moby, BARLOW_CREATURE_TURNS, -1);
                barlow_creature_start_paired_anims(moby, 5, 4, 0, 0xA);
            } else {
                moby_set_state(moby, BARLOW_CREATURE_CHASES, -1);
                barlow_creature_start_paired_anims(moby, 6, 5, 0, 0xA);
            }
        } else if (vec_distance_xy(position, pvars->aim.moby->position) < 6.0f) {
            barlow_creature_start_paired_anims(moby, 9, 6, 0, 0xA);
            moby_set_state(moby, BARLOW_CREATURE_CHARGES_SHOT, -1);
        }
        break;
    }
    case BARLOW_CREATURE_TURNS:
        if (FastDiffRots(moby->rot[2], fast_arc_tan(pvars->aim.position[0] - moby->position[0],
                                                             pvars->aim.position[1] - moby->position[1])) <= DEG(5)) {
            barlow_creature_start_paired_anims(moby, 9, 6, 0, 0xA);
            moby_set_state(moby, BARLOW_CREATURE_CHARGES_SHOT, -1);
        } else {
            moby_step_controller(moby, moby->position, fast_arc_tan(pvars->aim.moby->position[0] - moby->position[0],
                                                           pvars->aim.moby->position[1] - moby->position[1]));
        }
        break;
    case BARLOW_CREATURE_JUMPS_DOWN:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (pvars->is_beam_on == 0) {
                barlow_creature_start_paired_anims(moby, 5, 4, 0, 0);
                moby_set_state(moby, BARLOW_CREATURE_FOLLOWS_START_PATH, -1);
            } else {
                barlow_creature_start_paired_anims(moby, 5, 4, 0, 0);
                moby_set_state(moby, BARLOW_CREATURE_FOLLOWS_START_PATH_WITH_BEAM, -1);
            }
        } else if (moby->next_seq == 0xF) {
            moby_set_controller_speed_limits(moby, PER_SEC(8), PER_SEC(4), DEG_PER_SEC_SQ(2000), DEG(40));
            path_follow_nodes(moby, g_paths_l04[pvars->previous_path]);
        }
        break;
    }
    barlow_creature_tick_timers(moby);
    if (moby->position[2] < 40.0f) {
        SetDeathBits_us2(moby, 0, 3);
        DeleteMoby(moby);
    }
}

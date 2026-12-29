#include "common.h"
#include "structs/path.h"
#include "structs/collision.h"
#include "structs/level_chunks.h"
#include "units.h"
#include "pvars/saur_beast.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "vector_math.h"
#include "structs/point_light.h"
#include "game/collision.h"
#include "game/animation.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/particles.h"
#include "game/render.h"
#include "game/moby.h"

/* saur_beast_update: the level's state-machine update (switch on 0x95), twin of barlow_creature_update.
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

extern LevelChunks g_level_chunks_l11;
extern LevelPath *g_paths_l11[];
extern u8 *const g_moby_pool_start_l11[] __attribute__((sda));
extern u8 *g_cuboids_l11[] __attribute__((sda));
extern s32 g_active_rider_count[] __attribute__((sda));
extern Vec4 g_zero_vector_l11 __attribute__((sda));
extern PointLight g_point_lights_l11[];
extern CollisionHit g_collision_hit_l11;

extern void saur_beast_update_base_us2(u8 *);
extern void saur_beast_step_timer_clear_flags(u8 *);
extern void saur_beast_draw_beam(u8 *);
extern void joba_walk_and_scatter_dust(u8 *, void *);
extern void SetDeathBits_us2(u8 *, s32, s32);
extern void DeleteMoby(void *);
extern s32 coll_process_hit(void *, f32, s32, void *, void *);
extern void *part_spawn_ground_effect(void *, u32, f32, f32, u32, u32, s32, void *, f32, s32);
extern s32 coll_test_hit_at_bone(void *, f32, f32, s32, s32, f32, s32, s32, s32);
extern s32 moby_anim_passes_us2(u8 *, f32);
extern void anim_play_on_self_and_owner(u8 *arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4);

/* Updates the Jobian Saur-Beast each frame: picks its next action from its current state, walks toward or attacks the player, and puffs smoke and effects. */
void saur_beast_update_us2(Moby *saur) {
    SaurBeastVars *pvars;

    if (g_level_chunks_l11.current != 0 || g_hero.state.current == HERO_STATE_STAND_STILL) {
        saur->command = 1;
        saur->collision = 0;
        saur->flags = (saur->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
        return;
    }
    if (saur->command != 0) {
        saur->flags = (saur->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
        saur->collision = saur->pclass->collision;
        saur->command = 0;
    }
    pvars = saur->pvars;
    saur_beast_update_base_us2(saur);

    switch (saur->behavior) {
    case SAUR_BEAST_IS_CALM:
        if (moby_enters_behavior(saur) != 0) {
            moby_set_controller_speed_limits(saur, PER_SEC_SQ(8), PER_SEC(4), DEG_PER_SEC(4), PER_SEC(DEG(360)));
            if (pvars->start_glow_size < 0.2f)
                anim_play_on_self_and_owner(saur, 0, 0, 0, 0xC);
            if (pvars->start_path != -1) {
                anim_play_on_self_and_owner(saur, 5, 4, 0, 0xC);
                moby_set_state(saur, SAUR_BEAST_FOLLOWS_START_PATH, -1);
            }
        }
        if (pvars->attack_kind == 2 && g_hero.state.current != HERO_STATE_STAND_STILL && pvars->has_attacked == 0) {
            if (pvars->enter_path != -1) {
                anim_play_on_self_and_owner(saur, 6, 5, 0, 0xA);
                moby_set_controller_speed_limits(saur, PER_SEC(1), 0.5f, DEG_PER_SEC(4), PER_SEC(DEG(360)));
                pvars->move.braking = PER_SEC_SQ(20);
                moby_set_state(saur, SAUR_BEAST_FOLLOWS_ENTER_PATH, SAUR_BEAST_FIGHTS);
            } else if (pvars->target != 0) {
                moby_set_state(saur, SAUR_BEAST_NOTICES, SAUR_BEAST_FIGHTS);
            } else {
                anim_play_on_self_and_owner(saur, 2, 2, 0, 0xA);
                moby_set_state(saur, SAUR_BEAST_NOTICES, SAUR_BEAST_FIGHTS);
            }
        } else if (pvars->was_hit != 0) {
            moby_set_state(saur, SAUR_BEAST_ROAMS, SAUR_BEAST_IS_ALERT);
            pvars->was_hit = 0;
            if (pvars->call_delay < 0x12C)
                pvars->call_delay = math_random_int_range(0x1E0, 0x258);
            if (pvars->start_path != -1) {
                moby_set_state(saur, SAUR_BEAST_ROAMS, 0xC);
                anim_play_on_self_and_owner(saur, 4, 3, 0, 0xC);
            }
        } else if (pvars->area_path != -1 &&
                   point_in_path_xy(g_hero.motion.pos, g_paths_l11[pvars->area_path]->points,
                                 g_paths_l11[pvars->area_path]->count) != 0) {
            anim_play_on_self_and_owner(saur, 6, 5, 0, 0xA);
            moby_set_controller_speed_limits(saur, PER_SEC(1), 0.5f, DEG_PER_SEC(4), PER_SEC(DEG(360)));
            pvars->move.braking = PER_SEC_SQ(20);
            moby_set_state(saur, SAUR_BEAST_FOLLOWS_ENTER_PATH, SAUR_BEAST_FIGHTS);
        }
        break;
    case SAUR_BEAST_IS_ALERT:
        if (moby_enters_behavior(saur) != 0)
            moby_set_controller_speed_limits(saur, 0.0033333334f, PER_SEC(6), DEG_PER_SEC(4), PER_SEC(DEG(360)));
        if ((u16)(pvars->attack_kind - 1) < 2) {
            if (pvars->target != 0) {
                moby_set_state(saur, SAUR_BEAST_NOTICES, SAUR_BEAST_FIGHTS);
            } else if (pvars->enter_path != -1) {
                anim_play_on_self_and_owner(saur, 6, 5, 0, 0xA);
                moby_set_controller_speed_limits(saur, PER_SEC(1), 0.5f, DEG_PER_SEC(4), PER_SEC(DEG(360)));
                pvars->move.braking = PER_SEC_SQ(20);
                moby_set_state(saur, SAUR_BEAST_FOLLOWS_ENTER_PATH, SAUR_BEAST_FIGHTS);
            } else {
                anim_play_on_self_and_owner(saur, 2, 2, 0, 0xA);
                moby_set_state(saur, SAUR_BEAST_NOTICES, SAUR_BEAST_FIGHTS);
            }
        } else if (pvars->call_delay == 0) {
            moby_set_state(saur, SAUR_BEAST_STANDS, SAUR_BEAST_IS_CALM);
            anim_play_on_self_and_owner(saur, 5, 4, 0, 0xC);
        }
        break;
    case SAUR_BEAST_FIGHTS:
        if (moby_enters_behavior(saur) != 0)
            moby_set_controller_speed_limits(saur, 0.0033333334f, PER_SEC(6), DEG_PER_SEC(4), PER_SEC(DEG(360)));
        if (pvars->area_path == -1 ||
            point_in_path_xy(g_hero.motion.pos, g_paths_l11[pvars->area_path]->points,
                          g_paths_l11[pvars->area_path]->count) == 0) {
            if ((u16)(pvars->attack_kind - 1) >= 2) {
                if (saur->state == SAUR_BEAST_FOLLOWS_ENTER_PATH || saur->state == SAUR_BEAST_POUNCES || saur->state == SAUR_BEAST_RECOVERS) {
                } else if (saur->state == SAUR_BEAST_RUSHES) {
                    anim_play_on_self_and_owner(saur, 8, 0, 1, 3);
                    moby_set_state(saur, SAUR_BEAST_POUNCES, -1);
                } else if (pvars->start_path != -1 && pvars->enter_path == -1) {
                    anim_play_on_self_and_owner(saur, 5, 4, 0, 0xC);
                    moby_set_state(saur, SAUR_BEAST_FOLLOWS_START_PATH, SAUR_BEAST_IS_ALERT);
                } else {
                    pvars->roar_count = 0;
                    anim_play_on_self_and_owner(saur, 3, 1, 0, 0xC);
                    moby_set_state(saur, SAUR_BEAST_ROAMS, SAUR_BEAST_IS_ALERT);
                    if (pvars->home_cuboid != -1) {
                        qcopy(pvars->home, g_cuboids_l11[0] + (pvars->home_cuboid << 7) + 0x30);
                        if (pvars->glow_size == 0.0f)
                            pvars->glow_size = 4.0f;
                    }
                    pvars->call_delay = math_random_int_range(0x4B0, 0x514);
                }
            }
            if (g_hero.state.current == HERO_STATE_RIDE && pvars->ride_path != -1) {
                if (saur->next_seq != 6)
                    anim_start_blended(saur, 6, 0, math_random_int_range(5, 0xF));
                moby_set_state(saur, SAUR_BEAST_FOLLOWS_RIDE_PATH, SAUR_BEAST_SEES_GRIND);
                moby_set_controller_speed_limits(saur, 0.0033333334f, PER_SEC(6), DEG_PER_SEC_SQ(700), DEG_PER_SEC(900));
            }
            if (pvars->linked_moby != -1 && pvars->attack_kind != 2 && pvars->target != 0 &&
                (g_moby_pool_start_l11[0] + (pvars->linked_moby << 8))[0x20] != 2) {
                moby_set_state(saur, SAUR_BEAST_STARTS_FIGHT, SAUR_BEAST_IS_CALM);
                anim_play_on_self_and_owner(saur, 4, 1, 0, 0xF);
                saur->anim_speed = math_random_float_range(0.5f, 1.25f);
            }
        }
        break;
    case SAUR_BEAST_SEES_GRIND:
        if (g_hero.state.current != HERO_STATE_RIDE) {
            if (saur->next_seq != 6)
                anim_start_blended(saur, 6, 0, 0xA);
            moby_set_state(saur, SAUR_BEAST_CHASES, SAUR_BEAST_FIGHTS);
        }
        break;
    case SAUR_BEAST_WAS_HIT: {
        s32 action_flags;

        action_flags = moby_update_hit_reaction(saur, &pvars->reaction.fade.timer);
        if (action_flags & 1) {
            g_active_rider_count[0] = g_active_rider_count[0] - 1;
            SetDeathBits_us2(saur, 0, 3);
            part_queue_moby_for_glow(saur, 0, 0);
            return;
        }
        if (action_flags & 2) {
            if ((u16)(pvars->attack_kind - 1) < 2) {
                anim_play_on_self_and_owner(saur, 6, 5, 0, 0xA);
                moby_set_state(saur, SAUR_BEAST_CHASES, SAUR_BEAST_FIGHTS);
                if (pvars->linked_moby != -1) {
                    moby_set_state(saur, SAUR_BEAST_TURNS, -1);
                    anim_play_on_self_and_owner(saur, 0xF, 4, 0, 0xA);
                }
            } else {
                moby_set_state(saur, SAUR_BEAST_ROAMS, SAUR_BEAST_IS_ALERT);
                anim_play_on_self_and_owner(saur, 1, 1, 0, 0xA);
                pvars->call_delay = math_random_int_range(0x244, 0x258);
                if (pvars->start_path != -1) {
                    moby_set_state(saur, SAUR_BEAST_ROAMS, 0xC);
                    anim_play_on_self_and_owner(saur, 4, 3, 0, 0xC);
                }
            }
        }
        break;
    }
    }

    switch (saur->state) {
    case SAUR_BEAST_STANDS:
        if (pvars->start_glow_size > 0.2f) {
            fast_dec_word_timer(&pvars->timer);
            if (pvars->timer >= 0x15)
                pvars->beam_growth = PER_SEC(4);
            else
                ApproachValue(&pvars->beam_growth, 0.0f, PER_SEC_SQ(4));
            if (saur->next_seq == 5) {
                if (pvars->timer == 0) {
                    anim_play_on_self_and_owner(saur, 1, 1, 0, 0xC);
                    if (math_random_int_below(2) == 1)
                        anim_play_on_self_and_owner(saur, 0, 0, 0, 0xC);
                }
                moby_wander_around_home_point(saur, pvars->home, 0.35f, 0.25f);
            } else if (saur->next_seq < 2 && (saur->anim_flags & MOBY_ANIM_ENDED)) {
                pvars->timer = math_random_int_range(0x78, 0x2BC);
                anim_play_on_self_and_owner(saur, 5, 4, 0, 0xC);
            }
        } else if (pvars->target != 0 && (((u8 *)pvars->target))[0x43] != 0) {
            anim_play_on_self_and_owner(saur, 0, 0, 0, 0xC);
        }
        break;
    case SAUR_BEAST_STARTS_FIGHT:
        if ((g_moby_pool_start_l11[0] + (pvars->linked_moby << 8))[0x20] == 2 && pvars->target != 0) {
            moby_set_state(saur, SAUR_BEAST_ENDS_START, -1);
            anim_start_blended(pvars->target, 0xB, 0, 0xF);
        }
        break;
    case SAUR_BEAST_ENDS_START: {
        Moby *p;

        p = pvars->target;
        if ((p->anim_flags & MOBY_ANIM_ENDED) || p == 0)
            moby_set_state(saur, SAUR_BEAST_NOTICES, SAUR_BEAST_FIGHTS);
        break;
    }
    case SAUR_BEAST_FOLLOWS_START_PATH:
        if (pvars->start_path != -1 && path_follow_nodes(saur, g_paths_l11[pvars->start_path]) != 0) {
            moby_set_state(saur, SAUR_BEAST_ENDS_PATH, -1);
            anim_play_on_self_and_owner(saur, 4, 3, 0, 0xA);
            path_set_follower_nodes(saur, g_paths_l11[pvars->start_path], 0, 1);
            pvars->is_beam_on = 1;
        }
        break;
    case SAUR_BEAST_FOLLOWS_START_PATH_WITH_BEAM:
        if (pvars->start_path != -1 && path_follow_nodes(saur, g_paths_l11[pvars->start_path]) != 0) {
            moby_set_state(saur, SAUR_BEAST_ENDS_PATH, -1);
            anim_play_on_self_and_owner(saur, 4, 3, 0, 0xA);
            path_set_follower_nodes(saur, g_paths_l11[pvars->start_path], 1, 0);
            pvars->is_beam_on = 0;
        }
        break;
    case SAUR_BEAST_ENDS_PATH:
        if (saur->anim_flags & MOBY_ANIM_ENDED) {
            anim_play_on_self_and_owner(saur, 0xE, 0xA, 0, 7);
            moby_set_state(saur, SAUR_BEAST_JUMPS_DOWN, -1);
        }
        break;
    case SAUR_BEAST_FOLLOWS_RIDE_PATH:
        path_follow_nodes(saur, g_paths_l11[pvars->ride_path]);
        break;
    case SAUR_BEAST_ROAMS:
        fast_dec_word_timer(&pvars->timer);
        if (pvars->timer >= 0x15)
            ApproachValue(&pvars->beam_growth, PER_SEC(4), PER_SEC_SQ(7));
        else
            ApproachValue(&pvars->beam_growth, 0.0f, PER_SEC_SQ(7));
        if (saur->next_seq == 6) {
            if (pvars->timer == 0) {
                anim_play_on_self_and_owner(saur, 3, 2, 0, 0xC);
                if (math_random_int_below(2) == 1)
                    anim_play_on_self_and_owner(saur, 4, 3, 0, 0xC);
            }
            moby_wander_around_home_point(saur, pvars->home, 0.35f, 0.25f);
        } else if ((u8)(saur->next_seq - 3) < 2 && (saur->anim_flags & MOBY_ANIM_ENDED)) {
            pvars->timer = math_random_int_range(0x78, 0x2BC);
            anim_play_on_self_and_owner(saur, 6, 5, 0, 0xC);
        }
        break;
    case SAUR_BEAST_STARTS_PATH:
        if (saur->anim_flags & MOBY_ANIM_ENDED) {
            anim_play_on_self_and_owner(saur, 5, 4, 0, 0xC);
            moby_set_state(saur, SAUR_BEAST_FOLLOWS_START_PATH, -1);
        }
        break;
    case SAUR_BEAST_NOTICES:
        moby_turn_toward_position(saur, g_hero.moby, &pvars->turn_velocity, 0.001f, 0.01f, 0.1f);
        if (pvars->target != 0) {
            moby_set_state(saur, SAUR_BEAST_TURNS, -1);
            anim_play_on_self_and_owner(saur, 0xF, 4, 0, 0xA);
        } else if (pvars->is_guard != 0) {
            moby_set_state(saur, SAUR_BEAST_RUSHES, -1);
            anim_play_on_self_and_owner(saur, 7, 5, 0, 0xA);
        } else {
            moby_set_state(saur, SAUR_BEAST_CHASES, -1);
            anim_play_on_self_and_owner(saur, 6, 5, 0, 0xA);
        }
        break;
    case SAUR_BEAST_CHASES:
        joba_walk_and_scatter_dust(saur, g_hero.motion.pos);
        pvars->frames_near = pvars->frames_near + 1;
        if (pvars->target != 0) {
            if (vec_distance_xy(saur->position, g_hero.motion.pos) < 20.0f &&
                FastDiffRots(saur->rot[2], fast_arc_tan(g_hero.motion.pos[0] - saur->position[0],
                                                                 g_hero.motion.pos[1] - saur->position[1])) < DEG(10)) {
                anim_play_on_self_and_owner(saur, 9, 6, 0, 0xA);
                moby_set_state(saur, SAUR_BEAST_CHARGES_SHOT, -1);
            }
        } else {
            if (vec_distance_xy(saur->position, g_hero.motion.pos) < 2.7f &&
                FastDiffRots(saur->rot[2], fast_arc_tan(g_hero.motion.pos[0] - saur->position[0],
                                                                 g_hero.motion.pos[1] - saur->position[1])) < DEG(20)) {
                anim_play_on_self_and_owner(saur, 0xC, 0, 0, 5);
                moby_set_state(saur, SAUR_BEAST_CLAWS, -1);
            }
            if (vec_distance_xy(saur->position, g_hero.motion.pos) > 2.7f && (saur->seq == 5 || saur->seq == 0xF)) {
                anim_play_on_self_and_owner(saur, 6, 5, 0, 4);
                moby_set_controller_speed_limits(saur, 0.0033333334f, PER_SEC(6), DEG_PER_SEC(4), PER_SEC(DEG(360)));
            }
        }
        break;
    case SAUR_BEAST_RUSHES: {
        pvars->move.braking = PER_SEC_SQ(25);
        moby_set_controller_speed_limits(saur, 0.006666667f, PER_SEC(12), DEG_PER_SEC(4), PER_SEC(DEG(360)));
        moby_turn_toward_target_l01(saur, g_hero.motion.pos);
        moby_turn_toward_position(saur, g_hero.moby, &pvars->turn_velocity, 0.001f, 0.01f, 0.1f);
        pvars->frames_near = pvars->frames_near + 1;
        if (vec_distance_xy(saur->position, g_hero.motion.pos) < 2.1f) {
            anim_play_on_self_and_owner(saur, 8, 0, 1, 3);
            saur->anim_speed = 1.0f;
            moby_set_state(saur, SAUR_BEAST_POUNCES, -1);
        }
        {
        f32 pos[4] __attribute__((aligned(16)));
        f32 scaled[4] __attribute__((aligned(16)));
        f32 dir[4] __attribute__((aligned(16)));
        HitInfo hit_descriptor __attribute__((aligned(16)));

        moby_transform_joint_to_world(saur, 1, pos);
        dir[0] = FastCos(saur->rot[2]);
        dir[1] = FastSin(saur->rot[2]);
        dir[2] = 2.0f;
        qcopy(scaled, dir);
        FastVecScale(scaled, scaled, 2.5f);
        scaled[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&hit_descriptor, saur, 0x10001, scaled, pvars->beam_damage);
        hit_descriptor.strength = 1;
        hit_descriptor.source_class = (u16)saur->oclass;
        hit_descriptor.kind = 0;
        coll_process_hit(pos, 1.3f, 0, saur, &hit_descriptor);
        }
        break;
    }
    case SAUR_BEAST_POUNCES: {
        u8 *p;

        p = saur->position;
        {
        f32 ahead_pos[4] __attribute__((aligned(16)));
        moby_set_controller_speed_limits(saur, PER_SEC_SQ(15), PER_SEC(2), DEG_PER_SEC(4), PER_SEC(DEG(360)));
        ahead_pos[0] = FastCos(saur->rot[2]) * 4.0f;
        ahead_pos[1] = FastSin(saur->rot[2]) * 4.0f;
        ahead_pos[2] = 0.0f;
        FastVecAdd(ahead_pos, p, ahead_pos);
        moby_turn_toward_target_l01(saur, g_hero.motion.pos);
        pvars->frames_near = pvars->frames_near + 1;
        if (saur->anim_flags & MOBY_ANIM_ENDED) {
            anim_play_on_self_and_owner(saur, 2, 2, 0, 0xA);
            moby_set_state(saur, SAUR_BEAST_RECOVERS, -1);
            if (vec_distance_xy(p, g_hero.motion.pos) < 3.0f) {
                moby_set_controller_speed_limits(saur, PER_SEC_SQ(8), PER_SEC(4), DEG_PER_SEC(4), PER_SEC(DEG(360)));
                if (saur->next_seq != 0x10)
                    anim_start_blended(saur, 0x10, 0, 0xA);
                moby_set_state(saur, SAUR_BEAST_BACKS_OFF, -1);
            }
        }
        }
        {
        f32 pos[4] __attribute__((aligned(16)));
        f32 scaled[4] __attribute__((aligned(16)));
        f32 dir[4] __attribute__((aligned(16)));
        HitInfo hit_descriptor __attribute__((aligned(16)));

        moby_transform_joint_to_world(saur, 1, pos);
        dir[0] = FastCos(saur->rot[2]);
        dir[1] = FastSin(saur->rot[2]);
        dir[2] = 2.0f;
        qcopy(scaled, dir);
        FastVecScale(scaled, scaled, 2.5f);
        scaled[3] = HIT_PUSH_MARK;
        make_hit_descriptor(&hit_descriptor, saur, 0x10001, scaled, pvars->beam_damage);
        hit_descriptor.strength = 1;
        hit_descriptor.source_class = (u16)saur->oclass;
        hit_descriptor.kind = 0;
        coll_process_hit(pos, 1.3f, 0, saur, &hit_descriptor);
        }
        break;
    }
    case SAUR_BEAST_BACKS_OFF: {
        moby_set_controller_speed_limits(saur, PER_SEC_SQ(4), PER_SEC(2), DEG_PER_SEC(4), PER_SEC(DEG(360)));
        {
        f32 v[4] __attribute__((aligned(16)));

        vec_scale_to_length(v, saur->rot_rows, -5.5f);
        FastVecAdd(v, v, saur->position);
        moby_move_to_target_temp_limits(saur, v, 0x10, fast_arc_tan(v[0] - saur->position[0], v[1] - saur->position[1]), -1.0f, -1.0f);
        }
        if (saur->state_time >= 0x79) {
            pvars->move.braking = PER_SEC_SQ(3);
            if (pvars->target != 0) {
                moby_set_controller_speed_limits(saur, PER_SEC_SQ(8), PER_SEC(4), DEG_PER_SEC(4), PER_SEC(DEG(360)));
                anim_play_on_self_and_owner(saur, 9, 6, 0, 0xA);
                moby_set_state(saur, SAUR_BEAST_CHARGES_SHOT, -1);
            } else {
                moby_set_controller_speed_limits(saur, 0.0033333334f, PER_SEC(6), DEG_PER_SEC(4), PER_SEC(DEG(360)));
                anim_play_on_self_and_owner(saur, 6, 5, 0, 0xA);
                moby_set_state(saur, SAUR_BEAST_CHASES, -1);
            }
        }
        break;
    }
    case SAUR_BEAST_RECOVERS:
        if (saur->anim_flags & MOBY_ANIM_ENDED) {
            pvars->move.braking = PER_SEC_SQ(3);
            if (pvars->target != 0) {
                moby_set_controller_speed_limits(saur, PER_SEC_SQ(8), PER_SEC(4), DEG_PER_SEC(4), PER_SEC(DEG(360)));
                anim_play_on_self_and_owner(saur, 9, 6, 0, 0xA);
                moby_set_state(saur, SAUR_BEAST_CHARGES_SHOT, -1);
            } else {
                moby_set_controller_speed_limits(saur, 0.0033333334f, PER_SEC(6), DEG_PER_SEC(4), PER_SEC(DEG(360)));
                anim_play_on_self_and_owner(saur, 6, 5, 0, 0xA);
                moby_set_state(saur, SAUR_BEAST_CHASES, -1);
            }
        }
        break;
    case SAUR_BEAST_FOLLOWS_ENTER_PATH:
        moby_set_controller_speed_limits(saur, 0.0033333334f, PER_SEC(6), DEG_PER_SEC(4), PER_SEC(DEG(360)));
        if (path_follow_nodes(saur, g_paths_l11[pvars->enter_path]) != 0) {
            moby_set_state(saur, SAUR_BEAST_TURNS, -1);
            anim_play_on_self_and_owner(saur, 0xF, 4, 0, 0xA);
            moby_set_controller_speed_limits(saur, 0.0033333334f, PER_SEC(6), DEG_PER_SEC(4), PER_SEC(DEG(360)));
            pvars->move.braking = PER_SEC_SQ(3);
            pvars->enter_path = -1;
            pvars->area_path = -1;
            if (pvars->target == 0)
                moby_set_state(saur, SAUR_BEAST_NOTICES, SAUR_BEAST_FIGHTS);
        }
        break;
    case SAUR_BEAST_CHARGES_SHOT: {
        f32 spark_pos[4] __attribute__((aligned(16)));
        f32 spark_offset[4] __attribute__((aligned(16)));
        f32 f, g;
        s32 n;

        if (pvars->target != 0 && saur->seq == 9) {
            moby_transform_joint_to_world(*(u32 *)(pvars->target->pvars + 0x278), 0, spark_pos);
            spark_offset[0] = FastCos(saur->rot[2]) * 0.1f;
            spark_offset[1] = FastSin(saur->rot[2]) * 0.1f;
            spark_offset[2] = 0.0f;
            FastVecAdd(spark_pos, spark_pos, spark_offset);
            spark_pos[2] -= 0.05f;
            g = moby_get_anim_value(saur);
            f = math_random_float_range(0.2f, 0.9f) * 0.2f * g;
            n = math_random_int_below(2);
            if (n == 0)
                n = n - 1;
            part_spawn_ground_effect(spark_pos, 2, f * 0.3f, f, 0x804020FF, 0, n, &g_zero_vector_l11, 0.0f, 0);
            part_spawn_ground_effect(spark_pos, 2, f * 0.04f, f * 0.4f, 0x7F6F6FFF, 1, -n, &g_zero_vector_l11, 0.0f, 0);
            pvars->beam_frames = g;
        }
        if (saur->anim_flags & MOBY_ANIM_ENDED) {
            anim_play_on_self_and_owner(saur, 0xA, 7, 0, 0xA);
            moby_set_state(saur, SAUR_BEAST_SHOOTS, -1);
        }
        break;
    }
    case SAUR_BEAST_CLAWS: {
        f32 f;

        f = moby_get_anim_value(saur);
        if (saur->seq == 0xC && f >= 10.0f && f <= 15.0f)
            coll_test_hit_at_bone(saur, 1.0f, pvars->hit_damage, 1, 1, 1.0f, 0, 1, 0);
        if (saur->anim_flags & MOBY_ANIM_ENDED) {
            if (vec_distance_xy(saur->position, g_hero.motion.pos) < 2.7f &&
                FastDiffRots(saur->rot[2], fast_arc_tan(g_hero.motion.pos[0] - saur->position[0],
                                                                 g_hero.motion.pos[1] - saur->position[1])) < DEG(20)) {
                anim_play_on_self_and_owner(saur, 0xC, 0, 0, 0xA);
                moby_set_state(saur, SAUR_BEAST_CLAWS, -1);
            } else {
                moby_set_state(saur, SAUR_BEAST_CHASES, -1);
                anim_play_on_self_and_owner(saur, 6, 5, 0, 0xA);
                moby_set_controller_speed_limits(saur, 0.0033333334f, PER_SEC(6), DEG_PER_SEC(4), PER_SEC(DEG(360)));
            }
        }
        break;
    }
    /* Fires the beam from the rider's gun: aims on frame 3, extends it until frame 9, then pulls
       in its tail. */
    case SAUR_BEAST_SHOOTS: {
        f32 anim_time;
        f32 beam_damage;

        if (pvars->target == 0) {
            moby_set_state(saur, SAUR_BEAST_CHASES, -1);
            anim_play_on_self_and_owner(saur, 6, 5, 0, 0xA);
        }
        if (saur->anim_flags & MOBY_ANIM_ENDED) {
            if (vec_distance_xy(saur->position, g_hero.motion.pos) < 25.0f && pvars->target != 0 &&
                pvars->roar_count < 3) {
                if (FastDiffRots(saur->rot[2], fast_arc_tan(g_hero.motion.pos[0] - saur->position[0],
                                                                     g_hero.motion.pos[1] - saur->position[1])) > DEG(5)) {
                    moby_set_state(saur, SAUR_BEAST_TURNS, -1);
                    anim_play_on_self_and_owner(saur, 0xF, 4, 0, 0xA);
                } else {
                    anim_play_on_self_and_owner(saur, 9, 6, 0, 0xA);
                    moby_set_state(saur, SAUR_BEAST_CHARGES_SHOT, -1);
                }
            } else if (vec_distance_xy(saur->position, g_hero.motion.pos) > 10.0f && pvars->target != 0 &&
                       pvars->roar_count >= 3 && pvars->linked_moby == -1) {
                anim_play_on_self_and_owner(saur, 3, 2, 0, 0xA);
                moby_set_state(saur, SAUR_BEAST_PAUSES, -1);
                pvars->roar_count = 0;
            } else {
                moby_set_state(saur, SAUR_BEAST_TURNS, -1);
                anim_play_on_self_and_owner(saur, 0xF, 4, 0, 0xA);
            }
            if (pvars->target != 0) {
                pvars->roar_count = pvars->roar_count + 1;
            } else {
                moby_set_state(saur, SAUR_BEAST_CHASES, -1);
                anim_play_on_self_and_owner(saur, 6, 5, 0, 0xA);
                break;
            }
        } else if (moby_anim_passes_us2(saur, 3.0f) != 0 && pvars->target != 0) {
            f32 spark_pos[4] __attribute__((aligned(16)));
            f32 spark_offset[4] __attribute__((aligned(16)));

            if (FastDiffRots(saur->rot[2], fast_arc_tan(g_hero.motion.pos[0] - saur->position[0],
                                                                 g_hero.motion.pos[1] - saur->position[1])) < DEG(45)) {
                s32 light_slot;
                PointLight *light_entry;

                moby_transform_joint_to_world(*(u32 *)(pvars->target->pvars + 0x278), 0, spark_pos);
                spark_offset[0] = FastCos(saur->rot[2]) * 0.1f;
                spark_offset[1] = FastSin(saur->rot[2]) * 0.1f;
                spark_offset[2] = 0.0f;
                FastVecAdd(spark_pos, spark_pos, spark_offset);
                spark_pos[2] -= 0.05f;
                vec_copy(pvars->end_size, spark_pos);
                FastVecSub(pvars->beam_velocity, g_hero.motion.near_ground_point, spark_pos);
                pvars->beam_length = 0.0f;
                moby_switch(saur, 0);
                light_slot = part_alloc_effect_slot_2_l00(saur->position, 5.0f, 0.0f, 1.0f, 0.0f, 0.0f);
                pvars->light_slot = light_slot;
                if (light_slot >= 0) {
                    light_entry = &g_point_lights_l11[light_slot];
                    qcopy(light_entry->position, pvars->end_size);
                    light_entry->radius = 5.0f;
                    light_entry->red = 1.0f;
                    light_entry->green = 0.0f;
                    light_entry->position[2] = light_entry->position[2] + 1.0f;
                    light_entry->blue = 0.0f;
                    light_entry->pad_0C = 0.0f;
                }
            } else {
                s32 light_slot;
                PointLight *light_entry;

                moby_transform_joint_to_world(*(u32 *)(pvars->target->pvars + 0x278), 0, spark_pos);
                spark_offset[0] = FastCos(saur->rot[2]) * 0.1f;
                spark_offset[1] = FastSin(saur->rot[2]) * 0.1f;
                spark_offset[2] = 0.0f;
                FastVecAdd(spark_pos, spark_pos, spark_offset);
                spark_pos[2] -= 0.05f;
                vec_copy(pvars->end_size, spark_pos);
                spark_offset[0] = FastCos(saur->rot[2]) * 25.0f;
                spark_offset[1] = FastSin(saur->rot[2]) * 25.0f;
                spark_offset[2] = 0.0f;
                FastVecAdd(spark_offset, spark_offset, saur->position);
                FastVecSub(pvars->beam_velocity, spark_offset, spark_pos);
                pvars->beam_length = 0.0f;
                moby_switch(saur, 0);
                light_slot = part_alloc_effect_slot_2_l00(saur->position, 5.0f, 0.0f, 1.0f, 0.0f, 0.0f);
                pvars->light_slot = light_slot;
                if (light_slot >= 0) {
                    light_entry = &g_point_lights_l11[light_slot];
                    qcopy(light_entry->position, pvars->end_size);
                    light_entry->radius = 5.0f;
                    light_entry->red = 1.0f;
                    light_entry->green = 0.0f;
                    light_entry->position[2] = light_entry->position[2] + 1.0f;
                    light_entry->blue = 0.0f;
                    light_entry->pad_0C = 0.0f;
                }
            }
        }
        anim_time = moby_get_anim_value(saur);
        if (anim_time < 3.0f || saur->seq != 0xA) {
            if (pvars->target != 0) {
                f32 spark_pos[4] __attribute__((aligned(16)));
                f32 spark_offset[4] __attribute__((aligned(16)));
                f32 f;
                s32 n;

                moby_transform_joint_to_world(*(u32 *)(pvars->target->pvars + 0x278), 0, spark_pos);
                spark_offset[0] = FastCos(saur->rot[2]) * 0.1f;
                spark_offset[1] = FastSin(saur->rot[2]) * 0.1f;
                spark_offset[2] = 0.0f;
                FastVecAdd(spark_pos, spark_pos, spark_offset);
                spark_pos[2] -= 0.05f;
                f = math_random_float_range(0.2f, 0.9f) * 0.2f * pvars->beam_frames;
                n = math_random_int_below(2);
                if (n == 0)
                    n = n - 1;
                part_spawn_ground_effect(spark_pos, 2, f * 0.3f, f, 0x804020FF, 0, n, &g_zero_vector_l11, 0.0f, 0);
                part_spawn_ground_effect(spark_pos, 2, f * 0.04f, f * 0.4f, 0x7F6F6FFF, 1, -n, &g_zero_vector_l11, 0.0f, 0);
                pvars->beam_frames = pvars->beam_frames + 1.0f;
            }
        }
        beam_damage = (f32)pvars->info.attack_damage[0];
        if (anim_time >= 3.0f) {
            if (anim_time < 9.0f) {
                if (saur->seq == 0xA) {
            HitInfo hit_descriptor __attribute__((aligned(16)));
            f32 beam_end_pos[4] __attribute__((aligned(16)));
                                    PointLight *light_entry;
            f32 f, fire_size, spark_size, spark_size_end;
            s32 n;

            pvars->beam_length = pvars->beam_length + 1.0f;
            vec_scale_to_length(pvars->beam_step, pvars->beam_velocity, pvars->beam_length);
            make_hit_descriptor(&hit_descriptor, saur, 1, pvars->beam_step, beam_damage);
            hit_descriptor.source_class = (u16)saur->oclass;
            FastVecAdd(pvars->beam_step, pvars->end_size, pvars->beam_step);
            if (CollLine(pvars->end_size, pvars->beam_step, 0, saur, &hit_descriptor) != 0) {
                vec_copy(pvars->beam_step, ((u8 *)&g_collision_hit_l11 + 0x20));
                if (moby_is_switched_on(saur) == 0) {
                    part_spawn_paired_sparks_l04(&g_collision_hit_l11.point.q, 6);
                    moby_switch(saur, 1);
                }
            }
            f = math_random_float_range(1.0f, 6.0f);
            n = math_random_int_range(0x19, 0x23);
            if (n == 0)
                n = n - 1;
            qcopy(beam_end_pos, pvars->beam_step);
            beam_end_pos[2] -= 0.1f;
            fire_size = f * 0.3f;
            part_spawn_ground_effect(beam_end_pos, 0x19, fire_size, f, 0xFF000080, 0, n, &g_zero_vector_l11, 0.0f, 0);
            n = -n;
            spark_size = f * 0.04f;
            spark_size_end = f * 0.4f;
            part_spawn_ground_effect(beam_end_pos, 5, spark_size, spark_size_end, 0x7F6F6FFF, 1, n, &g_zero_vector_l11, 0.0f, 0);
            part_spawn_ground_effect(beam_end_pos, 0x14, spark_size_end, f * 0.2f, 0xFF4080FF, 1, n, &g_zero_vector_l11, 0.0f, 0);
            part_spawn_ground_effect(pvars->end_size, 0xA, fire_size, f, 0x80CA00CB, 0, n, &g_zero_vector_l11, 0.0f, 0);
            part_spawn_ground_effect(pvars->end_size, 0xA, spark_size, spark_size_end, 0x7F6F6FFF, 1, -n, &g_zero_vector_l11, 0.0f, 0);
            gfx_add_draw_callback_first(saur_beast_draw_beam, saur);
            if (pvars->light_slot >= 0) {
                light_entry = &g_point_lights_l11[pvars->light_slot];
                qcopy(light_entry->position, pvars->beam_step);
                light_entry->radius = 5.0f;
                light_entry->red = 1.0f;
                light_entry->green = 0.0f;
                light_entry->position[2] = light_entry->position[2] + 1.0f;
                light_entry->blue = 0.0f;
                light_entry->pad_0C = 0.0f;
            }
                }
            }
        }
        if (anim_time >= 9.0f && anim_time < 15.0f && saur->seq == 0xA) {
                        
            if (vec_distance_xy(pvars->end_size, pvars->beam_step) > PER_SEC(100)) {
                HitInfo hit_descriptor __attribute__((aligned(16)));
                f32 beam_end_pos[4] __attribute__((aligned(16)));
                f32 beam_tip_pos[4] __attribute__((aligned(16)));
                PointLight *light_entry;
                f32 f, spark_size_end;
                s32 n;

                pvars->beam_length = pvars->beam_length + 1.0f;
                vec_scale_to_length(pvars->beam_step, pvars->beam_velocity, pvars->beam_length);
                make_hit_descriptor(&hit_descriptor, saur, 1, pvars->beam_step, beam_damage);
                hit_descriptor.source_class = (u16)saur->oclass;
                FastVecAdd(pvars->beam_step, pvars->end_size, pvars->beam_step);
                if (CollLine(pvars->end_size, pvars->beam_step, 0, saur, &hit_descriptor) != 0) {
                    vec_copy(pvars->beam_step, ((u8 *)&g_collision_hit_l11 + 0x20));
                    if (moby_is_switched_on(saur) == 0) {
                        part_spawn_paired_sparks_l04(&g_collision_hit_l11.point.q, 6);
                        moby_switch(saur, 1);
                    }
                }
                vec_scale_to_length(beam_end_pos, pvars->beam_velocity, PER_SEC(100));
                FastVecAdd(pvars->end_size, pvars->end_size, beam_end_pos);
                f = math_random_float_range(1.0f, 6.0f);
                n = math_random_int_range(0x19, 0x23);
                if (n == 0)
                    n = n - 1;
                qcopy(beam_tip_pos, pvars->beam_step);
                beam_tip_pos[2] -= 0.1f;
                part_spawn_ground_effect(beam_tip_pos, 0x19, f * 0.3f, f, 0xFF000080, 0, n, &g_zero_vector_l11, 0.0f, 0);
                n = -n;
                spark_size_end = f * 0.4f;
                part_spawn_ground_effect(beam_tip_pos, 5, f * 0.04f, spark_size_end, 0x7F6F6FFF, 1, n, &g_zero_vector_l11, 0.0f, 0);
                part_spawn_ground_effect(beam_tip_pos, 0x14, spark_size_end, f * 0.2f, 0xFF4080FF, 1, n, &g_zero_vector_l11, 0.0f, 0);
                gfx_add_draw_callback_first(saur_beast_draw_beam, saur);
                if (pvars->light_slot >= 0) {
                    light_entry = &g_point_lights_l11[pvars->light_slot];
                    qcopy(light_entry->position, pvars->beam_step);
                    light_entry->radius = 5.0f;
                    light_entry->red = 1.0f;
                    light_entry->green = 0.0f;
                    light_entry->position[2] = light_entry->position[2] + 1.0f;
                    light_entry->blue = 0.0f;
                    light_entry->pad_0C = 0.0f;
                }
            } else if (pvars->light_slot >= 0) {
                gfx_free_point_light(pvars->light_slot);
                pvars->light_slot = -1;
            }
        } else if (anim_time > 15.0f && saur->seq == 0xA) {
            if (pvars->light_slot >= 0) {
                gfx_free_point_light(pvars->light_slot);
                pvars->light_slot = -1;
            }
        }
        break;
    }
    case SAUR_BEAST_PAUSES: {
        u8 *p = saur->position;

        if (saur->anim_flags & MOBY_ANIM_ENDED) {
            if (vec_distance_xy(p, g_hero.motion.pos) < 25.0f && pvars->target != 0) {
                moby_set_state(saur, SAUR_BEAST_TURNS, -1);
                anim_play_on_self_and_owner(saur, 5, 4, 0, 0xA);
            } else {
                moby_set_state(saur, SAUR_BEAST_CHASES, -1);
                anim_play_on_self_and_owner(saur, 6, 5, 0, 0xA);
            }
        } else if (vec_distance_xy(p, g_hero.motion.pos) < 6.0f) {
            anim_play_on_self_and_owner(saur, 9, 6, 0, 0xA);
            moby_set_state(saur, SAUR_BEAST_CHARGES_SHOT, -1);
        }
        break;
    }
    case SAUR_BEAST_TURNS:
        if (FastDiffRots(saur->rot[2], fast_arc_tan(g_hero.motion.pos[0] - saur->position[0],
                                                             g_hero.motion.pos[1] - saur->position[1])) <= DEG(5)) {
            anim_play_on_self_and_owner(saur, 9, 6, 0, 0xA);
            moby_set_state(saur, SAUR_BEAST_CHARGES_SHOT, -1);
        } else {
            moby_step_controller(saur, saur->position, fast_arc_tan(g_hero.motion.pos[0] - saur->position[0],
                                                           g_hero.motion.pos[1] - saur->position[1]));
        }
        break;
    case SAUR_BEAST_JUMPS_DOWN:
        if (saur->anim_flags & MOBY_ANIM_ENDED) {
            if (pvars->is_beam_on == 0) {
                anim_play_on_self_and_owner(saur, 5, 4, 0, 0);
                moby_set_state(saur, SAUR_BEAST_FOLLOWS_START_PATH, -1);
            } else {
                anim_play_on_self_and_owner(saur, 5, 4, 0, 0);
                moby_set_state(saur, SAUR_BEAST_FOLLOWS_START_PATH_WITH_BEAM, -1);
            }
        } else if (saur->next_seq == 0xE) {
            moby_set_controller_speed_limits(saur, PER_SEC(8), PER_SEC(4), DEG_PER_SEC_SQ(2000), DEG(40));
            path_follow_nodes(saur, g_paths_l11[pvars->start_path]);
        }
        break;
    }
    saur_beast_step_timer_clear_flags(saur);
    if (saur->position[2] < 74.0f) {
        SetDeathBits_us2(saur, 0, 3);
        g_active_rider_count[0] = g_active_rider_count[0] - 1;
        DeleteMoby(saur);
    }
}

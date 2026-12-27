#include "common.h"
#include "structs/collision.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "pvars/mutant_firefly.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/particles.h"
#include "game/collision.h"
#include "game/moby.h"
#include "game/render.h"


/* mutant_firefly_update_pal, the PAL copy of mutant_firefly_update: the same C, where the timers drawn from math_random_int_range
   take the 50 Hz scale (all but state 1's, whose range is level data), fixed timers and limits shrink by the same
   5/6, and per-frame rates rise to match. */


extern s32 g_firefly_random_min __attribute__((sda));
extern s32 g_firefly_random_max __attribute__((sda));
extern s32 g_current_game_mode_l01 __attribute__((sda));
extern CollisionHit g_collision_hit_l01;

extern s32 fast_dec_word_timer(void *);
extern void SetDeathBits_pal(u8 *, s32, s32);
extern void anim_start_blended_pal(u8 *, s32, s32, s32);
extern int coll_sweep_from_object(u8 *, void *, s32, s32, s32, s32, f32, f32, f32);
extern float math_step_value_toward_target(void *, f32, f32, f32, void *, f32);
extern void part_spawn_radial_dust_puffs_pal(u8 *, void *, s32, f32, f32, f32, f32, f32, f32);
extern void part_spawn_water_splash_particles(u8 *);
extern void mutant_firefly_init_pal(u8 *);
extern void moby_trigger_linked_groups(u8 *);
extern void moby_release_attack_slot(u8 *);
extern void moby_choose_wander_destination(u8 *);
extern void moby_pick_random_home_target(u8 *);
extern s32 moby_steer_toward_target_l01_pal(u8 *, f32, f32, f32, f32, f32, f32, f32, f32);
extern void firefly_update_timers_and_color_pal(u8 *);
extern void firefly_update_collision_and_light_pal(u8 *);

/* Updates the Mutant Firefly. It wanders, chases and attacks the player, and is removed when it dies or leaves the level (PAL: 50 Hz timings). */
void mutant_firefly_update_pal(Moby *moby)
{
    f32 vec[4] __attribute__((aligned(16)));
    MutantFireflyVars *vars;
    u8 *pos;
    u8 *position;
    u8 *target;
    f32 target_height;
    f32 speed;
    s32 got_hit;
    s32 flags;
    s32 in_range;

    vars = moby->pvars;
    if (g_hero.state.current == HERO_STATE_STAND_STILL) {
        if (vars->glow_slot != -1) {
            vars->glow_level = 0;
            gfx_free_point_light(vars->glow_slot);
            vars->glow_slot = -1;
        }
        if (vars->spark_effect != 0) {
            part_kill(vars->spark_effect);
            vars->spark_effect = 0;
        }
        moby->in_view = 0;
        moby->flags |= MOBY_HIDDEN;
        return;
    }
    if ((moby->flags & MOBY_HIDDEN) && vars->glow_slot == -1) {
        moby->flags &= ~MOBY_HIDDEN;
        moby->in_view = 1;
    }
    if (moby->state != FIREFLY_STARTS) {
        firefly_update_collision_and_light_pal(moby);
    }
    switch (moby->state) {
    case FIREFLY_STARTS:
        mutant_firefly_init_pal(moby);
        break;
    case FIREFLY_WAITS:
        vars->range = 0;
        vars->aim_target = vars->near_record;
        got_hit = 0;
        if (vars->aim.found == 1) {
            got_hit = 1;
        }
        if (moby->command != 0) {
            got_hit = 1;
        }
        if (moby->command & 2) {
            got_hit = 1;
        }
        if (got_hit) {
            moby->update_dist = vars->update_distance;
            qzero(&vars->movement);
            vars->wing_delay = math_random_int_range(g_firefly_random_min, g_firefly_random_max);
            moby_set_state(moby, FIREFLY_WAITS_TO_RISE, -1);
        }
        break;
    case FIREFLY_WAITS_TO_RISE:
        if (fast_dec_word_timer(&vars->wing_delay) != 0) {
            if (moby->next_seq != 0) {
                anim_start_blended_pal(moby, 0, 0, 0xA);
            }
            moby_set_state(moby, FIREFLY_CHANGES_HEIGHT, 0);
        }
        break;
    case FIREFLY_CHANGES_HEIGHT:
        target_height = moby->position[2];
        switch (moby->behavior) {
        case 0:
            target_height = vars->target_z;
            break;
        case 1:
            target_height = vars->lowest_z - 1.7f;
            break;
        }
        math_step_value_toward_target(&moby->position[2], target_height, PAL_ACCEL(PER_SEC_SQ(25)), 0.006f, &vars->height_speed, 0.6f);
        if (moby_get_anim_value(moby) < 12.0f) {
            qcopy(vec, moby->position);
            vec[2] = vars->lowest_z;
            part_spawn_radial_dust_puffs_pal(moby, vec, 3, 1.0f, 1.5f, 0.5f, 0.0f, 0.1f, 0.8f);
        }
        if (math_fabs(moby->position[2] - target_height) < 0.2f) {
            switch (moby->behavior) {
            case 0:
                moby->flags |= MOBY_IS_TARGET;
                if (moby->next_seq != 3) {
                    anim_start_blended_pal(moby, 3, 0, 3);
                }
                vars->wing_delay = PAL_FRAMES(math_random_int_range(0xB4, 0x168));
                moby_set_state(moby, FIREFLY_TAKES_OFF, -1);
                break;
            case 1:
                moby->flags &= ~MOBY_IS_TARGET;
                if (moby->next_seq != 1) {
                    anim_start_blended_pal(moby, 1, 0, 3);
                }
                vars->wing_delay = 0;
                vars->range = 0;
                vars->aim_target = vars->near_record;
                moby_set_state(moby, FIREFLY_WAITS, -1);
                break;
            }
        }
        break;
    case FIREFLY_LEAPS:
        pos = moby->position;
        FastVecAdd(pos, pos, &vars->movement);
        vars->height_speed -= 0.00392f;
        moby->position[2] += 0.3f;
        if (coll_test_point(pos, 0, moby, 0.3f) != 0 &&
            ((u8 *)g_collision_hit_l01.moby == 0 || g_collision_hit_l01.moby->oclass != 0x945)) {
            if (moby->next_seq != 3) {
                anim_start_blended_pal(moby, 3, 0, 3);
            }
            vars->wing_delay = PAL_FRAMES(math_random_int_range(0xB4, 0x168));
            moby_set_state(moby, FIREFLY_TAKES_OFF, -1);
        }
        if (vars->height_speed < 0.0f || vars->stuck_frames >= 0xC9) {
            if (moby->next_seq != 3) {
                anim_start_blended_pal(moby, 3, 0, 3);
            }
            vars->wing_delay = PAL_FRAMES(math_random_int_range(0xB4, 0x168));
            moby_set_state(moby, FIREFLY_TAKES_OFF, -1);
        }
        moby->position[2] -= 0.3f;
        vars->height_speed -= 0.00392f;
        if (moby->position[2] < vars->lowest_z) {
            moby->position[2] = vars->lowest_z;
        }
        break;
    case FIREFLY_TAKES_OFF:
        if (fast_dec_word_timer(&vars->timer_258) != 0) {
            vars->sway_speed_x = math_random_float_range(10.0f, 180.0f) * PAL_SPEED(DEG_PER_SEC(1));
            vars->timer_258 = PAL_FRAMES(math_random_int_range(0x1E, 0xB4));
        }
        if (fast_dec_word_timer(&vars->timer_25C) != 0) {
            vars->sway_speed_y = math_random_float_range(60.0f, 170.0f) * PAL_SPEED(DEG_PER_SEC(1));
            vars->timer_25C = PAL_FRAMES(math_random_int_range(0x3C, 0xC8));
        }
        if (fast_dec_word_timer(&vars->bob_delay) != 0) {
            vars->sway_size = math_random_float_range(30.0f, 160.0f) * PAL_SPEED(DEG_PER_SEC(1));
            vars->bob_delay = PAL_FRAMES(math_random_int_range(0x2D, 0x5A));
        }
        vars->sway_phase_x = FastAddRotations(vars->sway_phase_x, vars->sway_speed_x);
        vars->sway_phase_y = FastAddRotations(vars->sway_phase_y, vars->sway_speed_y * FastSin(vars->sway_phase_x));
        vars->bob_phase = FastAddRotations(vars->bob_phase,
            vars->sway_size * FastAddRotations(FastCos(vars->sway_phase_x), FastSin(vars->sway_phase_y)));
        vars->goal[0] = FastCos(FastAddRotations(moby->rot[2], FastSin(vars->sway_phase_y) * 0.1954769f));
        vars->goal[1] = FastSin(FastAddRotations(moby->rot[2], FastSin(vars->sway_phase_y) * 0.1954769f));
        vars->goal[2] = 0.0f;
        FastVecAdd(vars->goal, vars->goal, moby->position);
        moby_choose_wander_destination(moby);
        moby_steer_toward_target_l01_pal(moby, 360.0f, 180.0f, 560.0f, 20.0f, 0.0f, 16.0f,
                      vars->bob_height + FastSin(vars->bob_phase) * 2.0f, -2.0f);
        if (vars->wing_delay == 0) {
            if (moby->next_seq != 1) {
                anim_start_blended_pal(moby, 1, 0, 3);
            }
            vars->range = 0.0f;
            moby_set_state(moby, FIREFLY_WANDERS, 0);
        }
        break;
    case FIREFLY_WANDERS:
        switch (moby->behavior) {
        case 0:
            if (vars->wing_delay == 0) {
                vars->wing_delay = PAL_FRAMES(math_random_int_range(0x1E, 0x5A));
                if (vars->wing_delay >= 7 && moby->next_seq != 3) {
                    anim_start_blended_pal(moby, 3, 0, 3);
                }
                vars->range = 0;
                moby_set_state(moby, FIREFLY_WANDERS, 1);
            }
            break;
        case 1:
            moby_steer_toward_target_l01_pal(moby, 120.0f, 360.0f, 120.0f, 30.0f, 0.0f, 8.0f, vars->bob_height + 1.7f, 1.0f);
            if (vars->wing_delay == 0) {
                moby_pick_random_home_target(moby);
                vars->wing_delay = PAL_FRAMES(math_random_int_range(0, 0));
                if (vars->wing_delay >= 7 && moby->next_seq != 1) {
                    anim_start_blended_pal(moby, 1, 0, 3);
                }
                vars->range = 0;
                moby_set_state(moby, FIREFLY_WANDERS, 0);
            }
            break;
        case 2:
            qcopy(vars->goal, vars->ground_point);
            if (moby_steer_toward_target_l01_pal(moby, 120.0f, 360.0f, 120.0f, 30.0f, 0.0f, 8.0f, vars->bob_height + 1.7f, 1.0f) & 8) {
                if (moby->next_seq != 2) {
                    anim_start_blended_pal(moby, 2, 0, 0xA);
                }
                moby_set_state(moby, FIREFLY_CHANGES_HEIGHT, 1);
            }
            break;
        }
        vars->range = 0;
        if (vars->aim.found == 1 || vars->alert_time != 0) {
            if (math_random_int_below(9) == 0) {
                vars->alert_time = PAL_FRAMES(math_random_int_range(0x12C, 0x168));
                vars->range = vars->aim_range;
                vars->aim_target = vars->far_record;
                moby_set_state(moby, FIREFLY_HUNTS, 0);
            }
        } else if (moby->state == FIREFLY_WANDERS && vars->attack_kind == 0) {
            vars->range = 0;
            moby_set_state(moby, FIREFLY_WANDERS, 2);
        }
        break;
    case FIREFLY_HUNTS:
        switch (moby->behavior) {
        case 0:
            if (vars->wing_delay == 0) {
                vars->wing_delay = PAL_FRAMES(math_random_int_range(0x1E, 0x5A));
                if (vars->wing_delay >= 7 && moby->next_seq != 3) {
                    anim_start_blended_pal(moby, 3, 0, 3);
                }
                vars->range = vars->aim_range;
                vars->aim_target = vars->far_record;
                moby_set_state(moby, FIREFLY_HUNTS, 1);
            }
            break;
        case 1:
            if (moby_steer_toward_target_l01_pal(moby, 250.0f, 180.0f, 250.0f, 32.0f, 0.1f, 13.0f, vars->bob_height + 1.7f, 1.0f) & 8) {
                vars->wing_delay = 0;
            }
            if (vars->wing_delay == 0) {
                moby_pick_random_home_target(moby);
                vars->wing_delay = PAL_FRAMES(math_random_int_range(0, 0));
                if (vars->wing_delay >= 7 && moby->next_seq != 1) {
                    anim_start_blended_pal(moby, 1, 0, 3);
                }
                vars->range = vars->aim_range;
                vars->aim_target = vars->far_record;
                moby_set_state(moby, FIREFLY_HUNTS, 0);
            }
            break;
        }
        vars->range = vars->aim_range;
        vars->aim_target = vars->far_record;
        if (vars->aim.found == 0 || g_hero.state.current == HERO_STATE_RIDE ||
            g_hero.state.control_mode == HERO_MODE_SWIM || g_hero.state.control_mode == HERO_MODE_WATER_SURFACE ||
            g_current_game_mode_l01 == 2 || g_hero.state.current == HERO_STATE_STAND_STILL) {
            vars->aim.found = 0;
            if (vars->alert_time == 0) {
                vars->range = 0;
                moby_set_state(moby, FIREFLY_WANDERS, 0);
            }
        } else if (*(s32 *)vars->group_count < 3 && vars->call_delay == 0) {
            position = moby->position;
            target = ((u8 *)vars->aim.position);
            if (vec_distance_xy(position, target) < 12.0f &&
                coll_test_point_against_shapes(position, vars->shape_index, vars->shape_b, vars->shape_c, -1) != 0) {
                vars->unk_254 = 1;
                qcopy(vars->goal, target);
                vars->range = 0;
                vars->aim_target = vars->far_record;
                moby_set_state(moby, FIREFLY_ATTACKS, 0);
                *(s32 *)vars->group_count += 1;
            }
        }
        break;
    case FIREFLY_ATTACKS:
        qcopy(vars->goal, vars->aim.position);
        switch (moby->behavior) {
        case 0:
            moby_steer_toward_target_l01_pal(moby, 260.0f, 180.0f, 270.0f, 32.0f, 0.2f, 3.5f, 0.4f, 0.5f);
            if (vec_distance_xy(moby->position, vars->aim.position) < 1.0f &&
                math_fabs(moby->position[2] - vars->aim.moby->position[2]) < 1.3f) {
                if (moby->next_seq != 4) {
                    anim_start_blended_pal(moby, 4, 0, 0xA);
                }
                vars->range = 0;
                vars->aim_target = vars->far_record;
                moby_set_state(moby, FIREFLY_ATTACKS, 1);
            }
            break;
        case 1:
            moby_steer_toward_target_l01_pal(moby, 260.0f, 180.0f, 270.0f, 32.0f, 0.2f, 3.5f, 0.4f, 0.5f);
            vars->range = 0;
            vars->aim_target = vars->far_record;
            moby_set_state(moby, FIREFLY_ATTACKS, 2);
            break;
        case 2:
            speed = 0.4f;
            moby_steer_toward_target_l01_pal(moby, 260.0f, 180.0f, 270.0f, 32.0f, 0.2f, 3.5f, speed, 0.5f);
            if (moby->seq == 4) {
                if (moby_get_anim_value(moby) > 19.5f && moby_get_anim_value(moby) < 29.0f) {
                    moby_transform_joint_to_world(moby, 1, vec);
                    coll_sweep_from_object(moby, vec, 0x4000001, 0, 1, 0, speed, vars->info.damage, 1.0f);
                }
                if (moby->anim_flags & MOBY_ANIM_ENDED) {
                    vars->wing_delay = 0x64;
                    vars->call_delay = PAL_FRAMES(math_random_int_range(0xB4, 0x104));
                    if (moby->next_seq != 1) {
                        anim_start_blended_pal(moby, 1, 0, 3);
                    }
                    vars->range = 0;
                    vars->aim_target = vars->far_record;
                    moby_set_state(moby, FIREFLY_ATTACKS, 3);
                }
            }
            break;
        case 3:
            if (fast_dec_word_timer(&vars->wing_delay) != 0) {
                if (vec_distance_xy(moby->position, vars->aim.position) < 1.0f &&
                    math_fabs(moby->position[2] - vars->aim.moby->position[2]) < 1.3f) {
                    if (moby->next_seq != 4) {
                        anim_start_blended_pal(moby, 4, 0, 3);
                    }
                    vars->range = 0;
                    vars->aim_target = vars->far_record;
                    moby_set_state(moby, FIREFLY_ATTACKS, 1);
                } else {
                    qcopy(vars->goal, vars->aim.position);
                    vars->range = 0;
                    vars->aim_target = vars->far_record;
                    moby_set_state(moby, FIREFLY_ATTACKS, 0);
                }
            }
            break;
        }
        vars->range = 0;
        vars->aim_target = vars->far_record;
        in_range = coll_test_point_against_shapes(moby->position, vars->shape_index, vars->shape_b, vars->shape_c, -1) != 0;
        if (vars->aim.found == 0 || g_hero.state.current == HERO_STATE_RIDE ||
            g_hero.state.control_mode == HERO_MODE_SWIM || g_hero.state.control_mode == HERO_MODE_WATER_SURFACE ||
            !in_range || g_current_game_mode_l01 == 2 || g_hero.state.current == HERO_STATE_STAND_STILL) {
            if (vars->alert_time != 0) {
                moby_release_attack_slot(moby);
                vars->wing_delay = 0;
                if (moby->next_seq != 3) {
                    anim_start_blended_pal(moby, 3, 0, 3);
                }
                vars->range = 0;
                moby_set_state(moby, FIREFLY_WANDERS, 1);
            } else {
                moby_release_attack_slot(moby);
                FastVecSub(vars->goal, moby->position, vars->goal);
                FastVecAdd(vars->goal, vars->goal, moby->position);
                vec_scale_to_length(vars->goal, vars->goal, 5.0f);
                moby_choose_wander_destination(moby);
                vars->turn_speed *= 3.0f;
                if (in_range) {
                    moby_steer_toward_target_l01_pal(moby, 260.0f, 180.0f, 270.0f, 32.0f, 0.2f, 3.5f, 0.3f, 0.5f);
                } else {
                    moby_steer_toward_target_l01_pal(moby, 780.0f, 180.0f, 810.0f, 32.0f, 0.2f, 3.5f, 0.3f, 0.5f);
                }
                vars->wing_delay = 0;
                if (moby->next_seq != 3) {
                    anim_start_blended_pal(moby, 3, 0, 3);
                }
                vars->call_delay = PAL_FRAMES(math_random_int_range(0xB4, 0x104));
                vars->range = vars->aim_range;
                vars->aim_target = vars->far_record;
                moby_set_state(moby, FIREFLY_HUNTS, 1);
            }
        }
        break;
    case FIREFLY_IS_HIT:
        vars->frames_awake += 1;
        flags = moby_update_hit_reaction(moby, &vars->reaction.fade.timer);
        if (flags & 1) {
            moby_set_state(moby, FIREFLY_DIES, -1);
        } else if ((flags & 2) || vars->frames_awake >= 0x12D) {
            vars->reaction.phase = 2;
            if (moby->next_seq != 1) {
                anim_start_blended_pal(moby, 1, 0, 3);
            }
            vars->frames_awake = 0;
            qzero(&vars->movement);
            vars->range = vars->aim_range;
            vars->aim_target = vars->far_record;
            moby_set_state(moby, FIREFLY_HUNTS, 0);
        }
        break;
    case FIREFLY_DIES:
        moby_trigger_linked_groups(moby);
        if (vars->glow_slot != -1) {
            vars->glow_level = 0;
            gfx_free_point_light(vars->glow_slot);
            vars->glow_slot = -1;
        }
        vars->unk_188 = 0;
        part_spawn_water_splash_particles(moby);
        moby_release_attack_slot(moby);
        vars->reaction.fade.normal[0] = 0x40;
        vars->reaction.fade.normal[1] = 0x40;
        vars->reaction.fade.normal[2] = 0x40;
        part_queue_moby_for_glow(moby, 0, 0);
        SetDeathBits_pal(moby, 0, 3);
        DeleteMoby(moby);
        return;
    }
    firefly_update_timers_and_color_pal(moby);
    if (moby->position[0] < 30.0f || moby->position[0] > 993.0f ||
        moby->position[1] < 30.0f || moby->position[1] > 993.0f ||
        moby->position[2] < 30.0f || moby->position[2] > 993.0f) {
        DeleteMoby(moby);
    }
}

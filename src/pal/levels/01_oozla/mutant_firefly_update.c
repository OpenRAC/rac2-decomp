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
extern s32 moby_l01_steer_toward_target_pal(u8 *, f32, f32, f32, f32, f32, f32, f32, f32);
extern void firefly_update_timers_and_color_pal(u8 *);
extern void firefly_update_collision_and_light_pal(u8 *);

/* Updates the Mutant Firefly. It wanders, chases and attacks the player, and is removed when it dies or leaves the level (PAL: 50 Hz timings). */
void mutant_firefly_update_pal(Moby *moby)
{
    f32 vec[4] __attribute__((aligned(16)));
    MutantFireflyVars *data;
    u8 *moby_pos;
    u8 *position;
    u8 *target;
    f32 target_height;
    f32 speed;
    s32 hit;
    s32 flags;
    s32 is_near;

    data = moby->pvars;
    if (g_hero.state.current == HERO_STATE_STAND_STILL) {
        if (data->glow_slot != -1) {
            data->glow_level = 0;
            gfx_free_point_light(data->glow_slot);
            data->glow_slot = -1;
        }
        if ((s32)data->spark_effect != 0) {
            part_kill((s32)data->spark_effect);
            data->spark_effect = 0;
        }
        moby->in_view = 0;
        moby->flags |= MOBY_HIDDEN;
        return;
    }
    if ((moby->flags & MOBY_HIDDEN) && data->glow_slot == -1) {
        moby->flags &= ~MOBY_HIDDEN;
        moby->in_view = 1;
    }
    if (moby->state != 0) {
        firefly_update_collision_and_light_pal(moby);
    }
    switch (moby->state) {
    case 0:
        mutant_firefly_init_pal(moby);
        break;
    case 1:
        data->range = 0;
        data->aim_target = data->near_record;
        hit = 0;
        if (data->aim.found == 1) {
            hit = 1;
        }
        if (moby->command != 0) {
            hit = 1;
        }
        if (moby->command & 2) {
            hit = 1;
        }
        if (hit) {
            moby->update_dist = data->update_distance;
            qzero(&data->movement);
            data->wing_delay = math_random_int_range(g_firefly_random_min, g_firefly_random_max);
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        if (fast_dec_word_timer(&data->wing_delay) != 0) {
            if (moby->next_seq != 0) {
                anim_start_blended_pal(moby, 0, 0, 0xA);
            }
            moby_set_state(moby, 2, 0);
        }
        break;
    case 2:
        target_height = moby->position[2];
        switch (moby->behavior) {
        case 0:
            target_height = data->target_z;
            break;
        case 1:
            target_height = data->lowest_z - 1.7f;
            break;
        }
        math_step_value_toward_target(&moby->position[2], target_height, PAL_ACCEL(PER_SEC_SQ(25)), 0.006f, &data->height_speed, 0.6f);
        if (moby_get_anim_value(moby) < 12.0f) {
            qcopy(vec, moby->position);
            vec[2] = data->lowest_z;
            part_spawn_radial_dust_puffs_pal(moby, vec, 3, 1.0f, 1.5f, 0.5f, 0.0f, 0.1f, 0.8f);
        }
        if (math_fabs(moby->position[2] - target_height) < 0.2f) {
            switch (moby->behavior) {
            case 0:
                moby->flags |= MOBY_IS_TARGET;
                if (moby->next_seq != 3) {
                    anim_start_blended_pal(moby, 3, 0, 3);
                }
                data->wing_delay = PAL_FRAMES(math_random_int_range(0xB4, 0x168));
                moby_set_state(moby, 5, -1);
                break;
            case 1:
                moby->flags &= ~MOBY_IS_TARGET;
                if (moby->next_seq != 1) {
                    anim_start_blended_pal(moby, 1, 0, 3);
                }
                data->wing_delay = 0;
                data->range = 0;
                data->aim_target = data->near_record;
                moby_set_state(moby, 1, -1);
                break;
            }
        }
        break;
    case 4:
        moby_pos = moby->position;
        FastVecAdd(moby_pos, moby_pos, &data->movement);
        data->height_speed -= 0.00392f;
        moby->position[2] += 0.3f;
        if (coll_test_point(moby_pos, 0, moby, 0.3f) != 0 &&
            ((u8 *)g_collision_hit_l01.moby == 0 || *(s16 *)((u8 *)g_collision_hit_l01.moby + 0xAA) != 0x945)) {
            if (moby->next_seq != 3) {
                anim_start_blended_pal(moby, 3, 0, 3);
            }
            data->wing_delay = PAL_FRAMES(math_random_int_range(0xB4, 0x168));
            moby_set_state(moby, 5, -1);
        }
        if (data->height_speed < 0.0f || data->stuck_frames >= 0xC9) {
            if (moby->next_seq != 3) {
                anim_start_blended_pal(moby, 3, 0, 3);
            }
            data->wing_delay = PAL_FRAMES(math_random_int_range(0xB4, 0x168));
            moby_set_state(moby, 5, -1);
        }
        moby->position[2] -= 0.3f;
        data->height_speed -= 0.00392f;
        if (moby->position[2] < data->lowest_z) {
            moby->position[2] = data->lowest_z;
        }
        break;
    case 5:
        if (fast_dec_word_timer(&data->timer_258) != 0) {
            data->sway_speed_x = math_random_float_range(10.0f, 180.0f) * PAL_SPEED(DEG_PER_SEC(1));
            data->timer_258 = PAL_FRAMES(math_random_int_range(0x1E, 0xB4));
        }
        if (fast_dec_word_timer(&data->timer_25C) != 0) {
            data->sway_speed_y = math_random_float_range(60.0f, 170.0f) * PAL_SPEED(DEG_PER_SEC(1));
            data->timer_25C = PAL_FRAMES(math_random_int_range(0x3C, 0xC8));
        }
        if (fast_dec_word_timer(&data->bob_delay) != 0) {
            data->sway_size = math_random_float_range(30.0f, 160.0f) * PAL_SPEED(DEG_PER_SEC(1));
            data->bob_delay = PAL_FRAMES(math_random_int_range(0x2D, 0x5A));
        }
        data->sway_phase_x = FastAddRotations(data->sway_phase_x, data->sway_speed_x);
        data->sway_phase_y = FastAddRotations(data->sway_phase_y, data->sway_speed_y * FastSin(data->sway_phase_x));
        data->bob_phase = FastAddRotations(data->bob_phase,
            data->sway_size * FastAddRotations(FastCos(data->sway_phase_x), FastSin(data->sway_phase_y)));
        data->goal[0] = FastCos(FastAddRotations(moby->rot[2], FastSin(data->sway_phase_y) * 0.1954769f));
        data->goal[1] = FastSin(FastAddRotations(moby->rot[2], FastSin(data->sway_phase_y) * 0.1954769f));
        data->goal[2] = 0.0f;
        FastVecAdd(data->goal, data->goal, moby->position);
        moby_choose_wander_destination(moby);
        moby_l01_steer_toward_target_pal(moby, 360.0f, 180.0f, 560.0f, 20.0f, 0.0f, 16.0f,
                      data->bob_height + FastSin(data->bob_phase) * 2.0f, -2.0f);
        if (data->wing_delay == 0) {
            if (moby->next_seq != 1) {
                anim_start_blended_pal(moby, 1, 0, 3);
            }
            data->range = 0.0f;
            moby_set_state(moby, 6, 0);
        }
        break;
    case 6:
        switch (moby->behavior) {
        case 0:
            if (data->wing_delay == 0) {
                data->wing_delay = PAL_FRAMES(math_random_int_range(0x1E, 0x5A));
                if (data->wing_delay >= 7 && moby->next_seq != 3) {
                    anim_start_blended_pal(moby, 3, 0, 3);
                }
                data->range = 0;
                moby_set_state(moby, 6, 1);
            }
            break;
        case 1:
            moby_l01_steer_toward_target_pal(moby, 120.0f, 360.0f, 120.0f, 30.0f, 0.0f, 8.0f, data->bob_height + 1.7f, 1.0f);
            if (data->wing_delay == 0) {
                moby_pick_random_home_target(moby);
                data->wing_delay = PAL_FRAMES(math_random_int_range(0, 0));
                if (data->wing_delay >= 7 && moby->next_seq != 1) {
                    anim_start_blended_pal(moby, 1, 0, 3);
                }
                data->range = 0;
                moby_set_state(moby, 6, 0);
            }
            break;
        case 2:
            qcopy(data->goal, data->ground_point);
            if (moby_l01_steer_toward_target_pal(moby, 120.0f, 360.0f, 120.0f, 30.0f, 0.0f, 8.0f, data->bob_height + 1.7f, 1.0f) & 8) {
                if (moby->next_seq != 2) {
                    anim_start_blended_pal(moby, 2, 0, 0xA);
                }
                moby_set_state(moby, 2, 1);
            }
            break;
        }
        data->range = 0;
        if (data->aim.found == 1 || data->unk_238 != 0) {
            if (math_random_int_below(9) == 0) {
                data->unk_238 = PAL_FRAMES(math_random_int_range(0x12C, 0x168));
                data->range = data->aim_range;
                data->aim_target = data->far_record;
                moby_set_state(moby, 7, 0);
            }
        } else if (moby->state == 6 && data->attack_kind == 0) {
            data->range = 0;
            moby_set_state(moby, 6, 2);
        }
        break;
    case 7:
        switch (moby->behavior) {
        case 0:
            if (data->wing_delay == 0) {
                data->wing_delay = PAL_FRAMES(math_random_int_range(0x1E, 0x5A));
                if (data->wing_delay >= 7 && moby->next_seq != 3) {
                    anim_start_blended_pal(moby, 3, 0, 3);
                }
                data->range = data->aim_range;
                data->aim_target = data->far_record;
                moby_set_state(moby, 7, 1);
            }
            break;
        case 1:
            if (moby_l01_steer_toward_target_pal(moby, 250.0f, 180.0f, 250.0f, 32.0f, 0.1f, 13.0f, data->bob_height + 1.7f, 1.0f) & 8) {
                data->wing_delay = 0;
            }
            if (data->wing_delay == 0) {
                moby_pick_random_home_target(moby);
                data->wing_delay = PAL_FRAMES(math_random_int_range(0, 0));
                if (data->wing_delay >= 7 && moby->next_seq != 1) {
                    anim_start_blended_pal(moby, 1, 0, 3);
                }
                data->range = data->aim_range;
                data->aim_target = data->far_record;
                moby_set_state(moby, 7, 0);
            }
            break;
        }
        data->range = data->aim_range;
        data->aim_target = data->far_record;
        if (data->aim.found == 0 || g_hero.state.current == HERO_STATE_RIDE ||
            g_hero.state.control_mode == HERO_MODE_SWIM || g_hero.state.control_mode == HERO_MODE_WATER_SURFACE ||
            g_current_game_mode_l01 == 2 || g_hero.state.current == HERO_STATE_STAND_STILL) {
            data->aim.found = 0;
            if (data->unk_238 == 0) {
                data->range = 0;
                moby_set_state(moby, 6, 0);
            }
        } else if (*(s32 *)data->group_count < 3 && data->call_delay == 0) {
            position = moby->position;
            target = ((u8 *)data->aim.position);
            if (vec_distance_xy(position, target) < 12.0f &&
                coll_test_point_against_shapes(position, data->shape_index, data->shape_b, data->shape_c, -1) != 0) {
                data->unk_254 = 1;
                qcopy(data->goal, target);
                data->range = 0;
                data->aim_target = data->far_record;
                moby_set_state(moby, 8, 0);
                *(s32 *)data->group_count += 1;
            }
        }
        break;
    case 8:
        qcopy(data->goal, data->aim.position);
        switch (moby->behavior) {
        case 0:
            moby_l01_steer_toward_target_pal(moby, 260.0f, 180.0f, 270.0f, 32.0f, 0.2f, 3.5f, 0.4f, 0.5f);
            if (vec_distance_xy(moby->position, data->aim.position) < 1.0f &&
                math_fabs(moby->position[2] - data->aim.moby->position[2]) < 1.3f) {
                if (moby->next_seq != 4) {
                    anim_start_blended_pal(moby, 4, 0, 0xA);
                }
                data->range = 0;
                data->aim_target = data->far_record;
                moby_set_state(moby, 8, 1);
            }
            break;
        case 1:
            moby_l01_steer_toward_target_pal(moby, 260.0f, 180.0f, 270.0f, 32.0f, 0.2f, 3.5f, 0.4f, 0.5f);
            data->range = 0;
            data->aim_target = data->far_record;
            moby_set_state(moby, 8, 2);
            break;
        case 2:
            speed = 0.4f;
            moby_l01_steer_toward_target_pal(moby, 260.0f, 180.0f, 270.0f, 32.0f, 0.2f, 3.5f, speed, 0.5f);
            if (moby->seq == 4) {
                if (moby_get_anim_value(moby) > 19.5f && moby_get_anim_value(moby) < 29.0f) {
                    moby_transform_joint_to_world(moby, 1, vec);
                    coll_sweep_from_object(moby, vec, 0x4000001, 0, 1, 0, speed, data->info.damage, 1.0f);
                }
                if (moby->anim_flags & MOBY_ANIM_ENDED) {
                    data->wing_delay = 0x64;
                    data->call_delay = PAL_FRAMES(math_random_int_range(0xB4, 0x104));
                    if (moby->next_seq != 1) {
                        anim_start_blended_pal(moby, 1, 0, 3);
                    }
                    data->range = 0;
                    data->aim_target = data->far_record;
                    moby_set_state(moby, 8, 3);
                }
            }
            break;
        case 3:
            if (fast_dec_word_timer(&data->wing_delay) != 0) {
                if (vec_distance_xy(moby->position, data->aim.position) < 1.0f &&
                    math_fabs(moby->position[2] - data->aim.moby->position[2]) < 1.3f) {
                    if (moby->next_seq != 4) {
                        anim_start_blended_pal(moby, 4, 0, 3);
                    }
                    data->range = 0;
                    data->aim_target = data->far_record;
                    moby_set_state(moby, 8, 1);
                } else {
                    qcopy(data->goal, data->aim.position);
                    data->range = 0;
                    data->aim_target = data->far_record;
                    moby_set_state(moby, 8, 0);
                }
            }
            break;
        }
        data->range = 0;
        data->aim_target = data->far_record;
        is_near = coll_test_point_against_shapes(moby->position, data->shape_index, data->shape_b, data->shape_c, -1) != 0;
        if (data->aim.found == 0 || g_hero.state.current == HERO_STATE_RIDE ||
            g_hero.state.control_mode == HERO_MODE_SWIM || g_hero.state.control_mode == HERO_MODE_WATER_SURFACE ||
            !is_near || g_current_game_mode_l01 == 2 || g_hero.state.current == HERO_STATE_STAND_STILL) {
            if (data->unk_238 != 0) {
                moby_release_attack_slot(moby);
                data->wing_delay = 0;
                if (moby->next_seq != 3) {
                    anim_start_blended_pal(moby, 3, 0, 3);
                }
                data->range = 0;
                moby_set_state(moby, 6, 1);
            } else {
                moby_release_attack_slot(moby);
                FastVecSub(data->goal, moby->position, data->goal);
                FastVecAdd(data->goal, data->goal, moby->position);
                vec_scale_to_length(data->goal, data->goal, 5.0f);
                moby_choose_wander_destination(moby);
                data->turn_speed *= 3.0f;
                if (is_near) {
                    moby_l01_steer_toward_target_pal(moby, 260.0f, 180.0f, 270.0f, 32.0f, 0.2f, 3.5f, 0.3f, 0.5f);
                } else {
                    moby_l01_steer_toward_target_pal(moby, 780.0f, 180.0f, 810.0f, 32.0f, 0.2f, 3.5f, 0.3f, 0.5f);
                }
                data->wing_delay = 0;
                if (moby->next_seq != 3) {
                    anim_start_blended_pal(moby, 3, 0, 3);
                }
                data->call_delay = PAL_FRAMES(math_random_int_range(0xB4, 0x104));
                data->range = data->aim_range;
                data->aim_target = data->far_record;
                moby_set_state(moby, 7, 1);
            }
        }
        break;
    case 9:
        data->frames_awake += 1;
        flags = moby_dispatch_action_by_kind(moby, &data->reaction.fade.timer);
        if (flags & 1) {
            moby_set_state(moby, 0xB, -1);
        } else if ((flags & 2) || data->frames_awake >= 0x12D) {
            data->reaction.phase = 2;
            if (moby->next_seq != 1) {
                anim_start_blended_pal(moby, 1, 0, 3);
            }
            data->frames_awake = 0;
            qzero(&data->movement);
            data->range = data->aim_range;
            data->aim_target = data->far_record;
            moby_set_state(moby, 7, 0);
        }
        break;
    case 11:
        moby_trigger_linked_groups(moby);
        if (data->glow_slot != -1) {
            data->glow_level = 0;
            gfx_free_point_light(data->glow_slot);
            data->glow_slot = -1;
        }
        data->unk_188 = 0;
        part_spawn_water_splash_particles(moby);
        moby_release_attack_slot(moby);
        data->reaction.fade.normal[0] = 0x40;
        data->reaction.fade.normal[1] = 0x40;
        data->reaction.fade.normal[2] = 0x40;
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

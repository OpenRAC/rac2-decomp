#include "common.h"
#include "kill_counts.h"
#include "missions.h"
#include "moby_classes.h"
#include "structs/vector.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "enums/level.h"
#include "structs/checkpoint.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/camera.h"
#include "game/collision.h"

extern CheckpointState g_level_state_l18;
extern CheckpointState g_level_checkpoint_l18;
/* receiver_bot_update_pal, the PAL copy of receiver_bot_update: the same C, with frame counts scaled to
 * 50 Hz, per-frame float rates multiplied by 6/5 or 36/25, and g_receiver_timer_reset read as a word.  The
 * callback passed to level_store_value_pair_pal is a different function in level 20, hence its ref_ name. */
/* EE argument banks are independent; the interleaved call declaration agrees
 * with the matched motion callers and preserves each bank's argument order. */
#include "structs/voice.h"
#include "structs/moby.h"
#include "pvars/receiver_bot.h"
#include "structs/hero.h"
#include "structs/usage_stat.h"
#include "game/hero.h"
#include "game/enemies.h"

typedef struct { int q __attribute__((mode(TI))); } QuadBlock;

extern int g_current_map_index MACRO_ADDR;
extern u8 g_hero_frame_flag[];
extern UsageStat g_subtitle_history[];
extern u8 g_saved_mission_flags[];
extern u8 g_moby_kill_counts[];
extern Vec4 g_zero_vector_l18 MACRO_ADDR;
extern s32 g_target_lock_disabled_l18 MACRO_ADDR;
extern float g_receiver_aim_turn_rate __attribute__((sda));
extern float g_receiver_aim_move_speed __attribute__((sda));
extern s32 g_enemy_timer_min __attribute__((sda));
extern s32 g_enemy_timer_max __attribute__((sda));
extern s32 g_receiver_timer_reset __attribute__((sda));
extern s32 g_receiver_delay_min __attribute__((sda));
extern s32 g_receiver_delay_max __attribute__((sda));
extern s32 g_receiver_delay_limit __attribute__((sda));
extern s32 g_receiver_targeting_frames __attribute__((sda));
extern float g_receiver_targeting_distance __attribute__((sda));
extern float g_receiver_offset_height __attribute__((sda));
extern float g_receiver_sway_angle __attribute__((sda));
extern s32 g_weapon_wheel_slot_seven_l18[] __attribute__((sda));
extern u8 g_mission_flags_l18[] MACRO_ADDR;
extern s32 g_moby_pool_start_l18 MACRO_ADDR;
extern CameraSystem g_camera_l18;
extern u8 g_receiver_flag_buffer[];

extern s32 subtitle_request_voice_line_pal(s32, s32);
extern void level_store_value_pair_pal(s32, void *);
extern void SetDeathBits_pal(void *, s32, s32);
extern void anim_start_blended_pal(void *, s32, s32, s32);
extern float math_approach_target_with_direction_mode(void *out, float, void *in, s32, float, float, float);
extern void gfx_update_color_fade_pal(void *, void *);
extern void SpawnExplosionEffects_pal(void *, void *, void *, float, float, s32, s32, s32, float, float,
                          float, float, s32, float, s32, s32, s32, s32, s32);
extern s32 moby_step_at_own_position_pal(void *);
extern int moby_step_at_own_position_factor_pal(void *, float);
extern s32 hero_adjust_jump_speed_to_target_pal(void *, float, float, float);
extern void hero_attach_to_object_pal(s32, s32, void *);
extern void hero_detach_from_object_pal(s32);
extern float path_find_best_point_by_id(void *, void *, void *, s32, float);
extern void ref_PAL_L18_0042DC68_00(void);
extern void moby_start_or_forward_anim_pal(void *, s32, s32, float);
extern void moby_wake_linked_enemy_pal(void *);
extern void receiver_bot_update_targeting_pal(void *);
extern void enemy_tick_timers_pal(void *);
extern int shooter_update_ranged_attack_pal(void *);
extern void receiver_bot_move_toward_target_pal(void *);

/* Runs every frame for the Receiver Bot style enemy. It watches the player, picks its next move, handles being grabbed and carried, and finally hands over to the shared per-frame tick (PAL: 50 Hz timings). */
void receiver_bot_update_pal(Moby *moby) {
    float camera_pos[4] __attribute__((aligned(16)));
    float dir_vec[4] __attribute__((aligned(16)));
    float angles[4] __attribute__((aligned(16)));
    float offset_vec[4] __attribute__((aligned(16)));
    float temp_vec[4] __attribute__((aligned(16)));
    ReceiverBotVars *vars;
    s32 enemy_kind;

    if (moby_is_in_selected_zone(moby->position) == 0)
        return;
    vars = moby->pvars;
    receiver_bot_update_targeting_pal(moby);
    switch (moby->behavior) {
    case RECEIVER_BOT_LIES:
        if (moby->seq == 0xD)
            moby->anim_speed = 0;
        break;
    case RECEIVER_BOT_SLEEPS:
        if (!(vars->wake_flags & 1) && (vars->aim.found == 1 || vars->alert_timer != 0)
            && (shooter_is_enemy_alive(vars->aim.moby) == 0
                || moby_is_target_in_sight(moby, vars->aim.moby) != 0)) {
            shooter_flag_group(moby, moby->group);
            vars->sight_area_now = vars->alert_sight_area;
            vars->move.area_path = vars->alert_walk_area;
            vars->state_timer = vars->notice_delay;
            if (vars->jump_points != -1
                && (vars->jump_area == -1 || coll_point_inside_region(vars->aim.position, vars->jump_area) == 0)) {
                if (*vars->jump_delay == 0 && *vars->jumper_count < g_receiver_delay_limit) {
                    *vars->jump_delay = ((s32)math_random_int_range(g_receiver_delay_min, g_receiver_delay_max) * 5 + 2) / 6;
                    moby_acquire_shared_resource(moby);
                    moby_set_state(moby, RECEIVER_BOT_TURNS, RECEIVER_BOT_JUMPS);
                }
            } else {
                moby_set_path(moby, vars->entry_path, -1);
                moby_set_state(moby, RECEIVER_BOT_TURNS, RECEIVER_BOT_WAKES);
            }
        }
        break;
    case RECEIVER_BOT_WAKES:
        if (vars->state_timer == 0) {
            moby_start_or_forward_anim_pal(moby, 3, 0, 5.0f);
            if (vars->entry_path != -1) {
                moby_set_state(moby, RECEIVER_BOT_NOTICES, RECEIVER_BOT_COMES);
            } else {
                moby_set_path(moby, vars->fight_path, -1);
                vars->alert_timer = PAL_FRAMES(math_random_int_range(g_enemy_timer_min, g_enemy_timer_max));
                moby_set_state(moby, RECEIVER_BOT_NOTICES, RECEIVER_BOT_FIGHTS);
            }
        }
        break;
    case RECEIVER_BOT_JUMPS:
        if (vars->state_timer == 0) {
            moby->in_view = 1;
            moby->flags &= ~MOBY_HIDDEN;
            path_find_best_point_by_id(camera_pos, moby->position, g_hero.motion.pos, vars->jump_points, 0.0f);
            moby_start_or_forward_anim_pal(moby, 6, 0, 5.0f);
            moby_aim_move_record_at_target(moby, camera_pos, g_receiver_aim_move_speed * PAL_SPEED(PER_SEC(1)), g_receiver_aim_turn_rate * PAL_ACCEL(PER_SEC_SQ(1)));
            moby_set_state(moby, RECEIVER_BOT_IN_JUMP, RECEIVER_BOT_ENDS);
        }
        break;
    case RECEIVER_BOT_COMES:
        if (vars->aim.found == 1 && vars->alert_timer == 0)
            vars->alert_timer = PAL_FRAMES(math_random_int_range(g_enemy_timer_min, g_enemy_timer_max));
        break;
    case RECEIVER_BOT_FIGHTS:
        if ((vars->aim.found != 1 && vars->alert_timer == 0)
            || (vars->target_was_bot != 0 && vars->target_is_bot == 0)
            || (vars->target_is_bot != 0 && ((u8 *)vars->aim.moby)[0xBC] == 0)) {
            vars->alert_timer = 0;
            moby_start_or_forward_anim_pal(moby, (rand() & 1) | 4, 0, 10.0f);
            moby_set_state(moby, RECEIVER_BOT_STANDS, RECEIVER_BOT_SLEEPS);
        } else if (vars->has_jump_slot == 0 && vars->jump_points != -1 && vars->jump_area != -1
                   && coll_point_inside_region(vars->aim.position, vars->jump_area) == 0
                   && *vars->jump_delay == 0 && *vars->jumper_count < g_receiver_delay_limit) {
            *vars->jump_delay = ((s32)math_random_int_range(g_receiver_delay_min, g_receiver_delay_max) * 5 + 2) / 6;
            moby_acquire_shared_resource(moby);
            moby_set_state(moby, 0, RECEIVER_BOT_JUMPS);
        }
        break;
    case RECEIVER_BOT_IS_HIT: {
        s32 hit_flags = moby_dispatch_action_by_kind(moby, &vars->reaction.fade.timer);

        if (hit_flags & 1) {
            SetDeathBits_pal(moby, 0, 3);
            moby_set_state(moby, RECEIVER_BOT_EXPLODES, -1);
        } else if (hit_flags & 2) {
            vars->alert_timer = PAL_FRAMES(math_random_int_range(g_enemy_timer_min, g_enemy_timer_max));
            shooter_flag_group(moby, moby->group);
            if (moby->command == 1) {
                moby_start_or_forward_anim_pal(moby, 13, 0, 10.0f);
                moby_set_state(moby, RECEIVER_BOT_UNDER_CONTROL, RECEIVER_BOT_IS_CONTROLLED);
            } else {
                moby_start_or_forward_anim_pal(moby, (rand() & 1) | 4, 0, 10.0f);
                moby_set_state(moby, RECEIVER_BOT_MOVES, RECEIVER_BOT_FIGHTS);
            }
        }
        break;
    }
    case RECEIVER_BOT_IS_CARRIED: {
        s32 link_index;
        u8 *linked;

        vars->move.radius = 0.7f;
        link_index = vars->carrier_slot;
        if (link_index != -1 && (linked = (u8 *)((link_index << 8) + g_moby_pool_start_l18), ((Moby *)linked)->oclass == MOBY_CLASS_GRELBIN_LIFT)
            && linked[0x20] != 0xFE && linked[0x20] != 0xFD) {
            if (linked[0xBC] == 0) {
                moby->alpha = 0x80;
                moby->scale = moby->pclass->scale;
                moby->in_view = 1;
                moby->flags &= ~MOBY_HIDDEN;
                moby_set_state(moby, 0, RECEIVER_BOT_LEAVES_CARRIER);
            }
        } else {
            moby->in_view = 1;
            moby->flags &= ~MOBY_HIDDEN;
            moby_fuse_linked_objects(moby, moby->position, moby->rot, 0, 0);
            moby_set_state(moby, 0, RECEIVER_BOT_GROWS);
        }
        break;
    }
    case RECEIVER_BOT_LEAVES_CARRIER: {
        u8 *linked;

        *(QuadBlock *)moby->position = *(QuadBlock *)((u8 *)((vars->carrier_slot << 8) + g_moby_pool_start_l18) + 0x10);
        linked = (u8 *)((vars->carrier_slot << 8) + g_moby_pool_start_l18);
        if (linked[0xBC] == 2) {
            if (moby->next_seq != 2)
                anim_start_blended_pal(moby, 2, 0, 10);
            moby_set_state(moby, RECEIVER_BOT_MOVES, RECEIVER_BOT_STEPS_OUT);
        }
        break;
    }
    case RECEIVER_BOT_STEPS_OUT:
        if (((u8 *)((vars->carrier_slot << 8) + g_moby_pool_start_l18))[0xBC] == 3) {
            MobyClass *pclass = moby->pclass;

            moby->update_dist = vars->update_dist;
            moby->collision = pclass->collision;
            moby->flags |= MOBY_IS_TARGET;
            moby->scale = pclass->scale;
            vars->state_timer = 0;
            if (moby->oclass == 0xED4 /* moby class 3796 */)
                vars->move.radius = 1.0f;
            if (moby->oclass == MOBY_CLASS_RECEIVER_BOT)
                vars->move.radius = 1.1f;
            moby_set_state(moby, RECEIVER_BOT_STANDS, RECEIVER_BOT_SLEEPS);
        }
        break;
    case RECEIVER_BOT_GROWS: {
        MobyClass *pclass = moby->pclass;

        moby->alpha = 0x80;
        if (pclass->scale <= moby->scale) {
            moby->update_dist = vars->update_dist;
            moby->collision = pclass->collision;
            moby->flags |= MOBY_IS_TARGET;
            moby->scale = pclass->scale;
            if (moby->oclass == 0xED4 /* moby class 3796 */)
                vars->move.radius = 1.0f;
            if (moby->oclass == MOBY_CLASS_RECEIVER_BOT)
                vars->move.radius = 1.1f;
            if (vars->waits_asleep != 0) {
                if (moby->next_seq != 13)
                    anim_start_blended_pal(moby, 13, 0, 10);
                moby_set_state(moby, 0, RECEIVER_BOT_LIES);
            } else {
                vars->state_timer = 0;
                moby_set_state(moby, RECEIVER_BOT_STANDS, RECEIVER_BOT_SLEEPS);
            }
        }
        break;
    }
    case RECEIVER_BOT_IS_TAKEN: {
        s32 effect_index;
        float saved_rot;
        float blend;

        TryClaimNotice(6, 0, 20);
        if (moby_enters_behavior(moby) != 0)
            snd_play_from_class_bank(6, 0, moby, MOBY_CLASS_RECEIVER_BOT);
        if (vars->sound != -1) {
            VoicePoolRow *effect = VOICE_ROW(vars->sound);
            if ((u8 *)effect->voice.moby == moby && effect->voice.state != VOICE_FREE)
                goto have;
        }
        vars->sound = snd_play_from_class_bank(9, 4, moby, MOBY_CLASS_RECEIVER_BOT);
    have:
        gfx_update_color_fade_pal(moby, &vars->reaction.fade.timer);
        math_approach_target_with_direction_mode(&moby->rot[2],
                      fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                                    g_hero.motion.pos[1] - moby->position[1]),
                      &vars->move.turn_velocity, 0, vars->move.turn_accel, vars->move.turn_braking, vars->move.max_turn_speed);
        g_weapon_wheel_slot_seven_l18[1] = 1;
        qcopy(camera_pos, g_camera_l18.pos);
        g_hero.invulnerable_frames = 5;
        g_hero.move_lock_timer = 8;
        if (FastDecTimer(&vars->take_over_timer) != 0) {
            level_store_value_pair_pal(0, ref_PAL_L18_0042DC68_00);
            vars->time_left = PAL_FRAMES(vars->time_limit);
            saved_rot = moby->rot[2];
            if (g_hero.vehicle_mode == HERO_AS_RECEIVER_BOT) {
                if (g_current_map_index == LEVEL_YEEDIL)
                    g_hero_frame_flag[0] = 1;
                hero_detach_from_object_pal(1);
            }
            moby_reset_color_grey(moby);
            moby->command = 1;
            vars->move.area_path = -1;
            vars->state_timer = 25;
            FastMemSet(g_receiver_flag_buffer, 0, 0x50);
            hero_attach_to_object_pal(HERO_AS_RECEIVER_BOT, HERO_STATE_RECEIVER_BOT_IDLE, moby);
            g_hero.motion.rot[2] = saved_rot;
            moby->rot[2] = saved_rot;
            g_weapon_wheel_slot_seven_l18[1] = 0;
            if (g_current_map_index == LEVEL_GRELBIN) {
                if (g_subtitle_history[107].count == 0)
                    subtitle_request_voice_line_pal(0xA14, 0x6B);
                else
                    g_subtitle_history[107].count = 0xFFFF;
            }
            g_target_lock_disabled_l18 = 0;
            moby_set_state(moby, RECEIVER_BOT_UNDER_CONTROL, RECEIVER_BOT_IS_CONTROLLED);
            effect_index = vars->sound;
            if (effect_index != -1) {
                VoicePoolRow *effect = VOICE_ROW(effect_index);
                if ((u8 *)effect->voice.moby == moby && effect->voice.state != VOICE_FREE)
                    snd_stop_voice(effect_index);
            }
            vars->sound = -1;
        }
        blend = 1.0f - IntToFloat(vars->take_over_timer) / (float)(PAL_FRAMES(g_receiver_targeting_frames));
        if (blend > 1.0f)
            blend = 1.0f;
        else if (blend < 0.0f)
            blend = 0.0f;
        FastVecSub(temp_vec, g_hero.motion.pos, moby->position);
        *(QuadBlock *)offset_vec = *(QuadBlock *)temp_vec;
        offset_vec[2] = 0.0f;
        vec_scale_to_length(offset_vec, offset_vec, g_receiver_targeting_distance);
        add_vectors(temp_vec, offset_vec, moby->position);
        offset_vec[2] += g_receiver_offset_height;
        FastVecSub(temp_vec, camera_pos, offset_vec);
        *(QuadBlock *)dir_vec = *(QuadBlock *)temp_vec;
        vec_scale_to_length(dir_vec, dir_vec, vars->camera_speed * IntToFloat(vars->take_over_timer));
        add_vectors(temp_vec, dir_vec, offset_vec);
        angles[2] = fast_arc_tan(moby->position[0] - dir_vec[0], moby->position[1] - dir_vec[1]);
        angles[1] = -fast_arc_tan(vec_distance_xy(dir_vec, moby->position), moby->position[2] - dir_vec[2]);
        angles[0] = g_receiver_sway_angle * (FastSin(math_wrap_angle_to_pi(blend * (2 * PI))) * DEG(1));
        object_copy_vector_to_selected(dir_vec);
        cam_set_state_rotation(angles);
        if (moby->behavior == RECEIVER_BOT_IS_CONTROLLED)
            cam_set_mode_state(1);
        break;
    }
    case RECEIVER_BOT_IS_CONTROLLED:
        TryClaimNotice(6, 0, 20);
        if ((g_hero.vehicle_mode != HERO_AS_RECEIVER_BOT || g_hero.moby != moby) && vars->state_timer == 0) {
            if (g_hero.vehicle_mode != HERO_AS_RECEIVER_BOT)
                level_store_value_pair_pal(0, 0);
            g_target_lock_disabled_l18 = 0;
            vars->move.area_path = vars->alert_walk_area;
            vars->sight_area_now = vars->sight_area;
            vars->path = -1;
            moby->command = 0;
            moby_set_controller_speed_limits(moby, vars->accel * PAL_ACCEL(PER_SEC_SQ(1)), vars->speed * PAL_SPEED(PER_SEC(1)),
                          vars->turn_accel * PAL_ACCEL(DEG_PER_SEC_SQ(1)), vars->turn_speed * PAL_SPEED(DEG_PER_SEC(1)));
            moby->flags &= ~(MOBY_HIDDEN | MOBY_NO_ANIM);
            enemy_kind = enemy_get_kind_index(moby);
            SpawnExplosionEffects_pal(moby, &g_zero_vector_l18, 0, 2.0f, (float)vars->info.attack_damage[0], 5, 2, 9, 6.0f, 4.0f, 9.0f, 1.1f,
                          enemy_kind, 0.0f, 1, 1, -2, 0, 0x850001);
            moby_set_state(moby, RECEIVER_BOT_GOES, -1);
        }
        break;
    }

    switch (moby->state) {
    case RECEIVER_BOT_TURNS:
        moby_step_at_own_position_factor_pal(moby, fast_arc_tan(vars->aim.position[0] - moby->position[0],
                                        vars->aim.position[1] - moby->position[1]));
        break;
    case RECEIVER_BOT_STANDS:
        moby_step_at_own_position_pal(moby);
        if (vars->state_timer == 0) {
            vars->state_timer = PAL_FRAMES(g_receiver_timer_reset);
            moby_start_or_forward_anim_pal(moby, 2, 0, 10.0f);
            moby_set_state(moby, RECEIVER_BOT_MOVES, -1);
        }
        break;
    case RECEIVER_BOT_NOTICES:
        math_approach_target_with_direction_mode(&moby->rot[2],
                      fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                                    g_hero.motion.pos[1] - moby->position[1]),
                      &vars->move.turn_velocity, 0, vars->move.turn_accel, vars->move.turn_braking, vars->move.max_turn_speed);
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            moby_start_or_forward_anim_pal(moby, 2, 0, 10.0f);
            moby_set_state(moby, RECEIVER_BOT_MOVES, -1);
        }
        break;
    case RECEIVER_BOT_MOVES:
        receiver_bot_move_toward_target_pal(moby);
        break;
    case RECEIVER_BOT_IN_JUMP:
        if (hero_adjust_jump_speed_to_target_pal(moby, 7.0f, 32.0f, 37.0f) != 0) {
            if (point_in_path_xy_by_id(moby->position, vars->walk_area, 0) != 0) {
                vars->state_timer = 0;
                moby_set_state(moby, 0, RECEIVER_BOT_JUMPS);
            } else {
                s32 path_index;

                moby_start_or_forward_anim_pal(moby, 2, 0, 10.0f);
                path_index = vars->entry_path;
                if (path_index != -1) {
                    moby_set_path(moby, path_index, -1);
                    moby_set_state(moby, RECEIVER_BOT_MOVES, RECEIVER_BOT_COMES);
                } else {
                    if (vars->fight_path != -1)
                        moby_set_path(moby, vars->fight_path, -1);
                    else
                        vars->path = -1;
                    moby_set_state(moby, RECEIVER_BOT_MOVES, RECEIVER_BOT_FIGHTS);
                }
            }
        }
        break;
    case RECEIVER_BOT_ATTACKS:
        shooter_update_ranged_attack_pal(moby);
        break;
    case RECEIVER_BOT_EXPLODES:
        enemy_kind = enemy_get_kind_index(moby);
        SpawnExplosionEffects_pal(moby, &g_zero_vector_l18, 0, 0.0f, 0.0f, 10, 3, 16, 4.0f, 2.0f, 9.0f, 1.0f,
                      enemy_kind, 15.0f, 1, 1, -1, 0, 0x810001);
    case RECEIVER_BOT_GOES: {
        u16 slot_bits;
        u8 state_flags;

        moby_release_shared_resource(moby);
        slot_bits = (u16)moby->uid;
        if (slot_bits & 1) {
            u8 *slot_flags = &KILL_COUNT_BYTE(slot_bits);
            if (((*slot_flags >> 4) & 7) != 7)
                *slot_flags += 0x10;
        } else {
            u8 *slot_flags = &KILL_COUNT_BYTE(slot_bits);
            if ((*slot_flags & 7) != 7)
                *slot_flags += 1;
        }
        g_level_state_l18.mobys.gone[moby->uid] = moby->mission + 2;
        if (moby->mission == MISSION_NONE || (!(g_mission_flags_l18[moby->mission] & 0x80) && MISSION_IS_DONE(moby->mission)))
            g_level_checkpoint_l18.mobys.gone[moby->uid] = moby->mission + 2;
        state_flags = vars->spawn_kind;
        if (state_flags != 0 && state_flags != 0xFE
            && (moby->mission == MISSION_NONE || !MISSION_IS_DONE(moby->mission))) {
            moby_wake_linked_enemy_pal(moby);
        } else {
            DeleteMoby(moby);
            return;
        }
        break;
    }
    }
    enemy_tick_timers_pal(moby);
}

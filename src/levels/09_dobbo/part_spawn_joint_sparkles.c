#include "common.h"
#include "enums/text_id.h"
#include "missions.h"
#include "structs/particle.h"
#include "structs/cuboid.h"
#include "globals/request_queue.h"
#include "structs/camera.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/pad.h"
#include "enums/game_mode.h"
#include "structs/checkpoint.h"
#include "pvars/dobbo_paid_offer_npc.h"
#include "pvars/dobbo_path_enemy.h"
#include "pvars/dobbo_switch_controller.h"
#include "pvars/part_periodic_emitter.h"
#include "pvars/sliding_door.h"
#include "pvars/wandering.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/hero.h"
#include "game/particles.h"
#include "game/math.h"
#include "game/text.h"
#include "game/audio.h"
#include "game/save.h"
#include "game/animation.h"
#include "game/render.h"
#include "globals/scene_played_bits.h"

extern MobyStates g_level_state_mobys_l09;

extern void moby_set_group_flags();

extern Moby *g_moby_pool_start_l09 __attribute__((sda));

extern char *D_L09_001FFFB560[];

extern void dobbo_apply_setting_by_index(char *a0, s32 a1, char *a2, s32 a3);

extern void dobbo_apply_setting_linked(char *a0, Moby *a1, s32 a2, s32 a3, s32 a4);

extern void dobbo_set_linked_state(s32 a0, u8 a1);

extern CameraSystem g_camera_l09;

extern void dobbo_set_mode_flags(char *a0, s32 a1, s32 a2, s32 a3);

/* Spawns red and white sparkle particles that float up from two joints of the object. */
void part_spawn_joint_sparkles(Moby *obj) {
    Vec4 origin;
    Vec4 joint_pos;
    Vec4 velocity;
    Vec4 drift;
    int i;
    int j;
    Particle *particle;

    qcopy(origin.f, obj->position);
    origin.f[3] = 6.0f;
    if (fast_bsphere_check(origin.f, IntToFloat(obj->draw_dist)) == -1)
        return;
    for (i = 12; i < 14; i++) {
        drift.q = 0;
        drift.f[2] = -(math_random_float_range(3.5f, 4.5f) * PER_SEC(1));
        velocity.q = (VecQuad)drift.q;
        for (j = 0; j < 2; j++) {
            moby_transform_joint_to_world(obj, i, joint_pos.f);
            joint_pos.f[2] += IntToFloat(j) * 0.015f + 0.5f;
            if (j & 1)
                particle = part_spawn_scaling(joint_pos.f, velocity.f, 0x77FF0000, 0x00FF0060, 0x13, 200, -100, 1);
            else
                particle = part_spawn_scaling(joint_pos.f, velocity.f, 0x77FF0060, 0x00FF0000, 0x15, 300, -100, 1);
            if (particle)
                particle->draw_range = ((obj->draw_dist >> 5) << 4) + FloatToInt(0.0f);
            particle = part_spawn_scaling(joint_pos.f, velocity.f, 0x77FFFFFF, 0x00FF0000, 0xC, 100, -100, 1);
            if (particle)
                particle->draw_range = ((obj->draw_dist >> 5) << 4) + FloatToInt(0.0f);
        }
    }
}

/* Level 09 helpers. */
/* Tells every moby of class 3415 in the object's group to raise its alert flag. */
void dobbo_alert_path_enemies(Moby *obj) {
    s16 *list;
    s32 list_ptr;
    Moby *member;
    Moby *moby_table;
    if (obj->group == 0xFF) {
        return;
    }
    list_ptr = (s32)D_L09_001FFFB560[obj->group];
    if (list_ptr == 0) {
        return;
    }
    list = (s16 *)list_ptr;
    moby_table = g_moby_pool_start_l09;
    do {
        member = (char *)&moby_table->bsphere[((*(u16 *)list & 0x7FFF)) * 64];
        if ((s8)member->state >= 0) {
            if (member->oclass == MOBY_CLASS_DOBBO_PATH_ENEMY) {
                ((DobboPathEnemyVars *)member->pvars)->was_hit = 1;
            }
        }
    } while (*(s16 *)list++ >= 0);
}

/* Alerts the group, and for modes 4 and 5 also makes the first idle group member start its next action. */
void dobbo_alert_group_wake_first(char *obj, s32 mode) {
    Moby *self = obj;
    Moby *moby_table;
    u16 *list;
    Moby *member;
    DobboPathEnemyVars *member_vars;

    if (mode == 0) {
        return;
    }
    dobbo_alert_path_enemies(obj);
    if ((u32)(mode - 4) >= 2) {
        return;
    }
    if (self->group == MOBY_NO_GROUP) {
        return;
    }
    if (moby_count_group_not_in_state(self->group, -1) < 2) {
        return;
    }
    moby_table = g_moby_pool_start_l09;
    list = (u16 *)D_L09_001FFFB560[self->group];
    do {
        member = (char *)&moby_table->bsphere[((*list & 0x7FFF)) * 64];
        if (member->oclass == MOBY_CLASS_DOBBO_PATH_ENEMY) {
            member_vars = member->pvars;
            if (member_vars->is_flying == 0) {
                member_vars->is_flying = 1;
                return;
            }
        }
    } while ((s16)*list++ >= 0);
}

/* Puts the object back at its saved height unless it is in state 9. */
void dobbo_restore_saved_height(Moby *obj) {
    DobboPathEnemyVars *vars = obj->pvars;
    if (obj->state == DOBBO_PATH_ENEMY_IS_HIT) {
        return;
    }
    obj->position[2] = vars->start_z;
}

/* dobbo_update_large_release_record reads small data through $gp, so it is defined in
   dobbo_start_fast_move_anim.c. */

/* part_spawn_bone_sparks: 152 bytes, one register off - the loop's trip test compares
   into $v0 where retail compares into $v1.  Deposited in
   nonmatching/levels/func_L09_00403700.c. */

/* Moves the object toward a point, using one of two movement helpers depending on the mode. */
int dobbo_move_toward_point(Moby *obj, char *dest, s32 mode) {
    WanderingVars *vars = obj->pvars;
    int result;
    if (mode == 0) {
        result = moby_turn_toward_target_l01(obj, dest);
    } else {
        result = moby_turn_toward_target_and_step(obj, dest, vars->turn_speed);
    }
    return result;
}

/* Counts down the object's two timers, bumps its frame counter and updates its two effects. */
void dobbo_tick_timers_effects(Moby *obj) {
    WanderingVars *vars = obj->pvars;
    u16 frames;
    FastDecTimer(&vars->call_delay);
    FastDecTimer(&vars->idle_frames);
    frames = obj->state_time;
    if (frames < 0xFFFF) {
        obj->state_time = frames + 1;
    }
    joint_turn_update(obj, &vars->head_turn, 0, 0.03f, 0.3f);
    joint_turn_set_cheat_scale(obj, &vars->neck_turn, 0, 1, 1.5f);
}

/* Tells every moby of class 3472 in the object's group to raise its alert flag. */
void dobbo_alert_wandering_group(Moby *obj) {
    s16 *list;
    s32 list_ptr;
    Moby *member;
    Moby *moby_table;
    if (obj->group == 0xFF) {
        return;
    }
    list_ptr = (s32)D_L09_001FFFB560[obj->group];
    if (list_ptr == 0) {
        return;
    }
    list = (s16 *)list_ptr;
    moby_table = g_moby_pool_start_l09;
    do {
        member = (char *)&moby_table->bsphere[((*(u16 *)list & 0x7FFF)) * 64];
        if ((s8)member->state >= 0) {
            if (member->oclass == MOBY_CLASS_DOBBO_WANDERING) {
                ((WanderingVars *)member->pvars)->was_hit = 1;
            }
        }
    } while (*(s16 *)list++ >= 0);
}

/* Sets the state byte of the linked object (a switch or door) with the given index. */
void dobbo_set_linked_state(s32 moby_index, u8 new_state) {
    char *moby;
    if (moby_index == -1) {
        return;
    }
    moby = g_moby_pool_start_l09;
    moby += moby_index << 8;
    if (moby == 0) {
        return;
    }
    if (((Moby *)moby)->state == MOBY_FREE) {
        return;
    }
    if (((Moby *)moby)->state == MOBY_DELETED) {
        return;
    }
    if (((Moby *)moby)->oclass == MOBY_CLASS_SPATIAL_TRIGGER || ((Moby *)moby)->oclass == MOBY_CLASS_TRIGGER_SWITCH) {
        ((Moby *)moby)->behavior = new_state;
    }
}

/* Calls the linked-object helper unless the index is empty. */
void dobbo_activate_linked_if_valid(s32 moby_index) {
    if (moby_index == -1) {
        return;
    }
    moby_set_group_flags(moby_index);
}

/* dobbo_check_hero_trigger: 112 bytes against retail's 108, one saved register too many.
   Deposited in nonmatching/levels/func_L09_00406BF8.c. */

/* Marks the linked object as finished and clears the link. */
void dobbo_release_linked(Moby *obj) {
    DobboSwitchControllerVars *vars = obj->pvars;
    s32 link_index = vars->link_index;
    if (link_index == -1) {
        return;
    }
    g_moby_pool_start_l09[link_index].command = 1;
    vars->link_index = -1;
}

/* Sets an entity's colour key, or hands an off-kind entity to the shared body. */
void dobbo_apply_setting_linked(char *controller, Moby *target, s32 enable, s32 active_mode, s32 model_mode)
{
    u8 byte_value;
    s16 cls;
    WanderingVars *target_vars;

    if (target == 0) {
        return;
    }
    byte_value = target->state;
    if (byte_value == MOBY_FREE) {
        return;
    }
    if (byte_value == MOBY_DELETED) {
        return;
    }
    cls = target->oclass;
    if (cls == MOBY_CLASS_MEGACORP_TROOPER_LEGS) {
        target_vars = target->pvars;
        target_vars->pad_31C[0] = enable;
        byte_value = target->update_dist;
        if (byte_value != 0xFF) {
            target_vars->pad_31C[2] = byte_value;
        }
        if (enable != 0) {
            target->update_dist = 0xFF;
        }
        return;
    }
    if (cls == MOBY_CLASS_BEAM_LINK || cls == MOBY_CLASS_BEAM_LINK_EMITTER) {
        dobbo_set_mode_flags(target, 0, active_mode, model_mode);
        return;
    }
    if (cls == MOBY_CLASS_TRIGGER_SWITCH) {
        target->behavior = ((Moby *)controller)->behavior;
        return;
    }
    dobbo_set_mode_flags(target, enable, active_mode, model_mode);
}

/* Hands the record's colour key to every entry the index names, negating the
   three offsets when the caller asks for it. */
void dobbo_apply_setting_by_index(char *controller, s32 index, char *settings, s32 enable) {
    DobboPathEnemyVars *vars = settings;
    Moby *target = &g_moby_pool_start_l09[index];

    if (target == 0) {
        return;
    }
    if (enable != 0) {
        dobbo_apply_setting_linked(controller, target, vars->reaction.small_top_time, vars->reaction.small_land_time,
                          vars->reaction.big_land_time);
    } else {
        dobbo_apply_setting_linked(controller, target, -vars->reaction.small_top_time, -vars->reaction.small_land_time,
                          -vars->reaction.big_land_time);
    }
}

/* Sends the on/off setting to every moby in the given group. */
void dobbo_apply_setting_group(char *controller, char *settings, s32 group, s32 enable) {
    s16 *list;
    list = (s16 *)D_L09_001FFFB560[group];
    if (list == 0) {
        return;
    }
    do {
        dobbo_apply_setting_by_index(controller, *(u16 *)list & 0x7FFF, settings, enable);
    } while (*(s16 *)list++ >= 0);
}

/* UpdateDobboPaidOfferNpc reads g_item_owned_flags[k] and stores g_weapon_wheel_slot_six_l09[2] as elements of sda arrays:
 * (mem (const (plus sym k))) is a two-word move, so these stay out of delay slots. */
extern u8 g_item_owned_flags[] __attribute__((sda));
extern u8 g_dobbo_setting_flag_a[];
extern u8 g_dobbo_setting_flag_b[];
extern ScenePlayedBits g_scene_played_bits;
extern u8 g_saved_mission_flags[];
extern char g_str_dobbo_setting_a[], g_str_dobbo_setting_b[], g_str_dobbo_setting_c[], g_str_dobbo_setting_d[], g_str_dobbo_setting_e[], g_str_dobbo_setting_f[], g_str_dobbo_setting_g[], g_str_dobbo_setting_h[];
extern RequestQueue g_request_queue_l09;
extern int g_player_bolts SDATA(D_001A79F8);
extern int g_current_map_index SDATA(D_001A79F0);
extern Cuboid *g_cuboids_l09 SDATA(D_L09_001B294C);
extern int g_current_game_mode_l09[] __attribute__((sda));
extern int g_weapon_wheel_slot_six_l09[] __attribute__((sda));
extern int g_dobbo_prices[];
extern int g_dobbo_currency_limit_low, g_dobbo_currency_limit_high;
extern void STUB_printf(char *, ...);
/* Per-frame update of the bolt-trading character (moby class 3600): it talks to the hero, offers a deal for bolts, and takes the payment when he accepts. */
void UpdateDobboPaidOfferNpc(Moby *obj)
{
    DobboPaidOfferNpcVars *vars = obj->pvars;
    char *entry;
    int startCurrency;
    int offerCurrency;
    int currency;
    int balance;
    int remaining;

    switch (obj->state) {
    case 0:
        if (g_item_owned_flags[0xDA]) {
            moby_set_state(obj, OFFER_NPC_IS_DONE, -1);
            break;
        }
        if (g_scene_played_bits.flags_060 & 1) {
            STUB_printf(g_str_dobbo_setting_a);
            startCurrency = g_player_bolts;
            if (g_item_owned_flags[0x197]) {
                if (startCurrency < g_dobbo_currency_limit_high)
                    goto start_six;
                else
                    moby_set_state(obj, OFFER_NPC_OFFERS_ITEM, 1);
            } else {
                if (startCurrency < g_dobbo_currency_limit_low) {
                start_six:
                    moby_set_state(obj, OFFER_NPC_WANTS_MORE_BOLTS, 1);
                } else
                    moby_set_state(obj, OFFER_NPC_OFFERS_ITEM, 1);
            }
        } else if (g_scene_played_bits.state < 0) {
            STUB_printf(g_str_dobbo_setting_b);
            if (g_dobbo_setting_flag_a[0]) {
                obj->update_dist = 0xff;
                STUB_printf(g_str_dobbo_setting_c);
                moby_set_state(obj, OFFER_NPC_WAITS_TO_MEET_AGAIN, 1);
            } else {
                obj->update_dist = 0xff;
                STUB_printf(g_str_dobbo_setting_d);
                moby_set_state(obj, OFFER_NPC_WAITS_FOR_ITEM, 0);
            }
        } else {
            STUB_printf(g_str_dobbo_setting_e);
            moby_set_state(obj, OFFER_NPC_WAITS_TO_MEET, 0);
        }
        moby_reset_vars_defaults(obj);
        break;
    case OFFER_NPC_WAITS_TO_MEET:
        if (IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index)) {
            STUB_printf(g_str_dobbo_setting_f);
            if (req_push_queue(&g_request_queue_l09, 0x5f)) {
                level_apply_index_for_key(obj);
                req_launch_queued(&g_request_queue_l09);
                moby_set_state(obj, OFFER_NPC_FIRST_SCENE, -1);
            }
        }
        break;
    case OFFER_NPC_FIRST_SCENE:
        g_weapon_wheel_slot_six_l09[2] = 1;
        if (g_current_game_mode_l09[0] == GAME_MODE_CUTSCENE) {
            obj->in_view = 0;
            obj->flags |= MOBY_HIDDEN;
        }
        if (game_is_either_mode_two())
            break;
        g_weapon_wheel_slot_six_l09[2] = 0;
        if (vars->cuboid != -1) {
            entry = g_cuboids_l09;
            entry += vars->cuboid << 7;
            hero_reset_position_and_direction(entry + 0x30, entry + 0x70, 0, 1);
        }
        obj->in_view = 1;
        obj->flags &= ~MOBY_HIDDEN;
        moby_set_state(obj, OFFER_NPC_WAITS_FOR_ITEM, -1);
        break;
    case OFFER_NPC_WAITS_FOR_ITEM:
        obj->update_dist = 0xff;
        if (moby_is_switched_on(obj)) {
            g_dobbo_setting_flag_a[0] = 1;
            moby_set_state(obj, OFFER_NPC_WAITS_TO_MEET_AGAIN, 1);
        }
        break;
    case OFFER_NPC_WAITS_TO_MEET_AGAIN:
        obj->update_dist = 0xff;
        if (IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index)) {
            STUB_printf(g_str_dobbo_setting_g);
            if (req_push_queue(&g_request_queue_l09, 0x60)) {
                req_launch_queued(&g_request_queue_l09);
                game_set_slowdown_factor();
                moby_set_state(obj, OFFER_NPC_SECOND_SCENE, -1);
            }
        }
        break;
    case OFFER_NPC_SECOND_SCENE:
        obj->update_dist = 0x40;
        if (g_current_game_mode_l09[0] == GAME_MODE_CUTSCENE) {
            obj->in_view = 0;
            obj->flags |= MOBY_HIDDEN;
        }
        g_weapon_wheel_slot_six_l09[2] = 1;
        if (game_is_either_mode_two())
            break;
        g_weapon_wheel_slot_six_l09[2] = 0;
        if (vars->cuboid != -1) {
            entry = g_cuboids_l09;
            entry += vars->cuboid << 7;
            hero_reset_position_and_direction(entry + 0x30, entry + 0x70, 0, 1);
        }
        obj->in_view = 1;
        *(u16 *)((u8 *)obj + 0x34) &= 0xfffe;
        g_dobbo_setting_flag_b[0] = 1;
        offerCurrency = g_player_bolts;
        if (g_item_owned_flags[0x197]) {
            if (offerCurrency < g_dobbo_currency_limit_high)
                goto offer_six;
            else
                moby_set_state(obj, OFFER_NPC_OFFERS_ITEM, -1);
        } else {
            if (offerCurrency < g_dobbo_currency_limit_low) {
            offer_six:
                moby_set_state(obj, OFFER_NPC_WANTS_MORE_BOLTS, -1);
            } else
                moby_set_state(obj, OFFER_NPC_OFFERS_ITEM, -1);
        }
        break;
    case OFFER_NPC_WANTS_MORE_BOLTS:
        currency = g_player_bolts;
        if (g_item_owned_flags[0x197]) {
            if (g_dobbo_prices[5] < currency)
                goto change_seven;
        } else {
            if (g_dobbo_prices[4] < currency) {
            change_seven:
                moby_set_state(obj, OFFER_NPC_OFFERS_ITEM, -1);
                break;
            }
        }
        if (hero_is_reachable_for_count(obj, 10, 2.5f)) {
            text_print_localized_formatted(TEXT_YOU_NEED_BOLTS_TO_USE_THE_CORE_TERMINAL, g_item_owned_flags[0x197] ? g_dobbo_prices[5] : g_dobbo_prices[4], -1);
            level_apply_index_for_key(obj);
        }
        break;
    case OFFER_NPC_OFFERS_ITEM:
        currency = g_player_bolts;
        if (g_item_owned_flags[0x197]) {
            if (currency < g_dobbo_prices[5])
                goto change_six;
        } else {
            if (currency < g_dobbo_prices[4]) {
            change_six:
                moby_set_state(obj, OFFER_NPC_WANTS_MORE_BOLTS, -1);
                break;
            }
        }
        if (hero_is_reachable_for_count(obj, 10, 2.5f)) {
            text_print_localized_formatted(TEXT_USE_CORE_TERMINAL_FOR_BOLTS, g_item_owned_flags[0x197] ? g_dobbo_prices[5] : g_dobbo_prices[4], -1);
            level_apply_index_for_key(obj);
            if ((g_pad_state.pressed & PAD_TRIANGLE) && req_push_queue(&g_request_queue_l09, 10)) {
                STUB_printf(g_str_dobbo_setting_h);
                balance = g_player_bolts;
                if (g_item_owned_flags[0x197])
                    remaining = balance - g_dobbo_prices[5];
                else
                    remaining = balance - g_dobbo_prices[4];
                g_player_bolts = remaining;
                req_push_queue(&g_request_queue_l09, 0x61);
                req_push_queue(&g_request_queue_l09, 0x62);
                req_launch_queued(&g_request_queue_l09);
                moby_set_state(obj, OFFER_NPC_SELLS_ITEM, -1);
            }
        }
        break;
    case OFFER_NPC_SELLS_ITEM:
        g_weapon_wheel_slot_six_l09[2] = 1;
        if (g_current_game_mode_l09[0] == GAME_MODE_CUTSCENE) {
            obj->in_view = 0;
            obj->flags |= MOBY_HIDDEN;
        }
        if (game_is_either_mode_two())
            break;
        g_weapon_wheel_slot_six_l09[2] = 0;
        obj->in_view = 1;
        obj->flags &= ~MOBY_HIDDEN;
        level_set_visited(10);
        snd_play_indexed(10);
        moby_set_state(obj, OFFER_NPC_IS_DONE, -1);
        save_moby_bytes(&obj->state, 1, obj, 1, &g_level_state_mobys_l09);
        if (obj->mission != MISSION_NONE) {
            if (!MISSION_IS_DONE(obj->mission))
                mission_set_done(obj->mission);
            level_capture_checkpoint_state(g_hero.motion.pos, g_hero.motion.rot);
        } else
            MemcardSave(0, -1);
        break;
    }
}

/* Throws red and white sparks out of the object as it dies. */
void part_spawn_death_sparks(char *obj)
{
    float pos[4];
    float vel[4];
    float initial[4];
    int i;
    *(VecQuad *)initial = 0;
    initial[2] = -(math_random_float_range(3.5f, 4.5f) * PER_SEC(1));
    vec_copy(vel, initial);
    for (i = 0; i < 2; i++) {
        moby_transform_joint_to_world(obj, 2, pos);
        pos[2] += IntToFloat(i) * 0.015f;
        if (i & 1)
            part_spawn_scaling(pos, vel, 0x77FF0000, 0xFF0060, 17, 150, -100, 1);
        else
            part_spawn_scaling(pos, vel, 0x77FF0060, 0xFF0000, 19, 220, -100, 1);
        part_spawn_scaling(pos, vel, 0x77FFFFFF, 0xFF0000, 10, 80, -80, 1);
    }
}

/* Gets a door ready to open: sets its starting slide values and picks which of its two halves moves first. */
void door_init_slide_motion(char *obj) {
    Moby *self = obj;
    char *rotation = self->rot_rows;
    SlidingDoorVars *vars = self->pvars;
    f32 angle_a, angle_b;
    vars->unk_08 = 0;
    vars->unk_0C = 0;
    vars->unk_00 = 0.2f;
    vars->unk_04 = 0.2f;
    euler_rotation_basis(rotation, self->rot);
    angle_a = math_fabs(FastVecDot(rotation, g_camera_l09.matrix[0]));
    angle_b = math_fabs(FastVecDot(self->rot_rows[1], g_camera_l09.matrix[0]));
    if (angle_b < angle_a) {
        vars->first_half = 1;
    } else {
        vars->first_half = 0;
    }
}

/* Every so often puffs out a burst of particles, using a random timer between bursts. */
void part_update_periodic_emitter(Moby *obj) {
    PartPeriodicEmitterVars *vars = obj->pvars;
    switch (obj->state) {
    case 0:
        vars->delay = math_random_int_range(0, 0xF0);
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        if (fast_dec_word_timer(vars)) {
            if (obj->in_view) {
                Vec4 a;
                Vec4 b;
                a.q = 0;
                b.q = 0;
                a.f[1] = -PER_SEC(2);
                a.f[2] = PER_SEC(1);
                b.f[2] = 2.0f;
                part_spawn_spark_burst_l00(obj, b.f, 0.0f, a.f, PER_SEC(2), math_random_int_range(3, 7), 0, 0.7f, 15.0f, 1.0f);
            }
            vars->delay = math_random_int_range(0x78, 0xF0);
        }
        break;
    }
}
